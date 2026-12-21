cmake_minimum_required(VERSION 3.21)
# macOS: Qt 6.10 läuft ab macOS 13; muss vor project() stehen
if(APPLE AND NOT CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET 13.0 CACHE STRING "Älteste unterstützte macOS-Version")
endif()
project(Tangenta VERSION 0.95 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

# Qt RHI (Raytracer auf der GPU) liegt in GuiPrivate; TANGENTA liefert Qt unter Windows/macOS selbst mit
set(QT_NO_PRIVATE_MODULE_WARNING ON)
find_package(Qt6 6.7 REQUIRED COMPONENTS Core Gui GuiPrivate Widgets Svg PrintSupport Qml Network Test)
# Übersetzungen der Oberfläche; ohne Linguist-Werkzeuge (Debian: qt6-tools-dev) nur deutsch
find_package(Qt6 QUIET COMPONENTS LinguistTools)
if(NOT Qt6LinguistTools_FOUND)
    message(WARNING "Qt6 LinguistTools fehlen (Debian/Ubuntu: qt6-tools-dev): Oberfläche nur deutsch")
endif()

option(VEK_BUILD_TESTS "Build unit tests" ON)
option(VEK_BUILD_APP "Build the application" ON)
option(VEK_BUILD_SETUP "Build the Windows setup front-end (tangenta-setup)" ON)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- DirectML: Quelle und Prüfsummen (ROKA 16.12.2026) -------------------------
# DirectML.dll (Microsoft, nicht quelloffen) liegt nicht im Paket: Setup, MSI (DIRECTML=1) und Programm laden sie von
# nuget.org. Adresse, Eintrag im Paket und SHA-256 stehen nur in packaging/third-party-downloads.json; daraus entsteht
# generated/directml-source.h für Programm, Setup und tangenta-msi.dll (tools/package-windows.ps1 nimmt dieselbe Datei)
file(READ ${CMAKE_CURRENT_SOURCE_DIR}/packaging/third-party-downloads.json VEK_DOWNLOADS_JSON)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS packaging/third-party-downloads.json)
string(JSON VEK_DOWNLOADS_COUNT LENGTH "${VEK_DOWNLOADS_JSON}" downloads)
math(EXPR VEK_DOWNLOADS_LAST "${VEK_DOWNLOADS_COUNT} - 1")
foreach(i RANGE ${VEK_DOWNLOADS_LAST})
    string(JSON VEK_DOWNLOAD_ID GET "${VEK_DOWNLOADS_JSON}" downloads ${i} id)
    if(VEK_DOWNLOAD_ID STREQUAL "directml")
        foreach(field version url bytes dllEntry dllSha256 dllBytes dllPacked licenseEntry licenseSha256 licenseBytes licenseFile)
            string(JSON VEK_DML_${field} GET "${VEK_DOWNLOADS_JSON}" downloads ${i} ${field})
        endforeach()
    endif()
endforeach()
if(NOT VEK_DML_dllSha256)
    message(FATAL_ERROR "packaging/third-party-downloads.json: Eintrag directml fehlt")
endif()
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/directml-source.h CONTENT
"// Erzeugt von CMakeLists.txt aus packaging/third-party-downloads.json (Eintrag directml); nicht von Hand ändern
#pragma once
#define VEK_DIRECTML_VERSION \"${VEK_DML_version}\"
#define VEK_DIRECTML_URL \"${VEK_DML_url}\"
#define VEK_DIRECTML_PACKAGE_BYTES ${VEK_DML_bytes}LL
#define VEK_DIRECTML_DLL_ENTRY \"${VEK_DML_dllEntry}\"
#define VEK_DIRECTML_DLL_SHA256 \"${VEK_DML_dllSha256}\"
#define VEK_DIRECTML_DLL_BYTES ${VEK_DML_dllBytes}LL
#define VEK_DIRECTML_DLL_PACKED ${VEK_DML_dllPacked}LL
#define VEK_DIRECTML_LICENSE_ENTRY \"${VEK_DML_licenseEntry}\"
#define VEK_DIRECTML_LICENSE_SHA256 \"${VEK_DML_licenseSha256}\"
#define VEK_DIRECTML_LICENSE_BYTES ${VEK_DML_licenseBytes}LL
#define VEK_DIRECTML_LICENSE_FILE \"${VEK_DML_licenseFile}\"
")

# --- miniz (ZIP-Container des Dateiformats) ---------------------------------
add_library(miniz STATIC third_party/miniz/miniz.c)
target_include_directories(miniz PUBLIC third_party/miniz)
if(NOT MSVC)
    target_compile_options(miniz PRIVATE -w)
endif()

# Baunummer (ROKA 18.12.2026): fortlaufende Zählung seit Beginn von TANGENTA, sichtbar («Version 0.95 · Build 673» im
# Startbild, «Über TANGENTA», tangenta --version, Setup) und 4. Feld von FILEVERSION/PRODUCTVERSION aller eigenen
# Windows-Dateien: Windows Installer ersetzt beim Aktualisieren auf einen neuen Bau derselben Version sonst keine Datei
# gleicher Version («Won't Overwrite; Existing file is of an equal version», VM-Test 18.12.). Reihenfolge:
# -DVEK_BUILD_NUMBER=<zahl>, sonst die Datei BUILD_NUMBER im Quellordner (schreibt das Skript für den GitHub-Stand, dessen
# Verlauf zusammengefasst ist), sonst git rev-list --count HEAD, sonst 0. Rückt HEAD weiter, konfiguriert CMake neu.
set(VEK_RC_BUILD 0)
if(DEFINED VEK_BUILD_NUMBER AND NOT "${VEK_BUILD_NUMBER}" STREQUAL "")
    set(VEK_RC_BUILD ${VEK_BUILD_NUMBER})
elseif(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/BUILD_NUMBER)
    file(READ ${CMAKE_CURRENT_SOURCE_DIR}/BUILD_NUMBER VEK_RC_BUILD)
    string(STRIP "${VEK_RC_BUILD}" VEK_RC_BUILD)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/BUILD_NUMBER)
