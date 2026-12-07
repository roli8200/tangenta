# Archivos, importación, exportación e impresión

Este capítulo describe qué formatos de archivo lee y escribe TANGENTA, y cómo guardar, exportar, generar PDF, imprimir e imponer documentos para la impresión.

## Formatos de archivo {#formats}

| Formato | Abrir / Importar | Exportar |
|---|---|---|
| VEK (documento de TANGENTA) | sí | Guardar |
| CDR, CMX | sí | CDR (versión 16/X6 y 13/X3) |
| PDF | sí | sí |
| AI (Adobe Illustrator) | sí | sí |
| SVG | sí | sí |
| EPS, PS | sí (mediante Ghostscript) | EPS |
| DXF | sí | sí |
| PNG, JPEG, TIFF, WebP, BMP, GIF | sí | sí |
| PSD, PCX | sí | sí |
| ICO | sí | sí |
| Datos RAW de cámara (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | sí | |
| HTML | | sí |
| TTF (glifos de fuente) | | sí |

### Abrir e importar

- **Archivo > Abrir …** (`Ctrl+O`) abre un archivo como documento independiente. Los archivos vectoriales (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) reciben un documento nuevo con su tamaño de página; cada página del archivo se convierte en una página del documento. Las imágenes se abren en un documento A4 nuevo.
- **Archivo > Importar …** (`Ctrl+I`) coloca uno o varios archivos en el documento actual. Un archivo vectorial llega como grupo a la página actual.

Si un archivo de TANGENTA contiene el mismo número de objeto más de una vez (por ejemplo, procedente de un script que genera archivos), TANGENTA hace que los números sean únicos al abrirlo. Las referencias como el texto en trayecto, los clones y los conectores apuntan entonces al objeto de la misma página. Un mensaje indica cuántos números y referencias se han ajustado; revise el documento y guárdelo. El texto en trayecto solo sigue un trayecto situado en la misma página o en la página maestra.

Los archivos vectoriales se leen como curvas y texto editables. Si faltan fuentes utilizadas en el archivo, TANGENTA pregunta si debe sustituirlas o convertirlas en curvas (consulte [Sustitución de fuentes al abrir](06-text.md#dlg-font-match)).

| Formato | Notas |
|---|---|
| PDF, AI | TANGENTA lee directamente los archivos PDF y los archivos AI compatibles con PDF; los archivos AI más antiguos, mediante Ghostscript. |
| EPS, PS | se convierten a PDF mediante Ghostscript y después se leen |
| SVG | incluidos los archivos de Inkscape |
| DXF | dibujos de programas CAD |
| Imágenes | consulte [Mapas de bits](08-bitmaps.md) |

### Archivos de CorelDRAW (CDR, CMX) {#cdr}

TANGENTA abre directamente los archivos CDR y CMX, sin ningún programa adicional. Importa curvas, rellenos (incluidos los rellenos degradados y los rellenos de malla), contornos, transparencia, contenido de PowerClip (como SuperClip en TANGENTA), texto, capas y todas las páginas.

Al exportar, elija como tipo de archivo entre **CDR – dibujo vectorial (versión 16, X6)** y **CDR – dibujo vectorial (versión 13, X3)**. Se escriben las curvas, los rellenos, los contornos, las capas y las páginas.

## Guardar

- **Archivo > Guardar** (`Ctrl+S`) guarda en el formato de TANGENTA `.vek`.
- **Archivo > Guardar como …** (`Ctrl+Shift+S`) guarda con un nombre nuevo.

Los archivos de TANGENTA (`.vek`) son archivos ZIP; las imágenes insertadas se guardan en ellos sin cambios. En **Herramientas > Opciones > Espacio de trabajo > Guardar**, active **Crear copia de seguridad al guardar**.

En Windows, puede establecer en **Herramientas > Opciones > Global > Filtros > Asociar** que los archivos `.vek` se abran en TANGENTA al hacer doble clic en ellos.

## Plantillas {#templates}

Una plantilla (extensión **.vte**) es un documento a partir del cual se crean documentos nuevos una y otra vez: papel con membrete, un calendario, un folleto con una maquetación fija. Se comporta como una plantilla de Word:

- **Archivo > Guardar como plantilla …** guarda una copia del documento como plantilla en su **carpeta de plantillas propia** (de forma predeterminada «TANGENTA-Vorlagen» en Documentos), con una imagen de vista previa de la primera página. Una subcarpeta se convierte en una categoría del cuadro de diálogo de plantillas. El documento abierto conserva su nombre.
- **Archivo > Nuevo desde plantilla …** (también en la página de inicio) abre el **cuadro de diálogo de plantillas**: las categorías a la izquierda (folletos, invitaciones, tarjetas de visita …, además de «Todas las plantillas» y «Mis plantillas»), las plantillas como mosaicos con imágenes de vista previa a la derecha y un cuadro de búsqueda arriba. Un doble clic o **Nuevo documento** abre un **documento nuevo sin título** con el contenido de la plantilla; la plantilla en sí no cambia. **Examinar …** elige una plantilla o un dibujo de otra carpeta. Un doble clic en un archivo .vte en el Explorador también crea un documento nuevo.

### Carpetas de plantillas {#template-folders}

TANGENTA lee las plantillas de dos carpetas, ambas establecidas en **Herramientas > Opciones … > Global > Plantillas**:

| Carpeta | Valor predeterminado | Contenido |
|---|---|---|
| **Global** (para todos los usuarios) | `C:\ProgramData\Tangenta\Vorlagen` | las plantillas incluidas (instaladas por el programa de instalación) y las plantillas de empresa del departamento de TI; solo los administradores pueden escribir |
| **Propia** (local, por usuario) | `Documents\TANGENTA-Vorlagen` | sus propias plantillas |

El departamento de TI también puede establecer las carpetas mediante el registro o las directivas de grupo, por ejemplo una unidad de red con plantillas de empresa:

| Clave | Valor | Significado |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | carpeta global para todos los usuarios (el programa de instalación escribe el valor predeterminado) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1`: esta carpeta se aplica siempre y el campo de las opciones queda bloqueado; `0` (predeterminado): la elección del usuario tiene preferencia |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | carpeta global elegida por el usuario (TANGENTA la escribe cuando se cambia en las opciones) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | la carpeta de plantillas propia del usuario |

Orden para la carpeta global: ajuste de TI con prioridad; si no, la elección del usuario (opciones o HKCU); si no, el ajuste de TI sin prioridad; si no, `C:\ProgramData\Tangenta\Vorlagen`. Una actualización de TANGENTA solo sustituye las plantillas incluidas; las añadidas se conservan.

#### Linux y macOS {#template-folders-linux-mac}

| Sistema | Carpeta global (predeterminada) | Ajuste de TI |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (paquete **tangenta-templates**) | archivo `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (incluido en el paquete) | el mismo archivo `/etc/tangenta/tangenta.ini` del equipo |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` (parte «Templates» del paquete de instalación) | perfil o archivo `ch.tangenta.Tangenta.plist` |

En Linux, los paquetes solo crean la carpeta vacía `/etc/tangenta`; **sin** `tangenta.ini`, cada usuario puede elegir la carpeta global en las opciones. Si el departamento de TI quiere establecerla, crea (como root) este archivo:

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/company/tangenta-templates
# 1 (default): this folder always applies, the field in the options is locked
# 0: only a suggestion, the user's choice comes first
GlobalTemplateFolderHasPriority=1
```

- Si falta `GlobalTemplateFolderHasPriority`, se aplica `1`: quien crea el archivo establece la carpeta. `0` o `false` la convierten en una simple sugerencia.
- Si `GlobalTemplateFolder` está vacío o falta el archivo, se aplica la elección del usuario o el valor predeterminado de la tabla.
- El Flatpak lee el archivo del equipo en modo de solo lectura (dentro del sandbox, en `/run/host/etc/tangenta/tangenta.ini`). La carpeta debe ser visible para el Flatpak, es decir, estar en la carpeta personal, en `/media` o en `/run/media`; de lo contrario, conceda acceso con `flatpak override --filesystem=<folder>:ro ch.tangenta.Tangenta`.
- TANGENTA lee el archivo cuando se abren las opciones o el cuadro de diálogo de plantillas; no es necesario reiniciar.

En macOS se aplican las mismas claves `GlobalTemplateFolder` (texto) y `GlobalTemplateFolderHasPriority` (número o sí/no, predeterminado 1) en el nivel superior de la configuración de `ch.tangenta.Tangenta`. TANGENTA lee primero un perfil de configuración distribuido (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM) y, si no lo hay, `/Library/Preferences/ch.tangenta.Tangenta.plist`, creado por ejemplo con:

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Company/TANGENTA-Templates"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

En Linux y macOS, TANGENTA recuerda la elección del usuario solo en su propia configuración (sin registro).

#### Trabajar con plantillas

- **Guardar** pide un nombre la primera vez (sugerencia: el nombre de la plantilla) y escribe un documento normal. La plantilla en sí no cambia.
- **Campos de fecha:** escriba campos entre corchetes en la plantilla y TANGENTA rellenará la fecha de hoy al abrirla: **[YYYY]** año (2027), **[YY]** (27), **[YYYY+1]** año siguiente o **[YYYY-1]** año anterior (p. ej. para tarjetas de Año Nuevo en diciembre), **[MM]** mes (03), **[M]** (3), **[MMM]** nombre del mes (marzo), **[DD]** día (06), **[D]** (6), **[DDDD]** día de la semana (sábado), **[HH]** hora (09), **[H]** (9), **[mm]** minuto, **[ss]** segundo. Las mayúsculas y minúsculas importan (**[MM]** mes, **[mm]** minuto). Los nombres de los meses y de los días de la semana están en el idioma de la página. Ejemplo: «Londres, [D] de [MMM] de [YYYY]». En la propia plantilla, los campos se quedan como están.
- Para cambiar una plantilla, cree un documento a partir de ella, ajústelo y guárdelo con **Guardar como plantilla …** con el mismo nombre.

En **Herramientas > Opciones … > Espacio de trabajo > General**, **Al iniciar TANGENTA: Nuevo documento desde plantilla** empieza directamente con la elección de una plantilla.

## Exportar {#dlg-export}

**Archivo > Exportar …** (`Ctrl+E`) escribe el documento o la selección en otro formato.

1. En el cuadro de diálogo de archivo, elija el **tipo de archivo** y el nombre. Si no escribe ninguna extensión, TANGENTA añade la del tipo seleccionado. TANGENTA recuerda la carpeta y el formato.
2. Según el formato, a continuación aparece un cuadro de diálogo **Exportar – …** con ajustes.
3. Haga clic en **Exportar**.

![Cuadro de diálogo Exportar – PNG con resolución, anchura y altura](img/dlg-export.png)

**Solo objetos seleccionados** genera solo la selección (un rectángulo alrededor de los objetos seleccionados). Si hay algo seleccionado, la casilla ya está marcada. Debajo se muestra el tamaño del área en mm.

### Formatos vectoriales

| Formato | Notas |
|---|---|
| **SVG – Scalable Vector Graphics** | para sitios web y otros programas vectoriales |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | El formato no puede representar transparencias, sombras, desenfoques ni lentes. Estas zonas se insertan junto con lo que hay debajo como imagen exactamente con su forma; todo lo opaco sigue siendo vectorial. La resolución para ello se elige en **Rasterizar transparencias a:**. |
| **DXF – AutoCAD** | para CAD, láseres y plotters; transparencia como en EPS |
| **CDR – dibujo vectorial** | versión 16 (X6) o 13 (X3), consulte [CDR](#cdr) |
| **TTF – fuente TrueType (selección como glifo)** | Los objetos seleccionados se convierten en un glifo de una fuente. Se especifican **Nombre de la fuente:**, **Carácter:**, **Altura del objeto:**, **Borde inferior (línea base = 0):** y **Espaciado a izquierda y derecha:** en unidades de fuente (un eme = 1000 unidades). Una fuente de TANGENTA existente se amplía. |

### Formatos de imagen

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD y PCX:

| Ajuste | Efecto |
|---|---|
| **Resolución** | en ppp; el tamaño en píxeles resulta del área y la resolución |
| **Anchura**, **Altura** | en píxeles; al cambiarlas cambia la resolución y se mantiene la relación de aspecto |
| **Modo de color:** | **Color RGB (24 bits)**, **Escala de grises (8 bits)** o **Blanco y negro (1 bit)** |
| **Fondo transparente** | solo para formatos con transparencia (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Calidad:** | para JPEG y WebP, 1–100% (predeterminado 90%) |

### HTML

**HTML – todas las páginas** como tipo de archivo, o **Archivo > Publicar en la web: HTML …**, escribe todas las páginas del documento como página web.

## PDF {#dlg-pdf}

Puede crear un PDF de dos maneras:

- **Archivo > Compartir como PDF …**: en el cuadro de diálogo de guardar, elija un valor preestablecido en **Valor preest. de PDF:**; **Configuración …** abre todos los ajustes.
- **Archivo > Exportar …** con el tipo de archivo PDF abre directamente el cuadro de diálogo **Configuración de PDF**. Si hay algo seleccionado, el rango de exportación se establece en **Selección**.

Los valores preestablecidos integrados son **Preimpresión**, **Web**, **Distribución de documentos**, **Edición**, **PDF/X-1a**, **PDF/X-3**, **Archivar (CMYK)** y **Archivar (RGB)**. Use **+** para guardar los ajustes actuales como valor preestablecido propio y **−** para eliminar un valor preestablecido propio. TANGENTA recuerda el último valor preestablecido utilizado.

![Configuración de PDF, pestaña General](img/dlg-pdf.png)

| Pestaña | Ajustes principales |
|---|---|
| **General** | **Rango de exportación** (**Documento actual**, **Selección**, **Página actual**, **Páginas:** p. ej. `1-3, 5`), **Tamaño de página** (**Como se define en TANGENTA** o **Determinado por los objetos seleccionados**), **Valor preest. de PDF:**, **Compatibilidad:** (Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Color** | **Generar colores como:** **Nativo** (como en el documento, RGB), **RGB**, **CMYK** o **Escala de grises**; **Incrustar perfil de color: sRGB IEC61966-2.1**; **Conservar sobreimpresiones del documento** |
| **Documento** | **Autor:**, **Palabras clave:**, **Asunto:**, **Optimizar para visualización rápida en la web**, **Generar marcadores** (uno por página con su nombre), **Generar miniaturas**, **Al iniciar, mostrar:**, **Codificación** ASCII 85 o binaria |
| **Objetos** | **Compresión de mapas de bits** (ninguna, ZIP, JPEG con calidad JPEG), **Submuestreo de mapas de bits** para color, escala de grises y monocromo, **Comprimir texto y dibujos lineales**, **Exportar todo el texto como curvas**, **Incrustar fuentes en el documento**, **Incrustar fuentes Base 14**, **Subconjuntos de fuentes**, **Representar los rellenos complejos como mapas de bits** (para filmadoras antiguas) |
| **Preimpresión** | **Límite de sangrado:** en mm, **Marcas de impresora**: **Marcas de corte**, **Marcas de registro**, **Información del archivo**, **Escalas densitométricas**. Con sangrado o marcas, la página del PDF se hace más grande; el formato final (TrimBox) y el sangrado (BleedBox) se guardan en el PDF. |
| **Seguridad** | **Contraseña para abrir el documento**, **Contraseña de permisos**, **Impresión permitida:**, **Cambios permitidos:**, **Permitir copiar texto, imágenes y otro contenido** |
| **Sin problemas** / **Problemas** | Comprobación previa: enumera los posibles problemas con una explicación. **No volver a comprobar** la desactiva. Si informa de errores, TANGENTA pregunta antes de escribir el archivo. |

Algunos ajustes requieren Ghostscript: la salida en CMYK y en escala de grises, PDF/X, PDF/A-2b, la protección con contraseña, el autor y las palabras clave, los marcadores, las miniaturas y la visualización rápida en la web. Si falta Ghostscript, TANGENTA escribe igualmente el PDF e indica lo que falta. La comprobación previa le avisa de antemano.

## Imprimir {#dlg-print}

- **Archivo > Imprimir …** (`Ctrl+P`) abre el cuadro de diálogo de impresión del sistema. Puede imprimir todas las páginas, la página actual o un rango de páginas.
- **Archivo > Vista previa de impresión …** muestra las páginas antes de imprimir.

En **Herramientas > Opciones > Global > Imprimir** se especifica si de forma predeterminada solo se imprime la página actual. En **Compatibilidad del controlador**, **La impresora puede ajustar los tamaños de página del documento** determina cómo se coloca la página en el papel: sin esta opción, la hoja se centra en el papel y se reduce si es necesario. El texto siempre se imprime como curvas.

Las etiquetas y las disposiciones como «Libro» de las opciones del documento se distribuyen entre las hojas al imprimir.

## Combinar correspondencia {#dlg-print-merge}

La combinación de correspondencia imprime un documento varias veces con datos variables, por ejemplo identificadores con nombre, invitaciones o vales.

1. Escriba marcadores de posición en sus textos, por ejemplo «Estimado {Nombre} {Apellido}». Los nombres de campo van entre llaves { }. Los marcadores entre las comillas « » de documentos más antiguos siguen funcionando.
2. Cree una tabla de datos como archivo CSV, por ejemplo en una hoja de cálculo. La primera fila contiene los nombres de campo (Nombre, Apellido …) y cada una de las filas siguientes, un registro. TANGENTA reconoce el separador (punto y coma, coma, tabulación) por sí mismo.
3. Elija **Archivo > Combinar correspondencia …** y **Abrir tabla de datos …**.
4. Con **Vista previa del registro:** o un clic en la tabla, el área de dibujo muestra el aspecto de un registro. **Mostrar marcadores** vuelve a mostrar los campos.
5. Si es necesario, limite la salida en **Registros:**, por ejemplo «1-3, 7». Vacío significa todos.
6. **Guardar como PDF …** escribe todos los registros en un PDF (cada registro con todas las páginas); **Imprimir …** los envía a la impresora.

El cuadro de diálogo muestra qué marcadores contiene el documento y cuáles de ellos no tienen columna en la tabla. Los marcadores sin columna se quedan sin cambios.

## Recopilar para salida {#collect-output}

**Archivo > Recopilar para salida …** reúne todo lo que necesita una imprenta u otro equipo en una carpeta nueva «‹Nombre› – Salida» dentro de la carpeta de destino elegida:

- una copia del documento (.tng) y un PDF de todas las páginas,
- en la carpeta «Fuentes», los archivos de todas las fuentes utilizadas en el documento,
- en la carpeta «Imágenes», las imágenes en su forma original,
- el informe «Info-salida.txt» con los tamaños de página, las fuentes, las imágenes y su resolución efectiva.

Las fuentes sin archivo de fuente y las imágenes por debajo de 200 ppp se indican al final y en el informe.

> **Atención:** Compruebe la licencia de una fuente antes de pasar a otros sus archivos de fuente.

## Imposición {#dlg-imposition}

**Archivo > Imposición …** distribuye las páginas en hojas más grandes para la impresión, por ejemplo para un cuadernillo o para varias tarjetas de visita en una hoja. A la derecha verá una vista previa de cada hoja con el anverso y el reverso.

<!-- Imagen: imposición con un cuadernillo en A4 horizontal y marcas de corte -->

| Ajuste | Significado |
|---|---|
| **Disposición:** | **Preparar para imprenta (formato final + sangrado)**, **Cuadernillo – encuadernación a caballete (2 páginas por cara del pliego)**, **Pliego de 8 páginas – plegado en cruz (4 páginas por cara del pliego)**, **Varias por pliego (páginas en orden)**, **Repetir el diseño (p. ej., tarjetas de visita)**, **Páginas individuales (con sangrado y marcas)** |
| **Papel:** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid o **Personalizado** con anchura y altura propias |
| **Páginas:** | qué páginas del documento (de … **a** …) |
| **Volteo dúplex:** | **por el borde corto** o **por el borde largo**, según cómo voltee la impresora la hoja en la impresión a doble cara (solo cuadernillo y pliego). Para un cuadernillo en A4 horizontal: borde corto. |
| **Pliegos:** | **intercalados (grapado a caballete)** o **apilados (encuadernación en rústica)** (solo pliego de 8 páginas) |
| **Columnas / filas:** | número de copias por hoja; **auto** coloca tantas como sea posible (varias por pliego, repetir el diseño) |
| **Espaciado:** | entre las copias; en los pliegos, el corte de cabeza |
| **Sangrado:** | margen impreso más allá del formato final |
| **Completar el sangrado que falta (reflejar el borde de la página)** | Donde nada sobrepasa el borde de la página, el borde más externo de la página se refleja en el sangrado. Así no queda ningún borde blanco después del corte, aunque las imágenes y las superficies terminen exactamente en el borde de la página. Lo que realmente sobrepasa el borde tiene preferencia. |
| **Compensación de lomo:** | Las páginas de los pliegos interiores se desplazan hacia el lomo para que no sobresalgan hacia fuera después del plegado (solo cuadernillo y pliego). |
| **Marcas:** | **Marcas de corte**, **Marcas de plegado**, **Información del archivo** |

Debajo de la vista previa, TANGENTA describe el resultado y, para cuadernillos y pliegos, cómo juntar, plegar y grapar las hojas después de imprimir.

**Imprimir …** imprime las hojas impuestas; **Guardar como PDF …** las escribe en un archivo PDF.

### Preparar para la impresión {#print-ready}

Las imprentas suelen pedir los datos como PDF en el **formato final más sangrado**: para un calendario A3 con 2 mm de sangrado, cada página del PDF mide 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Después de imprimir, se corta al formato final.

1. Abra **Archivo > Imposición …** y elija **Preparar para imprenta (formato final + sangrado)** en **Disposición**.
2. Establezca el **Sangrado**, por ejemplo **2 mm** (TANGENTA propone 2 mm). TANGENTA desactiva las marcas de corte y la información del archivo, porque las imprentas no suelen quererlas.
3. **Tamaño:** **Tamaño original** si el documento ya tiene el formato final; si no, por ejemplo, **A A3** para ampliar páginas A4 a A3.
4. Deje activada **Completar el sangrado que falta (reflejar el borde de la página)** si hay fotos o superficies que terminan exactamente en el borde de la página.
5. **Guardar como PDF …**: el nombre propuesto es «… – listo-para-imprimir.pdf».

El PDF contiene el formato final (TrimBox) y el sangrado (BleedBox) de cada página para que la imprenta corte correctamente. El formato del papel no importa aquí: cada página se convierte en una hoja de PDF propia.