else()
    find_package(Git QUIET)
    if(GIT_FOUND)
        execute_process(COMMAND ${GIT_EXECUTABLE} rev-list --count HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                        OUTPUT_VARIABLE VEK_GIT_COUNT RESULT_VARIABLE VEK_GIT_RESULT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(VEK_GIT_RESULT EQUAL 0 AND VEK_GIT_COUNT MATCHES "^[0-9]+$")
            set(VEK_RC_BUILD ${VEK_GIT_COUNT})
        endif()
        # Neu konfigurieren bei jedem Commit und Wechsel des Zweigs: Reflog logs/HEAD, HEAD und die Datei des Zweigs
        # (in einem Worktree liegen sie unter .git/worktrees/<name> bzw. im gemeinsamen .git)
        execute_process(COMMAND ${GIT_EXECUTABLE} symbolic-ref -q HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                        OUTPUT_VARIABLE VEK_GIT_REF OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        set(VEK_GIT_WATCH logs/HEAD HEAD)
        if(NOT "${VEK_GIT_REF}" STREQUAL "")
            list(APPEND VEK_GIT_WATCH ${VEK_GIT_REF})
        endif()
        foreach(VEK_GIT_ITEM ${VEK_GIT_WATCH})
            execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --git-path ${VEK_GIT_ITEM} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                            OUTPUT_VARIABLE VEK_GIT_PATH OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
            if(NOT "${VEK_GIT_PATH}" STREQUAL "")
                get_filename_component(VEK_GIT_PATH "${VEK_GIT_PATH}" ABSOLUTE BASE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
                if(EXISTS "${VEK_GIT_PATH}")
                    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${VEK_GIT_PATH}")
                endif()
            endif()
        endforeach()
    endif()
endif()
if(NOT VEK_RC_BUILD MATCHES "^[0-9]+$" OR VEK_RC_BUILD GREATER 65535)
    message(FATAL_ERROR "Baunummer «${VEK_RC_BUILD}» ungültig (0..65535; VEK_BUILD_NUMBER bzw. BUILD_NUMBER)")
endif()
# Name der Ausgabe (ROKA 18.12.2026): Eigenname, in keiner Sprache übersetzt, im Startbild unter der Versionszeile, in
# «Über TANGENTA» und bei tangenta --version. Leer = keiner. Gilt nur für die Version, für die er gesetzt ist.
if(NOT DEFINED VEK_RELEASE_NAME)
    if(PROJECT_VERSION VERSION_EQUAL 0.95)
        set(VEK_RELEASE_NAME "Christmas Release")
    else()
        set(VEK_RELEASE_NAME "")
    endif()
endif()
if(VEK_RELEASE_NAME MATCHES "[\"\\]")
    message(FATAL_ERROR "VEK_RELEASE_NAME ohne Anführungszeichen und Backslash")
endif()
set(VEK_RELEASE_SUFFIX "")
if(NOT "${VEK_RELEASE_NAME}" STREQUAL "")
    set(VEK_RELEASE_SUFFIX " – ${VEK_RELEASE_NAME}")
endif()
# Für den Programmcode (src/core/BuildInfo.cpp, src/app/main.cpp): nur diese Dateien übersetzt eine neue Nummer neu
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-build.h CONTENT
    "#define VEK_BUILD_NUMBER ${VEK_RC_BUILD}\n#define VEK_BUILD_TEXT \"${VEK_RC_BUILD}\"\n#define VEK_RELEASE_NAME \"${VEK_RELEASE_NAME}\"\n#define VEK_RELEASE_SUFFIX \"${VEK_RELEASE_SUFFIX}\"\n")
set(VEK_RC_PATCH 0)
if(NOT "${PROJECT_VERSION_PATCH}" STREQUAL "")
    set(VEK_RC_PATCH ${PROJECT_VERSION_PATCH})
endif()
# tangenta-version-rc.h für tangenta.exe, tangenta-thumbs.dll und tangenta-setup.exe; tools/package-windows.ps1 liest
# VEK_RC_BUILD daraus für tangenta-msi.dll, Stub und Hilfsprogramm
set(VEK_RC_HEADER "#define VEK_RC_MAJOR ${PROJECT_VERSION_MAJOR}\n#define VEK_RC_MINOR ${PROJECT_VERSION_MINOR}\n#define VEK_RC_PATCH ${VEK_RC_PATCH}\n#define VEK_RC_BUILD ${VEK_RC_BUILD}\n#define VEK_RC_VERSION \"${PROJECT_VERSION}\"\n#define VEK_RC_FILEVERSION \"${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${VEK_RC_PATCH}.${VEK_RC_BUILD}\"\n")
message(STATUS "Baunummer (Dateiversion, 4. Feld): ${VEK_RC_BUILD}")

# --- Explorer-Vorschau (.vek/.vte): COM-DLL ohne Qt, liest thumbnail.png aus dem Container -------------------
# Miniaturansicht (IThumbnailProvider) und Vorschaufenster (IPreviewHandler, Alt+P) in einer DLL
if(WIN32)
    # Versionsangaben (Produktname, Version, Herausgeber) wie bei tangenta.exe: jede über SignPath signierte Datei
    # braucht sie; tangenta-version-rc.h wie unten bei tangenta.exe und tangenta-setup
    file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h CONTENT
        "${VEK_RC_HEADER}")
    set(VEK_THUMBS_RC ${CMAKE_CURRENT_SOURCE_DIR}/src/shell/tangenta-thumbs.rc)
    set_source_files_properties(${VEK_THUMBS_RC} PROPERTIES INCLUDE_DIRECTORIES
        "${CMAKE_CURRENT_BINARY_DIR}/generated;${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows"
        OBJECT_DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h)
    add_library(tangenta-thumbs SHARED src/shell/ShellModule.cpp src/shell/ThumbnailProvider.cpp src/shell/PreviewHandler.cpp
        ${VEK_THUMBS_RC})
    target_link_libraries(tangenta-thumbs PRIVATE miniz ole32 windowscodecs shlwapi shell32 uuid advapi32 gdi32 user32)
    set_target_properties(tangenta-thumbs PROPERTIES PREFIX "")
    if(NOT MSVC)
        # läuft im Explorer-Hilfsprozess: keine MinGW-Laufzeit-DLLs nachladen müssen
        target_link_options(tangenta-thumbs PRIVATE -static -static-libgcc -static-libstdc++)
    endif()
endif()

# --- Potrace 1.16 (Kurvenanpassung der Vektorisierung; GPL 2 oder neuer) -----
# Nur die Kurvenstufe (trace.c, curve.c, Brücke vek_fit.c); die Umrisse liefert der Vektorisierer selbst
add_library(potrace STATIC third_party/potrace/trace.c third_party/potrace/curve.c third_party/potrace/vek_fit.c)
target_include_directories(potrace PUBLIC third_party/potrace)
set_target_properties(potrace PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(potrace PRIVATE -w)
endif()

# --- qrcodegen 1.8.0 (QR-Codes kodieren; Project Nayuki, MIT) -------------------
add_library(qrcodegen STATIC third_party/qrcodegen/qrcodegen.cpp)
target_include_directories(qrcodegen PUBLIC third_party/qrcodegen)
set_target_properties(qrcodegen PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(qrcodegen PRIVATE -w)
endif()

# --- TweetNaCl 20140427 (Ed25519-Signatur der CI-Pakete; gemeinfrei) -----------
add_library(tweetnacl STATIC third_party/tweetnacl/tweetnacl.c)
target_include_directories(tweetnacl PUBLIC third_party/tweetnacl)
set_target_properties(tweetnacl PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(tweetnacl PRIVATE -w)
endif()

# --- LibRaw (Kamera-Rohdaten wie NEF; LGPL 2.1 oder CDDL 1.0) ------------------
# Alle Quellen ausser den Sammeldateien *_ph.cpp, wie in LibRaws Makefile.mingw
file(GLOB_RECURSE LIBRAW_SOURCES CONFIGURE_DEPENDS third_party/libraw/src/*.cpp)
add_library(libraw STATIC ${LIBRAW_SOURCES})
target_include_directories(libraw PUBLIC third_party/libraw)
target_compile_definitions(libraw PUBLIC LIBRAW_NODLL LIBRAW_NOTHREADS)
# gnu++14 wie LibRaws Makefile (M_PI u. a.)
set_target_properties(libraw PROPERTIES CXX_STANDARD 14 CXX_EXTENSIONS ON POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(libraw PRIVATE -w)
endif()
if(WIN32)
    target_link_libraries(libraw PUBLIC ws2_32)
endif()
# Entrastern auf allen Kernen (LibRaw nutzt OpenMP in AHD und anderen Verfahren)
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(libraw PUBLIC OpenMP::OpenMP_CXX)
    # LibRaw schaltet OpenMP unter Windows mit GCC sonst ab
    target_compile_definitions(libraw PUBLIC LIBRAW_FORCE_OPENMP)
endif()

# --- Hunspell (Rechtschreibprüfung; MPL 1.1 / GPL 2 / LGPL 2.1) ----------------
file(GLOB HUNSPELL_SOURCES CONFIGURE_DEPENDS third_party/hunspell/src/*.cxx)
add_library(hunspell STATIC ${HUNSPELL_SOURCES})
target_include_directories(hunspell PUBLIC third_party/hunspell/src)
target_compile_definitions(hunspell PUBLIC HUNSPELL_STATIC)
set_target_properties(hunspell PROPERTIES CXX_STANDARD 11 POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(hunspell PRIVATE -w)
endif()
# --- CDR-Import: libcdr, librevenge, Little CMS (beim Konfigurieren geladen) -----------
include(third_party/cdr-support/cdr.cmake)

# Wörterbücher: neben das Programm (Windows), nach share/tangenta (Linux); Entwicklungs-
# fassungen finden sie zusätzlich im Quellbaum
set(VEK_DICTIONARY_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/resources/dictionaries)
# 3D-Materialbibliothek (tools/fetch-material-library.py): neben das Programm bzw. nach share/tangenta
set(VEK_MATERIALS3D_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/resources/materials3d)
# «Einfach» › Elemente › Grafiken (tools/graphics-pack.py): ein Datenpaket graphics/graphics.pack neben das Programm bzw.
# nach share/tangenta und ins Mac-Paket; Entwicklungsfassungen lesen es im Quellbaum
set(VEK_GRAPHICS_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/resources/graphics)
# Mockup-Fotos (tools/mockups, Datei mockups.tgm): neben das Programm bzw. nach share/tangenta/mockups
set(VEK_MOCKUPS_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/resources/mockups)

# --- Dokumentkern: kennt keine Widgets ----------------------------------------
add_library(vekcore STATIC
    src/core/BuildInfo.cpp
    src/core/Color.cpp
    src/core/Style.cpp
    src/core/Node.cpp
    src/core/Page.cpp
    src/core/PageLayout.cpp
    src/core/BasicLayouts.cpp
    src/core/DrawObject.cpp
    src/core/RectangleObject.cpp
    src/core/DimensionObject.cpp
    src/core/QrCodeObject.cpp
    src/core/Chart.cpp
    src/core/Chart3D.cpp
    src/core/ChartObject.cpp
    src/core/QrBill.cpp
    src/core/QrBillObject.cpp
    src/core/TableObject.cpp
    src/core/AutoCorrect.cpp
    src/core/Align.cpp
    src/core/EqualSpacing.cpp
    src/core/CloneObject.cpp
    src/core/PlacedPageObject.cpp
    src/core/MockupLibrary.cpp
    src/core/MockupObject.cpp
    src/core/Blend.cpp
    src/core/Effects.cpp
    src/core/Mosaic.cpp
    src/core/BitmapFilters.cpp
    src/core/BitmapArt.cpp
    src/core/BitmapDrawing.cpp
    src/core/TableFormula.cpp
    src/core/SpreadsheetImport.cpp
    src/core/BitmapFrame.cpp
    src/core/BitmapEffect.cpp
    src/core/SuperClipObject.cpp
    src/core/BlendObject.cpp
    src/core/SpellChecker.cpp
    src/core/ConnectorObject.cpp
    src/core/CurveObject.cpp
    src/core/PathOps.cpp
    src/core/MediaArt.cpp
    src/core/MediaLibrary.cpp
    src/core/Arrangement.cpp
    src/core/Outline.cpp
    src/core/EllipseObject.cpp
    src/core/PolygonObject.cpp
    src/core/BlurBake.cpp
    src/core/Ramp.cpp
    src/core/TextFlow.cpp
    src/core/BaselineGrid.cpp
    src/core/Matting.cpp
    src/core/ZipRange.cpp
    src/core/AiDevice.cpp
    src/core/Upscale.cpp
    src/core/Cutout.cpp
    src/core/ColorTransfer.cpp
    src/core/StyleSheet.cpp
    src/core/PathEffects.cpp
    src/core/BarcodeObject.cpp
    src/core/Centerline.cpp
    src/core/TextObject.cpp
    src/core/Hyperlink.cpp
    src/core/Hyphenator.cpp
    src/core/ImageObject.cpp
    src/core/ImageExpand.cpp
    src/core/ImageShrink.cpp
    src/core/ImageAdjust.cpp
    src/core/ImageCorrect.cpp
    src/core/ImagePool.cpp
    src/core/RawImage.cpp
    src/core/Vectorizer.cpp
    src/core/GroupObject.cpp
    src/core/Serialization.cpp
    src/core/History.cpp
    src/core/Transaction.cpp
    src/core/Document.cpp
    src/core/Languages.cpp
    src/core/TemplateFields.cpp
    src/core/TableOfContents.cpp
    src/core/SceneSight.cpp
    src/core/PerfectShape.cpp
    src/core/Patterns.cpp
    src/core/ImageCodecs.cpp
    src/core/SvgImport.cpp
    src/core/PdfImport.cpp
    src/core/DxfImport.cpp
    src/core/FontFile.cpp
    src/core/FontPrograms.cpp
    src/core/FontMatch.cpp
    src/core/BundledFonts.cpp
    src/core/StartupTrace.cpp
    src/core/ResourcePacks.cpp
    src/core/BundledFontIndex.cpp
    src/core/Imposition.cpp
    src/core/DocumentIO.cpp
    src/core/Ed25519.cpp
    src/core/CiPackage.cpp
    src/core/CiCascade.cpp
    src/core/Project.cpp
    src/core/Busy.cpp
    src/core/CdrImport.cpp
    src/core/CdrExport.cpp
    src/core/Scene3D.cpp
    src/core/Mesh3D.cpp
    src/core/Fire3D.cpp
    src/core/Hdri3D.cpp
    src/core/MaterialLibrary.cpp
    src/core/Object3D.cpp
    src/core/Render3D.cpp
    src/core/Print3D.cpp
    src/core/Denoise3D.cpp
    src/core/rt/RtCpu.cpp
    src/core/rt/RtRhi.cpp
    src/core/rt/RtCuda.cpp
)
target_include_directories(vekcore PUBLIC src/core ${CMAKE_CURRENT_BINARY_DIR}/generated)
# ONNX Runtime (MIT): nur der C-Header; die Bibliothek wird zur Laufzeit geladen (Matting.cpp)
target_include_directories(vekcore PRIVATE third_party/onnxruntime/include)
# Vulkan-Header (Khronos, Apache 2.0) für den Raytracer über Qt RHI; die Bibliothek lädt Qt zur Laufzeit
target_include_directories(vekcore PRIVATE third_party/vulkan-headers/include)
target_link_libraries(vekcore PUBLIC Qt6::Core Qt6::Gui PRIVATE Qt6::GuiPrivate miniz libraw hunspell potrace qrcodegen tweetnacl vek_cdr)
if(WIN32)
    # Mitgelieferte Schriften: Installation über die Shell, Entfernen (RemoveFontResource, WM_FONTCHANGE), Rechteprüfung
    target_link_libraries(vekcore PRIVATE gdi32 user32 advapi32 ole32 shell32 uuid)
endif()
# Freistellungs-Assistent rechnet auf allen Kernen
if(OpenMP_CXX_FOUND)
    target_link_libraries(vekcore PRIVATE OpenMP::OpenMP_CXX)
endif()
target_compile_definitions(vekcore PUBLIC VEK_DICTIONARY_SOURCE="${VEK_DICTIONARY_SOURCE}")
target_compile_definitions(vekcore PUBLIC VEK_MATERIALS3D_SOURCE="${VEK_MATERIALS3D_SOURCE}")
set_source_files_properties(src/core/MockupLibrary.cpp PROPERTIES COMPILE_DEFINITIONS VEK_MOCKUPS_SOURCE="${VEK_MOCKUPS_SOURCE}")
# Daten ausserhalb der exe (src/core/ResourcePacks.h): Qt-Binärressourcen im Bauordner (lang/, data/), angemeldet erst
# bei Bedarf, mit denselben Pfaden «:/…» wie eingebettet. vek_qrc_group hängt einen Block an die Liste <var> an.
function(vek_qrc_group var prefix base)
    set(body "${${var}}  <qresource prefix=\"${prefix}\">
")
    foreach(f ${ARGN})
        if(NOT IS_ABSOLUTE "${f}")
            set(f "${CMAKE_CURRENT_SOURCE_DIR}/${f}")
        endif()
        file(RELATIVE_PATH alias "${base}" "${f}")
        string(APPEND body "    <file alias=\"${alias}\">${f}</file>
")
    endforeach()
    string(APPEND body "  </qresource>
")
    set(${var} "${body}" PARENT_SCOPE)
endfunction()
set(VEK_RESOURCE_PACK_TARGETS "" CACHE INTERNAL "")
function(vek_binary_resource name output body)
    set(qrc "${CMAKE_CURRENT_BINARY_DIR}/rcc-packs/${name}.qrc")
    file(CONFIGURE OUTPUT "${qrc}" CONTENT "<RCC>
${body}</RCC>
" @ONLY)
    get_filename_component(dir "${CMAKE_BINARY_DIR}/${output}" DIRECTORY)
    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/${output}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${dir}"
        COMMAND Qt6::rcc --binary ${VEK_RCC_OPTIONS} -o "${CMAKE_BINARY_DIR}/${output}" "${qrc}"
        DEPENDS "${qrc}" ${ARGN} VERBATIM)
    add_custom_target(vekpack_${name} ALL DEPENDS "${CMAKE_BINARY_DIR}/${output}")
    set(VEK_RESOURCE_PACK_TARGETS ${VEK_RESOURCE_PACK_TARGETS} vekpack_${name} CACHE INTERNAL "")
endfunction()
# Stilvorlagen für den Stiltransfer (gemeinfrei): Monet, «Impression, soleil levant» (1872); data/styles.rcc
set(VEK_STYLE_FILES resources/styles/monet-impression-soleil-levant.jpg
    resources/styles/shishkin-waldlichtung-bleistift.jpg resources/styles/seurat-zwei-maenner-feld-conte.jpg)
set(VEK_PACK "")
vek_qrc_group(VEK_PACK /styles ${CMAKE_CURRENT_SOURCE_DIR}/resources/styles ${VEK_STYLE_FILES})
vek_binary_resource(styles data/styles.rcc "${VEK_PACK}" ${VEK_STYLE_FILES})
add_dependencies(vekcore vekpack_styles)
# Raytracer-Kern für die GPU (tools/build-rt-kernels.py): Compute-Shader für Qt RHI und CUDA-PTX
# als Datei data/rt.rcc, angemeldet erst beim ersten Rechnen auf der Grafikkarte
set(VEK_RT_FILES resources/rt/raytrace.qsb resources/rt/raytrace.ptx)
set(VEK_PACK "")
vek_qrc_group(VEK_PACK /rt ${CMAKE_CURRENT_SOURCE_DIR}/resources/rt ${VEK_RT_FILES})
vek_binary_resource(rt data/rt.rcc "${VEK_PACK}" ${VEK_RT_FILES})
add_dependencies(vekcore vekpack_rt)
# Deutsche Trennmuster (hyph-utf8, MIT) für die Silbentrennung im Mengentext: data/hyphenation.rcc
set(VEK_HYPH_FILES resources/hyphenation/hyph-de-1996.pat resources/hyphenation/hyph-en-us.pat resources/hyphenation/hyph-en-gb.pat
    resources/hyphenation/hyph-fr.pat resources/hyphenation/hyph-it.pat resources/hyphenation/hyph-es.pat resources/hyphenation/hyph-pt.pat)
set(VEK_PACK "")
vek_qrc_group(VEK_PACK /hyphenation ${CMAKE_CURRENT_SOURCE_DIR}/resources/hyphenation ${VEK_HYPH_FILES})
vek_binary_resource(hyphenation data/hyphenation.rcc "${VEK_PACK}" ${VEK_HYPH_FILES})
add_dependencies(vekcore vekpack_hyphenation)
# Schriftlisten: Google-Fonts-Familien (tools/google-fonts-list.py, Schriftersetzung beim PDF-Import) und die empfohlenen
# Familien (Setup, MSI FONTS=Recommended, Schriftendialog; das Setup bettet seine Kopie ein): data/fonts.rcc
set(VEK_PACK "")
vek_qrc_group(VEK_PACK /fonts ${CMAKE_CURRENT_SOURCE_DIR}/resources/fonts resources/fonts/googlefonts.tsv)
vek_qrc_group(VEK_PACK /fonts ${CMAKE_CURRENT_SOURCE_DIR}/packaging/fonts packaging/fonts/fonts-recommended.json)
vek_binary_resource(fonts data/fonts.rcc "${VEK_PACK}" resources/fonts/googlefonts.tsv packaging/fonts/fonts-recommended.json)
add_dependencies(vekcore vekpack_fonts)
target_compile_definitions(vekcore PRIVATE VEK_RESOURCE_PACKS)
# Vorlagen für den CDR-Export (tools/cdr-template.py) und den DXF-Export: data/export-templates.rcc
set(VEK_PACK "")
vek_qrc_group(VEK_PACK /cdr ${CMAKE_CURRENT_SOURCE_DIR}/resources/cdr resources/cdr/x3-template.riff resources/cdr/x6-template.riff)
vek_qrc_group(VEK_PACK /dxf ${CMAKE_CURRENT_SOURCE_DIR}/resources/dxf resources/dxf/acad2004.dxf)
vek_binary_resource(export_templates data/export-templates.rcc "${VEK_PACK}" resources/cdr/x3-template.riff resources/cdr/x6-template.riff
    resources/dxf/acad2004.dxf)
add_dependencies(vekcore vekpack_export_templates)
# «Einfach» › Elemente, Layouts und Paletten als Daten (src/app/ElementData.h, tools/element-export): je Abschnitt
# data/elements-<abschnitt>.rcc, angemeldet erst beim ersten Gebrauch des Abschnitts
# JSON mit vielen Zahlen: auch bei wenig Gewinn packen (rcc packt sonst erst ab 70 % Ersparnis)
set(VEK_RCC_OPTIONS --compress 9 --threshold 10)
foreach(section shapes lines strokes stickers frames backgrounds more textdesigns layouts palettes)
    file(GLOB VEK_SECTION_FILES ${CMAKE_CURRENT_SOURCE_DIR}/resources/elements/${section}/*.json)
    set(VEK_PACK "")
    vek_qrc_group(VEK_PACK /elements/${section} ${CMAKE_CURRENT_SOURCE_DIR}/resources/elements/${section} ${VEK_SECTION_FILES})
    vek_binary_resource(elements_${section} data/elements-${section}.rcc "${VEK_PACK}" ${VEK_SECTION_FILES})
    add_dependencies(vekcore vekpack_elements_${section})
endforeach()
set(VEK_RCC_OPTIONS "")

# --- Anwendung -----------------------------------------------------------------
if(VEK_BUILD_APP)
    # Alles ausser main() als Bibliothek, damit die UI-Tests dieselben Klassen benutzen
    add_library(vekapp STATIC
        src/app/Editor.cpp
        src/app/EditorCi.cpp
        src/app/CiSupport.cpp
        src/app/CiDialogs.cpp
        src/app/CiEditor.cpp
        src/app/ProjectDocker.cpp
        src/app/MainWindowCi.cpp
        src/app/EditorShaping.cpp
        src/app/EditorEffects.cpp
        src/app/Editor3D.cpp
        src/app/EditorPlacedPages.cpp
        src/app/PlacePageDialog.cpp
        src/app/Render3DQueue.cpp
        src/app/Output3D.cpp
        src/app/Rotate3DTool.cpp
        src/app/Docker3D.cpp
        src/app/MaterialBrowser.cpp
        src/app/EffectDockers.cpp
        src/app/SuperClipBar.cpp
        src/app/DrawingTools.cpp
        src/app/OutlineDialog.cpp
        src/app/ShapingTools.cpp
        src/app/PerfectShapeTool.cpp
        src/app/PatternDialog.cpp
        src/app/QrCodeDialog.cpp
        src/app/ChartDialog.cpp
        src/app/PropertyBarChart.cpp
        src/app/QrBillDialog.cpp
        src/app/ExportDialog.cpp
        src/app/VectorRecorder.cpp
        src/app/FontMatchDialog.cpp
        src/app/FontInstallDialog.cpp
        src/app/ImpositionDialog.cpp
        src/app/PdfSettings.cpp
        src/app/PdfExport.cpp
        src/app/PdfSettingsDialog.cpp
        src/app/Options.cpp
        src/app/OptionsDialog.cpp
        src/app/Labels.cpp
        src/app/LabelWidgets.cpp
        src/app/SimpleLabels.cpp
        src/app/LabelFill.cpp
        src/app/LabelModel.cpp
        src/app/MainWindowLabels.cpp
        src/app/LabelPurposes.cpp
        src/app/SimpleLabelPanel.cpp
        src/app/LabelStrip.cpp
        src/app/LabelUi.cpp
        src/app/LabelValues.cpp
        src/app/LabelImportDialog.cpp
        src/app/DimensionTool.cpp
        src/app/ConnectorTool.cpp
        src/app/SmartDrawingTool.cpp
        src/app/TableTool.cpp
        src/app/ViewportDialog.cpp
        src/app/MeshTool.cpp
        src/app/Output.cpp
        src/app/SpellDialog.cpp
        src/app/FontBox.cpp
        src/app/ScriptHost.cpp
        src/app/ScriptDocker.cpp
        src/app/AlignDialog.cpp
        src/app/TransformDocker.cpp
        src/app/EditDockers.cpp
        src/app/PipetteTools.cpp
        src/app/PerspectiveTool.cpp
        src/app/Perspective.cpp
        src/app/PerspectiveDialog.cpp
        src/app/PerspectiveShortcuts.cpp
        src/app/SimpleImageTools.cpp
        src/app/SimpleImagePages.cpp
        src/app/SimpleImageWidgets.cpp
        # Perspektive «Einfach», Etappe B2: obere Leiste, Kontextleiste, Seitenstreifen, Herunterladen, Grösse ändern
        src/app/PageFormats.cpp
        src/app/EditorResize.cpp
        src/app/PropertyBarCompact.cpp
        src/app/SimpleColorPopup.cpp
        src/app/SimpleTopBar.cpp
        src/app/SimplePageStrip.cpp
        src/app/SimpleDownload.cpp
        src/app/ResizeDocumentDialog.cpp
        # «Einfach»: Seitenleiste (Etappe B1)
        src/app/SimpleSidebar.cpp
        src/app/SimpleRegisters.cpp
        src/app/SimpleWidgets.cpp
        # «Einfach»: Register Elemente, Hinweise beim ersten Start (ROKA 15.12.2026)
        src/app/SimpleElements.cpp
        src/app/SimpleIcons.cpp
        src/app/SimpleStickers.cpp
        # Elemente Runde 3: Formen, Linien, Fotorahmen, Raster; Linienenden in der Kontextleiste
        src/app/SimpleLibrary.cpp
        src/app/PropertyBarLineEnds.cpp
        src/app/SimpleGraphics.cpp
        src/app/SimpleGraphicsPane.cpp
        src/app/SimpleMockups.cpp
        src/app/CanvasMockup.cpp
        src/app/PropertyBarMockup.cpp
        src/app/PropertyBarBackground.cpp
        src/app/SimpleElementsRegister.cpp
        src/app/SimpleLayouts.cpp
        src/app/TemplatesEmptyState.cpp
        src/app/TemplatePages.cpp
        src/app/SimpleUsage.cpp
        src/app/SimpleTemplateDetail.cpp
        # «Einfach»: Tabellen nach Zweck, Diagramm-Galerie (ROKA 15.12.2026, Runde 3)
        src/app/SimpleTables.cpp
        src/app/SimpleChartGallery.cpp
        src/app/PropertyBarTable.cpp
        src/app/SimpleHints.cpp
        src/app/EditorSimple.cpp
        src/app/EditorSimpleText.cpp
        src/app/SimpleContext.cpp
        src/app/PropertyBarCompactExtras.cpp
        # Stil des Dokuments, Texteffekte, Schriftkombinationen (Teil B, ROKA 16.12.2026)
        src/app/SimpleStyles.cpp
        src/app/SimpleStylesPane.cpp
        src/app/SimpleTextEffects.cpp
        src/app/SimpleFontCombos.cpp
        src/app/MainWindowSimpleMenu.cpp
        # Links und Alternativtext (Teil D, ROKA 15.12.2026)
        src/app/EditorLinks.cpp
        src/app/LinkDialog.cpp
        src/app/MainWindowLinks.cpp
        src/app/OutputLinks.cpp
        # Befehlssuche, Vor dem Druck prüfen, Sicherheitsabstand und Spalten (Teil C, ROKA 15.12.2026)
        src/app/CommandSearch.cpp
        src/app/MainWindowCommandSearch.cpp
        src/app/PrintCheck.cpp
        src/app/PrintCheckDialog.cpp
        src/app/PrintDialog.cpp
        src/app/SimpleColumnsDialog.cpp
        src/app/MainWindowPrintCheck.cpp
        src/app/MainWindowSimple.cpp
        src/app/MainWindowSwitchers.cpp
        src/app/ShadowTool.cpp
        src/app/BlockShadowTool.cpp
        src/app/MosaicDialogs.cpp
        src/app/InteractiveTools.cpp
        src/app/ShapingDocker.cpp
        src/app/CornersDocker.cpp
        src/app/TextDockers.cpp
        src/app/PathEffectsDocker.cpp
        src/app/PrintMerge.cpp
        src/app/TiledClones.cpp
        src/app/CollectOutput.cpp
        src/app/LiveSketchTool.cpp
        src/app/ExternalMcp.cpp
        src/app/MediaDocker.cpp
        src/app/MainWindow.cpp
        src/app/Canvas.cpp
        src/app/Ruler.cpp
        src/app/SnapEngine.cpp
        src/app/BaselineGridOptions.cpp
        src/app/PickTool.cpp
        src/app/ZoomTool.cpp
        src/app/RectangleTool.cpp
        src/app/PropertyBar.cpp
        src/app/ObjectManager.cpp
        src/app/PagesDocker.cpp
        src/app/ColorPalette.cpp
        src/app/DocumentPalette.cpp
        src/app/AdjustmentsDocker.cpp
        src/app/RemoteDocument.cpp
        src/app/TemplateLibrary.cpp
        src/app/TemplateRefresh.cpp
        src/app/SingleInstance.cpp
        src/app/TemplateDialog.cpp
        src/app/ExpressionSpinBox.cpp
        src/app/Blur.cpp
        src/app/ArtisticMediaTool.cpp
        src/app/EffectTool.cpp
        src/app/NodePopup.cpp
        src/app/DisplayDepth.cpp
        src/app/TextTool.cpp
        src/app/TraceDialog.cpp
        src/app/Ai.cpp
        src/app/AiTools.cpp
        src/app/AiChat.cpp
        src/app/AiPanel.cpp
        src/app/AiImageDialog.cpp
        src/app/AiExpandDialog.cpp
        src/app/AiImageJob.cpp
        src/app/AiArtDialog.cpp
        src/app/AiGenerate.cpp
        src/app/AiGenerateDialog.cpp
        src/app/TocDialog.cpp
        src/app/CrossRefDialog.cpp
        src/app/StyleDialog.cpp
        src/app/MenuIcons.cpp
        src/app/CustomToolbars.cpp
        src/app/CutoutAssistant.cpp
        src/app/SubjectFinder.cpp
        src/app/ModelDownload.cpp
        src/app/DirectMlDownload.cpp
        src/app/DirectMlOffer.cpp
        src/app/UpscaleDialog.cpp
        src/app/McpServer.cpp
        src/app/ClaudeCode.cpp
        src/app/WebSearch.cpp
        src/app/ImageSearch.cpp
        src/app/ImageSearchDialog.cpp
        src/app/ImageDialogs.cpp
        src/app/CorrectionDialogs.cpp
        src/app/BezierTool.cpp
        src/app/CutTools.cpp
        src/app/FlyoutButton.cpp
        src/app/UiScale.cpp
        src/app/TangentaStyle.cpp
        src/app/Theme.cpp
        src/app/Splash.cpp
        src/app/Season.cpp
        src/app/StartPanel.cpp
        src/app/TemplateSearch.cpp
        src/app/BusyStripe.cpp
        src/app/LanguageBar.cpp
        src/app/LanguagePicker.cpp
        src/app/PageTranslator.cpp
        src/app/UpdateCheck.cpp
        src/app/FeedbackDialog.cpp
        src/app/MaterialDownloader.cpp
        src/app/HelpWindow.cpp
        src/app/HelpButton.cpp
        src/app/Language.cpp
        src/app/FreehandTool.cpp
        src/app/ShapeTool.cpp
        src/app/ColorDialog.cpp
        src/app/GradientDialog.cpp
        src/app/InteractiveFillTool.cpp
        src/app/Palette.cpp
        src/app/Icons.cpp
        # «Einfach» › Elemente als Daten (data/elements-<abschnitt>.rcc) und ihr Exporter (nur Werkzeug und Tests)
        src/app/ElementData.cpp
        src/app/ElementExport.cpp
        # Texte der Elementdaten für lupdate (vom Exporter erzeugt, nicht übersetzt eingebunden)
        src/app/ElementStrings.h
    )
    target_include_directories(vekapp PUBLIC src/app)
    target_link_libraries(vekapp PUBLIC vekcore Qt6::Widgets Qt6::Svg Qt6::PrintSupport Qt6::Qml Qt6::Network)
    if(WIN32)
        # Farbtiefe des Bildschirms (DisplayDepth); dunkle Titelleisten (Theme)
        target_link_libraries(vekapp PRIVATE dxgi dxguid dwmapi)
    endif()

    # Symbole (eigene Zeichnungen aus tools/make-icons.py) fest eingebettet
    file(GLOB VEK_ICONS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} resources/icons/*.svg)
    qt_add_resources(vekapp "icons" PREFIX "/icons" BASE resources/icons FILES ${VEK_ICONS})

    # Programmzeichen (tools/make-logo.py): SVG plus eigene Schnitte für kleine Grössen
    # Übersetzungen der Oberfläche (Quelltexte deutsch); .ts nachführen mit
    # cmake --build <build> --target update_translations, die .qm landen als :/i18n/tangenta_<sprache>.qm
    # (nicht in der exe: je Sprache lang/<sprache>.rcc mit Übersetzung und Hilfe, unten)
    set(VEK_QM_FILES "")
    if(Qt6LinguistTools_FOUND)
    qt_add_translations(TARGETS vekapp
        SOURCE_TARGETS vekcore vekapp
        TS_FILES translations/tangenta_en.ts translations/tangenta_fr.ts translations/tangenta_it.ts
                 translations/tangenta_es.ts translations/tangenta_pt.ts translations/tangenta_zh.ts
        QM_FILES_OUTPUT_VARIABLE VEK_QM_FILES
        LUPDATE_OPTIONS -source-language de -locations none -no-obsolete)
    endif()
    # Benutzerhilfe (tools/build-help.py aus docs/help): je Sprache im Sprachpaket, die Bilder in lang/help-images.rcc;
    # auch Deutsch als Datei (Rückfall der Hilfe), nur die Oberfläche ist deutsch ohne Datei
    foreach(lang de en fr it es pt zh)
        file(GLOB VEK_HELP_LANG ${CMAKE_CURRENT_SOURCE_DIR}/resources/help/${lang}/*.html ${CMAKE_CURRENT_SOURCE_DIR}/resources/help/${lang}/*.json)
        set(VEK_PACK "")
        set(VEK_PACK_DEPENDS ${VEK_HELP_LANG})
        vek_qrc_group(VEK_PACK /help/${lang} ${CMAKE_CURRENT_SOURCE_DIR}/resources/help/${lang} ${VEK_HELP_LANG})
        foreach(qm ${VEK_QM_FILES})
            get_filename_component(qmName "${qm}" NAME)
            if(qmName STREQUAL "tangenta_${lang}.qm")
                get_filename_component(qmDir "${qm}" DIRECTORY)
                vek_qrc_group(VEK_PACK /i18n ${qmDir} ${qm})
                list(APPEND VEK_PACK_DEPENDS ${qm})
            endif()
        endforeach()
        vek_binary_resource(lang_${lang} lang/${lang}.rcc "${VEK_PACK}" ${VEK_PACK_DEPENDS})
        add_dependencies(vekapp vekpack_lang_${lang})
    endforeach()
    file(GLOB VEK_HELP_IMAGES ${CMAKE_CURRENT_SOURCE_DIR}/resources/help/img/*)
    set(VEK_PACK "")
    vek_qrc_group(VEK_PACK /help/img ${CMAKE_CURRENT_SOURCE_DIR}/resources/help/img ${VEK_HELP_IMAGES})
    vek_binary_resource(help_images lang/help-images.rcc "${VEK_PACK}" ${VEK_HELP_IMAGES})
    add_dependencies(vekapp vekpack_help_images)
    # «Einfach» › Elemente › Symbole: Tabler Icons (MIT, tools/tabler-icons.py) und eigene Stichwörter, stark komprimiert
    # Als Datei data/elements.rcc, angemeldet erst beim Öffnen von Elemente › Symbole bzw. Grafiken
    set(VEK_ELEMENT_FILES resources/elements/tabler-icons.tsv resources/elements/icon-keywords.txt resources/elements/graphics-keywords.txt)
    set(VEK_PACK "")
    vek_qrc_group(VEK_PACK /elements ${CMAKE_CURRENT_SOURCE_DIR}/resources/elements ${VEK_ELEMENT_FILES})
    vek_binary_resource(elements data/elements.rcc "${VEK_PACK}" ${VEK_ELEMENT_FILES})
    add_dependencies(vekapp vekpack_elements)
    # Nur diese Datei kennt den Quellordner des Grafikpakets (keine neue Definition für alle Ziele)
    set_source_files_properties(src/app/SimpleGraphics.cpp PROPERTIES COMPILE_DEFINITIONS VEK_GRAPHICS_SOURCE="${VEK_GRAPHICS_SOURCE}")
    qt_add_resources(vekapp "claude-skill" PREFIX "/claude-skill" BASE resources/claude-skill FILES resources/claude-skill/SKILL.md)
    # Etikettenkatalog: gLabels-Vorlagen (MIT), tools/convert-label-templates.py
    qt_add_resources(vekapp "labels" PREFIX "/labels" BASE resources/labels FILES resources/labels/labels.json
        resources/labels/LICENSE-glabels-templates.txt)
    qt_add_resources(vekapp "brand" PREFIX "/brand" BASE resources/brand FILES
        resources/brand/tangenta.svg resources/brand/tangenta-mark.svg resources/brand/santa-hat.svg
        resources/brand/tangenta-16.png resources/brand/tangenta-24.png
        resources/brand/tangenta-32.png resources/brand/tangenta-48.png
        resources/brand/tangenta-64.png resources/brand/tangenta-128.png
        resources/brand/tangenta-256.png)

    if(WIN32)
        set(TANGENTA_RC ${CMAKE_CURRENT_SOURCE_DIR}/resources/brand/tangenta.rc)
        # Versionsangaben (Herausgeber, Copyright) in den Dateieigenschaften: Nummern für FILEVERSION
        # (als erzeugte Kopfdatei: Anführungszeichen in -D gehen auf dem Weg über windres verloren)
        file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h CONTENT
            "${VEK_RC_HEADER}")
        # OBJECT_DEPENDS: windres meldet keine Abhängigkeiten, eine neue Baunummer übersetzte die .rc sonst nicht neu
        set_source_files_properties(${TANGENTA_RC} PROPERTIES INCLUDE_DIRECTORIES ${CMAKE_CURRENT_BINARY_DIR}/generated
            OBJECT_DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h)
    elseif(APPLE)
        set(TANGENTA_RC ${CMAKE_CURRENT_SOURCE_DIR}/resources/brand/tangenta.icns)
        set_source_files_properties(${TANGENTA_RC} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    endif()
    # Entrauscher Intel Open Image Denoise (Apache 2.0): entpackte Ausgabe von github.com/RenderKit/oidn/releases;
    # TANGENTA lädt die Bibliothek zur Laufzeit (src/core/Denoise3D.cpp), ohne sie bleibt das Bild unverändert
    set(VEK_OIDN_DIR "" CACHE PATH "Open Image Denoise 2.x (Ordner mit bin/ bzw. lib/)")
    if(NOT VEK_OIDN_DIR AND EXISTS "$ENV{USERPROFILE}/deps/oidn-2.5.1.x64.windows")
        set(VEK_OIDN_DIR "$ENV{USERPROFILE}/deps/oidn-2.5.1.x64.windows")
    endif()
    if(NOT VEK_OIDN_DIR AND EXISTS "$ENV{HOME}/deps/oidn-2.5.1.x86_64.linux")
        set(VEK_OIDN_DIR "$ENV{HOME}/deps/oidn-2.5.1.x86_64.linux")
    endif()
    if(VEK_OIDN_DIR)
        if(WIN32)
            file(GLOB VEK_OIDN_RUNTIME "${VEK_OIDN_DIR}/bin/OpenImageDenoise.dll" "${VEK_OIDN_DIR}/bin/OpenImageDenoise_core.dll"
                 "${VEK_OIDN_DIR}/bin/OpenImageDenoise_device_cpu.dll" "${VEK_OIDN_DIR}/bin/OpenImageDenoise_device_cuda.dll"
                 "${VEK_OIDN_DIR}/bin/tbb12.dll")
        else()
            file(GLOB VEK_OIDN_RUNTIME "${VEK_OIDN_DIR}/lib/libOpenImageDenoise.so*" "${VEK_OIDN_DIR}/lib/libOpenImageDenoise_core.so*"
                 "${VEK_OIDN_DIR}/lib/libOpenImageDenoise_device_cpu.so*" "${VEK_OIDN_DIR}/lib/libOpenImageDenoise_device_cuda.so*"
                 "${VEK_OIDN_DIR}/lib/libtbb.so*")
        endif()
        file(COPY ${VEK_OIDN_RUNTIME} DESTINATION ${CMAKE_BINARY_DIR} FOLLOW_SYMLINK_CHAIN)
        message(STATUS "Open Image Denoise: ${VEK_OIDN_DIR}")
    endif()
    # Exporter der Elementdaten (tools/element-export): schreibt resources/elements neu, prüft und zeichnet Kontaktbögen
    qt_add_executable(tangenta-element-export tools/element-export/main.cpp)
    target_link_libraries(tangenta-element-export PRIVATE vekapp)
    qt_add_executable(tangenta src/app/main.cpp ${TANGENTA_RC})
    target_link_libraries(tangenta PRIVATE vekapp)
    # Ausgelieferte exe ohne Symboltabelle (rund 6 MB kleiner); Fehlersuche mit RelWithDebInfo
    if(MINGW OR (UNIX AND NOT APPLE))
        target_link_options(tangenta PRIVATE $<$<CONFIG:Release,MinSizeRel>:-s>)
    endif()
    target_compile_definitions(tangenta PRIVATE VEK_VERSION="${PROJECT_VERSION}")
    set_target_properties(tangenta PROPERTIES WIN32_EXECUTABLE ON)

    if(APPLE)
        # App-Paket TANGENTA.app; Qt-Bibliotheken bringt packaging/macos/package-macos.sh hinein
        set_target_properties(tangenta PROPERTIES
            MACOSX_BUNDLE ON
            OUTPUT_NAME TANGENTA
            MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/packaging/macos/Info.plist.in
            MACOSX_BUNDLE_GUI_IDENTIFIER ch.tangenta.Tangenta
            MACOSX_BUNDLE_BUNDLE_NAME TANGENTA
            MACOSX_BUNDLE_ICON_FILE tangenta.icns
            MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
            MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION})
        add_custom_command(TARGET tangenta POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${VEK_DICTIONARY_SOURCE}
                    $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/dictionaries
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${VEK_MATERIALS3D_SOURCE}
                    $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/materials3d
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${VEK_GRAPHICS_SOURCE}
                    $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/graphics
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${VEK_MOCKUPS_SOURCE}
                    $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/mockups
            # Sprachpakete und Daten ausserhalb des Programms (src/core/ResourcePacks.h)
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_BINARY_DIR}/lang $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/lang
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_BINARY_DIR}/data $<TARGET_BUNDLE_CONTENT_DIR:tangenta>/Resources/data)
    endif()

    if(UNIX AND NOT APPLE)
        include(GNUInstallDirs)
        install(TARGETS tangenta RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
        if(VEK_OIDN_RUNTIME)
            install(FILES ${VEK_OIDN_RUNTIME} DESTINATION lib/tangenta)
        endif()
        install(FILES resources/brand/tangenta.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
        install(DIRECTORY resources/dictionaries/ DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/dictionaries)
        install(DIRECTORY resources/materials3d/ DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/materials3d)
        install(FILES resources/graphics/graphics.pack DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/graphics)
        install(FILES resources/mockups/mockups.tgm DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/mockups)
        # Sprachpakete (lang/<sprache>.rcc) und Daten (data/*.rcc) aus dem Bauordner
        install(DIRECTORY ${CMAKE_BINARY_DIR}/lang/ DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/lang)
        install(DIRECTORY ${CMAKE_BINARY_DIR}/data/ DESTINATION ${CMAKE_INSTALL_DATADIR}/tangenta/data)
        install(FILES resources/brand/tangenta.svg
                DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
        foreach(size 16 24 32 48 64 128 256 512)
            install(FILES resources/brand/tangenta-${size}.png
                    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/${size}x${size}/apps
                    RENAME tangenta.png)
        endforeach()
    endif()
endif()

# Eigenes Windows-Setup (ROKA 14.12.2026): Oberfläche und erhöhter Teil tangenta-setup.exe (Qt Widgets, ohne
# vekcore), vom Stub packaging/windows/setup-stub.cpp entpackt; tools/package-windows.ps1 baut das Paket
if(WIN32 AND VEK_BUILD_SETUP)
    add_library(veksetup STATIC
        src/setup/SetupManifest.cpp
        src/setup/SetupPlan.cpp
        src/setup/SetupTexts.cpp
        src/setup/SetupSystem.cpp
        src/setup/SetupEngine.cpp
        src/setup/SetupWorker.cpp
        src/setup/SetupWindow.cpp
        src/core/BundledFontIndex.cpp
        # DirectML von nuget.org laden (wie das Programm; ROKA 16.12.2026)
        src/app/DirectMlDownload.cpp
        src/core/ZipRange.cpp)
    target_include_directories(veksetup PUBLIC src/setup ${CMAKE_CURRENT_BINARY_DIR}/generated PRIVATE src/core src/app)
    target_link_libraries(veksetup PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network PRIVATE miniz msi advapi32 shell32 dxgi dxguid)
    qt_add_resources(veksetup "setupui" PREFIX "/setup" BASE packaging/windows/setup-ui FILES
        packaging/windows/setup-ui/logo.png packaging/windows/setup-ui/logo@2x.png
        packaging/windows/setup-ui/Inter-400.ttf packaging/windows/setup-ui/Inter-600.ttf)
    qt_add_resources(veksetup "setupfonts" PREFIX "/fonts" BASE packaging/fonts FILES packaging/fonts/fonts-recommended.json)
    # Symbol und Versionsangaben (Herausgeber, Copyright) wie bei tangenta.exe
    # (Baunummer im 4. Feld, VEK_RC_HEADER oben)
    file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h CONTENT "${VEK_RC_HEADER}")
    set(VEK_SETUP_RC ${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/tangenta-setup.rc)
    set_source_files_properties(${VEK_SETUP_RC} PROPERTIES INCLUDE_DIRECTORIES "${CMAKE_CURRENT_BINARY_DIR}/generated;${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows"
        OBJECT_DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/generated/tangenta-version-rc.h)
    qt_add_executable(tangenta-setup src/setup/main.cpp ${VEK_SETUP_RC})
    target_link_libraries(tangenta-setup PRIVATE veksetup)
    target_include_directories(tangenta-setup PRIVATE src/core)
endif()

if(VEK_BUILD_TESTS)
    enable_testing()
    qt_add_executable(tst_core tests/tst_core.cpp)
    target_link_libraries(tst_core PRIVATE vekcore Qt6::Test miniz)
    add_test(NAME tst_core COMMAND tst_core)
    # offscreen findet unter Windows ohne Schriftverzeichnis keine Systemschriften
    set(VEK_TEST_ENV "QT_QPA_PLATFORM=offscreen")
    if(WIN32)
        list(APPEND VEK_TEST_ENV "QT_QPA_FONTDIR=$ENV{SystemRoot}/Fonts")
    endif()
    # Linux: jedes Testprogramm bekommt eigene Home-, Einstellungs-, Daten-, Cache- und Temp-Ordner im
    # Bauordner. So stören sich die Programme bei «ctest -j» nicht (gemeinsame QSettings, feste Dateinamen
    # in /tmp), und Einstellungen des Benutzers fliessen nicht in die Tests ein.
    function(vek_test_environment test)
        set(env ${VEK_TEST_ENV})
        if(UNIX AND NOT APPLE)
            set(home ${CMAKE_BINARY_DIR}/test-home/${test})
            file(MAKE_DIRECTORY ${home}/config ${home}/data ${home}/cache ${home}/tmp)
            list(APPEND env HOME=${home} XDG_CONFIG_HOME=${home}/config XDG_DATA_HOME=${home}/data
                 XDG_CACHE_HOME=${home}/cache TMPDIR=${home}/tmp)
        endif()
        set_tests_properties(${test} PROPERTIES ENVIRONMENT "${env}")
    endfunction()
    vek_test_environment(tst_core)
    # Echtes 3D: Raytracer auf CPU und GPU (Vulkan/Direct3D/OpenGL/CUDA, soweit vorhanden)
    qt_add_executable(tst_render tests/tst_render.cpp)
    target_link_libraries(tst_render PRIVATE vekcore Qt6::Test Qt6::GuiPrivate)
    target_compile_definitions(tst_render PRIVATE VEK_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    target_compile_definitions(tst_core PRIVATE VEK_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    # tst_core ist inzwischen ebenso gross: MinGW braucht auch hier das grosse Objektformat
    if(MINGW)
        target_compile_options(tst_core PRIVATE -Wa,-mbig-obj)
    endif()
    add_test(NAME tst_render COMMAND tst_render)
    vek_test_environment(tst_render)

    if(VEK_BUILD_APP)
        qt_add_executable(tst_tools tests/tst_tools.cpp tests/thumbs_probe.cpp)
        target_link_libraries(tst_tools PRIVATE vekapp Qt6::Test)
        # Startmessung: der Test startet das Programm mit --startup-trace aus dem Bauordner
        add_dependencies(tst_tools tangenta)
        if(WIN32)
            # Explorer-Vorschau: Test lädt die DLL aus dem Bauordner
            add_dependencies(tst_tools tangenta-thumbs)
            target_link_libraries(tst_tools PRIVATE shlwapi)
        endif()
        # Viele Tests in einer Datei: MinGW braucht das grosse Objektformat
        if(MINGW)
            target_compile_options(tst_tools PRIVATE -Wa,-mbig-obj)
        endif()
        target_compile_definitions(tst_tools PRIVATE VEK_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
        add_test(NAME tst_tools COMMAND tst_tools)
        vek_test_environment(tst_tools)
        # Release-Prüfung: alle Menübefehle, Dialoge und Werkzeuge im Hauptfenster (docs/release-tests.md)
        qt_add_executable(tst_release tests/tst_release.cpp)
        target_link_libraries(tst_release PRIVATE vekapp Qt6::Test)
        target_compile_definitions(tst_release PRIVATE VEK_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
        add_test(NAME tst_release COMMAND tst_release)
        vek_test_environment(tst_release)
        set_property(TARGET tst_tools tst_release PROPERTY AUTOGEN_ORIGIN_DEPENDS OFF)
    endif()
    if(WIN32 AND VEK_BUILD_SETUP)
        # Setup: Auswahl → MSI-Eigenschaften, Platzbedarf, Manifest, Paketformat, Seiten im Probelauf
        qt_add_executable(tst_setup tests/tst_setup.cpp)
        # miniz: Testpaket für den DirectML-Teilabruf; src/app: DirectMlDownload.h
        target_link_libraries(tst_setup PRIVATE veksetup miniz Qt6::Test bcrypt cabinet)
        target_include_directories(tst_setup PRIVATE src/core src/app packaging/windows)
        target_compile_definitions(tst_setup PRIVATE VEK_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
        add_test(NAME tst_setup COMMAND tst_setup)
        vek_test_environment(tst_setup)
    endif()
    # moc der Testprogramme braucht nur die Quelldateien, nicht die fertigen Bibliotheken: so beginnt
    # das Übersetzen der grossen Testdateien (tst_tools.cpp allein mehrere Minuten) gleich am Anfang
    # und nicht erst, wenn vekapp fertig ist
    set_property(TARGET tst_core tst_render PROPERTY AUTOGEN_ORIGIN_DEPENDS OFF)
endif()
