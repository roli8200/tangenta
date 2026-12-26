# Primeros pasos

Este capítulo le lleva desde la instalación hasta su primer dibujo guardado: configurar TANGENTA, crear un documento, dibujar una forma, guardarla, volver a abrirla y deshacer pasos.

## Instalación

Encontrará los paquetes de instalación en la página de descarga (https://tangenta.ch/download.html) y en GitHub (https://github.com/roli8200/tangenta/releases/latest). En los ejemplos siguientes, `0.95` representa el número de versión; utilice el número de su archivo.

En todos los sistemas, TANGENTA incluye tres complementos que puede instalar u omitir:

| Complemento | Contenido |
|---|---|
| Plantillas | 306 plantillas para folletos, tarjetas, calendarios, cartas y más, cada una en alemán, inglés, francés e italiano; usted instala uno o varios idiomas (véase [Plantillas](12-dateien.md#templates)) |
| Fuentes | 226 familias de fuentes libres que usan las plantillas; en Windows se eligen ya en el instalador, que las instala directamente en Windows |
| Modelos de IA | modelos para «Quitar fondo», los estilos de dibujo y «Aumentar resolución con IA»; sin ellos, TANGENTA los descarga de Internet la primera vez que se usan |

La transferencia de estilo siempre forma parte del programa.

### Windows 10 y 11 {#setup-windows}

| Archivo | Para qué |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Instalador con asistente; descarga los modelos de IA durante la instalación |
| `TANGENTA-0.95-x64-setup-offline.exe` | lo mismo con los modelos de IA integrados, sin necesidad de Internet |
| `TANGENTA-0.95-x64.msi` | Distribución en red, por ejemplo mediante GPO, Intune o un script; contiene los modelos de IA |

1. Descargue `TANGENTA-0.95-x64-setup.exe` y haga doble clic en el archivo.
2. Siga las páginas del instalador (véase más abajo). Windows solicita una vez derechos de administrador cuando empieza la instalación.
3. Al final, deje activada la opción **Iniciar TANGENTA** o inicie TANGENTA más tarde desde el menú Inicio.

Los paquetes todavía no están firmados. Si Windows muestra el mensaje «Windows protegió su PC», haga clic en **Más información** y luego en **Ejecutar de todas formas**.

El instalador asocia los dibujos `.vek` y las plantillas `.vte` con TANGENTA. El Explorador muestra ambos como **miniaturas** y en el **panel de vista previa** (en el Explorador, `Alt+P`); así reconoce un dibujo sin abrirlo.

#### Las páginas del instalador

1. **Licencia:** TANGENTA es software libre bajo la GNU General Public License, versión 3. Puede usar el programa para cualquier fin, distribuirlo y modificarlo. Marque la casilla **He leído las condiciones de la licencia** y haga clic en **Siguiente**. No tiene que aceptar nada: la GPL solo regula en qué condiciones puede distribuir y modificar TANGENTA.
2. **¿Cómo desea instalar TANGENTA?** Elija **Instalación típica** (recomendada) o **Instalación personalizada …**. Debajo se indica cuánto espacio necesitan el programa, los modelos de IA, las fuentes y las plantillas, y cuánto queda libre en la unidad.
3. **Instalación personalizada** (solo si la ha elegido): las pestañas **Modelos IA**, **Fuentes** y **Idiomas y plantillas**; véase más abajo.
4. **Carpeta de destino y opciones:** **Instalar en:** (predeterminado `C:\Program Files\TANGENTA`; **Examinar …** elige otra carpeta), **Acceso directo en el escritorio**, **Abrir dibujos (.vek) y plantillas (.vte) con TANGENTA**, **Conservar los archivos de instalación para cambios posteriores** (con el tamaño en MB; véase más abajo) y **Buscar nuevas versiones automáticamente** (activado de forma predeterminada; véase [Nuevas versiones](#setup-updatecheck)).
5. **Instalación:** una serie de imágenes muestra lo que puede hacer TANGENTA; con los puntos de debajo puede pasarlas usted mismo. Debajo aparecen el archivo que se está instalando («Instalando: …», «Instalando fuente: …», «Descargando: …») y una barra con el porcentaje. **Cancelar** deshace todos los cambios.
6. **Fin:** **Iniciar TANGENTA** inicia el programa con sus derechos normales y **Ver los vídeos tutoriales** abre los tutoriales.

**Instalación típica** significa:

| Parte | Qué se instala |
|---|---|
| Programa | en `C:\Program Files\TANGENTA` |
| Modelos de IA | todos; el instalador los descarga durante la instalación (el instalador «offline» ya los incluye) y comprueba cada archivo mediante su suma de verificación |
| Fuentes | las 226 familias, en Windows (`C:\Windows\Fonts`) para todos los programas, por ejemplo también para Word |
| Plantillas | en el idioma de visualización de Windows: alemán, francés o italiano; con cualquier otro idioma, inglés; para todos los usuarios en `C:\ProgramData\Tangenta\Vorlagen` |
| DirectML para la tarjeta gráfica | solo con tarjeta gráfica: el instalador descarga `DirectML.dll` de Microsoft (unos 9 MB) desde nuget.org; véase [DirectML](#setup-directml) |

#### Instalación personalizada: modelos, fuentes, plantillas {#setup-custom}

Cada pestaña tiene abajo los botones **Todos**, **Ninguno** y **Recomendados**. Abajo a la derecha se indica cuánto espacio necesita la selección en la unidad de destino y cuánto queda libre. **Restablecer** (abajo a la izquierda) vuelve a la selección de la instalación típica; en **Cambiar**, a la selección instalada en ese momento.

| Pestaña | Contenido | Recomendados |
|---|---|---|
| **Modelos IA** | cada modelo de IA con **Modelo**, **Uso**, **Licencia** y **Tamaño**. Los modelos se ejecutan en su equipo sin enviar datos. La transferencia de estilo aparece como «siempre incluido». Con tarjeta gráfica, debajo aparece **Usar la tarjeta gráfica: descargar DirectML de Microsoft** (véase [DirectML](#setup-directml)). | todos los modelos |
| **Fuentes** | las familias de fuentes por grupos (Sin serifa, Con serifa, Títulos y carteles, Manuscritas y pincel, Técnicas y máquina de escribir, Decorativas, Históricas). Cada nombre aparece en su propia fuente; la información sobre herramientas indica la licencia y los estilos. **Buscar …** encuentra una familia. | unas 30 familias populares de todos los grupos |
| **Idiomas y plantillas** | arriba, los **Idiomas del programa** (Deutsch siempre está incluido, además de English, Français, Italiano, Español, Português, 简体中文; unos 6 MB en total); debajo, separados de ellos, los **Idiomas de las plantillas** (Deutsch, English, Français, Italiano) y las **Categorías** con número y tamaño. Ambas elecciones de idioma son independientes, por ejemplo el programa en francés con plantillas en alemán y francés. | todos los idiomas del programa; plantillas en el idioma de Windows, todas las categorías |

El instalador instala en Windows las fuentes elegidas; quedan disponibles para todos los programas. Las fuentes no elegidas no se instalan, tampoco en la carpeta del programa. Si abre una plantilla que usa una de esas fuentes, TANGENTA muestra en su lugar una fuente parecida. El instalador no toca las fuentes que ya estaban en el equipo por otra vía. Al desinstalar TANGENTA, se quitan exactamente las fuentes que instaló el instalador.

#### Cambiar, reparar o quitar más adelante {#setup-maintenance}

Vuelva a iniciar el instalador o elija en Windows **Configuración > Aplicaciones > TANGENTA > Modificar**. El instalador reconoce la instalación y pregunta «¿Qué desea hacer?»:

| Opción | Efecto |
|---|---|
| **Actualizar a la versión …** | solo con el instalador de una versión más reciente: la instala con su selección actual |
| **Cambiar** | añadir o quitar modelos de IA, fuentes y plantillas, con las mismas pestañas que en la instalación personalizada; aquí también se puede cambiar la opción «Conservar los archivos de instalación» |
| **Reparar** | restaura los archivos que faltan o están dañados, también las fuentes. Si Windows tiene abierta una fuente en ese momento, el instalador pide al final: «Reinicie el equipo antes de usar TANGENTA.» |
| **Quitar** | quita TANGENTA del equipo. Sus dibujos y ajustes se conservan. |

Si ya está instalada una versión más reciente, el instalador lo indica y no cambia nada.

**Conservar los archivos de instalación para cambios posteriores:** si está activada (predeterminado), el instalador guarda una copia de sí mismo en `C:\ProgramData\TANGENTA-Setup`. Si está desactivada, ahorra ese espacio. En ese caso:

- **Quitar** funciona siempre, también desde **Configuración > Aplicaciones**; Windows no necesita el instalador para ello.
- **Cambiar** y **Reparar** necesitan el instalador de la versión instalada. TANGENTA lo pide: elija **Seleccionar el archivo de instalación …** (por ejemplo, de la carpeta «Descargas») o deje que lo descargue. El archivo se comprueba mediante su suma de verificación (SHA-256); TANGENTA rechaza cualquier otro archivo.

> **Consejo:** Qué fuentes pone Windows a disposición también se cambia más adelante con **Cambiar**, pestaña **Fuentes**. **Herramientas > Instalar fuentes …**, dentro del programa, lleva directamente allí con **Abrir el programa de instalación**.

#### Nuevas versiones {#setup-updatecheck}

TANGENTA solo busca nuevas versiones por sí mismo si usted lo desea. El instalador lo pregunta en la página **Carpeta de destino y opciones**: **Buscar nuevas versiones automáticamente** (activado de forma predeterminada). Si está activado, TANGENTA consulta a GitHub (`api.github.com`) tras cada inicio si hay una versión más reciente; solo se envía la versión del programa. Puede cambiarlo más adelante en **Herramientas > Opciones > Espacio de trabajo > General** («Buscar nuevas versiones al iniciar»). Con el MSI se elige con `UPDATECHECK=0` o `1`.

Sin esta elección (versión portátil, macOS, Linux o una instalación anterior a la 0.95), TANGENTA pregunta una vez tras el primer inicio: «¿Buscar nuevas versiones automáticamente?» con **Sí** y **No**. Hasta que usted responda, TANGENTA no busca. **Ayuda > Buscar nueva versión …** funciona siempre.

#### DirectML para la tarjeta gráfica {#setup-directml}

En Windows, los modelos de IA calculan más rápido con **DirectML** de Microsoft. `DirectML.dll` está sujeto a una licencia de Microsoft y no es de código abierto; por eso no se incluye en el paquete. Con tarjeta gráfica, el instalador lo descarga durante la instalación desde nuget.org, del paquete «Microsoft.AI.DirectML» 1.15.4: solo el archivo en sí (unos 9 MB), comprobado mediante su suma de verificación (SHA-256), y lo coloca junto al programa con el texto de licencia de Microsoft (`DirectML-LICENSE.txt`). Si esto falla, la instalación continúa igualmente.

Sin DirectML, los modelos calculan con **WebGPU** en la tarjeta gráfica o en el procesador. Si falta DirectML (instalador «offline», MSI sin Internet), TANGENTA ofrece una vez descargarlo la primera vez que calcula en la tarjeta gráfica e indica antes qué descarga y de dónde. El MSI descarga DirectML por sí mismo con `DIRECTML=1` (predeterminado); `DIRECTML=0` lo omite. Al desinstalar TANGENTA, el archivo descargado también se elimina.

#### Instalación silenciosa para administradores {#setup-silent}

| Tarea | Comando |
|---|---|
| Instalador, sin preguntas | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Instalador solo con indicador de progreso | `TANGENTA-0.95-x64-setup.exe /passive` |
| Carpeta de destino y acceso directo en el escritorio | `TANGENTA-0.95-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| sin modelos de dibujo ni de eliminación de fondo | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| solo las fuentes recomendadas | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Recommended` |
| plantillas en todos los idiomas | `TANGENTA-0.95-x64-setup.exe /quiet TEMPLATELANG=All` |
| programa solo en alemán y francés, plantillas en alemán y francés | `TANGENTA-0.95-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| para una escuela: «Sencillo», sin pregunta | `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| Desinstalar con el instalador | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI, sin preguntas | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI con carpeta de destino | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI sin modelos de IA | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI sin búsqueda de nuevas versiones y sin DirectML | `msiexec /i TANGENTA-0.95-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI con plantillas en francés e italiano | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI con el programa solo en alemán e inglés | `msiexec /i TANGENTA-0.95-x64.msi /qn UILANG=en` |
| MSI con archivo de registro | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Desinstalar el MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Otros modificadores del instalador: `/lang 1033` elige el idioma del instalador (1031 alemán, 1033 inglés, 1036 francés, 1040 italiano, 3082 español, 2070 portugués, 2052 chino); `--modify`, `--repair` y `--uninstall` empiezan directamente con esa opción. El instalador acepta todas las propiedades de la tabla siguiente y pasa sin cambios al MSI cualquier otra `PROPIEDAD=valor`. El instalador también entiende las propiedades de la tabla escritas en minúsculas (`InstallFolder` = `INSTALLFOLDER`); las propiedades que solo conoce el MSI se escriben en mayúsculas.

| Propiedad | Valores | Predeterminado |
|---|---|---|
| `INSTALLFOLDER` | carpeta de destino | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` crea un acceso directo en el escritorio | `0` |
| `ASSOCIATE` | `0`: no asociar `.vek` y `.vte` con TANGENTA | `1` |
| `FONTS` | `All`, `None`, `Recommended` (unas 30 familias populares), los grupos `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`, nombres de familias (`Open Sans,Lora`, también mezclados con grupos, separados por `,` o `;`) o `@C:\ruta\fuentes.txt` (una entrada por línea) | vacío o `Default`: en una actualización, la selección anterior; si no, todas |
| `MODELS` | `All`, `None` o grupos: `Drawing` (dibujo, boceto y profundidad), `Matting` (quitar el fondo de una imagen), `Upscale` (aumentar la resolución con IA), también combinados, como `Drawing,Matting`. La transferencia de estilo se incluye siempre. Con el instalador también funcionan `InstallDrawingModels=0`, `InstallMattingModel=0` e `InstallUpscaleModels=0`. | `All` |
| `TEMPLATELANG` | `de`, `en`, `fr`, `it`, una lista como `de,fr`, `All` o `None` | vacío: en una actualización, los idiomas de la versión instalada; si no, el idioma de visualización de Windows (`de`, `fr`, `it`; cualquier otro idioma, `en`) |
| `UILANG` | idiomas del programa: `en`, `fr`, `it`, `es`, `pt`, `zh`, una lista como `fr,it`, `All` o `None` (solo alemán). El alemán siempre está incluido: idioma de origen y respaldo de la ayuda. Independiente de `TEMPLATELANG`. Si falta el idioma elegido por un usuario, TANGENTA se inicia en el idioma de Windows, si no en inglés, si no en alemán; el menú **Idioma** muestra solo los idiomas instalados. | vacío: en una actualización y con **Modificar** la selección anterior, si no `All` |
| `TEMPLATECATS` | categorías con sus nombres de carpeta en inglés, por ejemplo `Flyers,Business-Cards,Calendars`; además existen Brochures, Cards, Clubs, Household, Invitations, Labels, Menus, Office, Posters, School, Social-Media y Vouchers-and-Certificates | vacío o `All`: todas (en una actualización, las anteriores) |
| `PERSPECTIVE` | `Simple`, `Advanced`, `Illustrator` o `InDesign`: perspectiva con la que se inicia TANGENTA para cada usuario que todavía no haya usado ninguna (véase [Dos formas de trabajar](21-einfach.md#simple-perspectives) y [Para quienes cambian](21-einfach.md#perspective-adobe)) | vacío: sin valor predeterminado |
| `ASKPERSPECTIVE` | `0` o `1`: valor predeterminado de «Preguntar por la perspectiva al crear y abrir» | vacío: preguntar |
| `UPDATECHECK` | `1` o `0`: TANGENTA busca o no automáticamente nuevas versiones tras el inicio (solo la versión del programa va a `api.github.com`); TANGENTA ya no pregunta (véase [Nuevas versiones](#setup-updatecheck)) | `1`; en una actualización, la elección anterior |
| `DIRECTML` | `1` o `0`: descargar o no `DirectML.dll` para la tarjeta gráfica desde nuget.org (véase [DirectML](#setup-directml)); solo con tarjeta gráfica, un error no interrumpe la instalación | `1` |
| `KEEPSETUP` | solo el instalador: `0` no guarda ninguna copia del instalador; **Cambiar** pide entonces el instalador o lo descarga | `1` |
| `SETUPURL` | solo el instalador: dirección web (`https://…`) desde la que **Cambiar** descarga el instalador si no hay ninguna copia guardada, por ejemplo un servidor propio de la red de la empresa | la publicación de esta versión en GitHub |

Los valores elegidos se guardan en `HKLM\Software\TANGENTA` (por ejemplo, `TemplateLanguages`, `UiLanguages`, `TemplateCategories`, `DefaultPerspective`, `AskPerspective`, `UpdateCheck`). El registro del instalador está en `C:\Windows\Logs\TANGENTA`.

> **Atención:** Si la instalación se ejecuta con la cuenta del sistema (Intune, directiva de grupo), se aplica el idioma de esa cuenta, normalmente el idioma con el que se instaló Windows. En ese caso, indique `TEMPLATELANG` de forma explícita. Una actualización desde la 0.94 (plantillas todavía sin carpetas de idioma) sustituye las plantillas incluidas antiguas; los archivos añadidos por el departamento de TI se conservan.

### macOS 13 o posterior

Ambos archivos funcionan en Mac con chip de Apple y con procesador Intel:

| Archivo | Para qué |
|---|---|
| `TANGENTA-0.95-macos.pkg` | Instalador; en **Personalizar** elige plantillas, fuentes y modelos de IA |
| `TANGENTA-0.95-macos.dmg` | solo el programa, para arrastrarlo a la carpeta **Aplicaciones** |

Con el `.pkg`, haga doble clic en el archivo y siga el instalador. Con el `.dmg`, abra la imagen de disco, arrastre TANGENTA a la carpeta **Aplicaciones** e inícielo desde allí.

La versión para Mac todavía no está notarizada por Apple. Por eso, la primera vez macOS se niega a abrirla:

1. Abra **Ajustes del Sistema > Privacidad y seguridad**.
2. Desplácese hacia abajo y haga clic en **Abrir igualmente** junto al aviso sobre TANGENTA.

Como alternativa, elimine la marca de cuarentena en el Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Instalación silenciosa para el departamento de TI, con todas las partes:

```sh
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

La parte de las plantillas (**Vorlagen**) contiene los cuatro idiomas; TANGENTA muestra las plantillas en el idioma de la interfaz. Para una selección, escriba las partes en un archivo con `installer -showChoiceChangesXML -pkg TANGENTA-0.95-macos.pkg > choices.xml`, ajústelo e instale con `-applyChoiceChangesXML choices.xml`. Las fuentes se instalan en `/Library/Fonts/TANGENTA`, las plantillas y los modelos en `/Library/Application Support/Tangenta`.

### Debian y Ubuntu

Hay un paquete del programa para cada una de las versiones Debian 12, Debian 13, Ubuntu 24.04 y Ubuntu 26.04, además de paquetes complementarios comunes: las plantillas por idioma (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` y `tangenta-models`. Qt 6.10 está incluido en el paquete del programa. Coloque los paquetes en una carpeta e instálelos en un terminal, por ejemplo con las plantillas en alemán:

```sh
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
```

Omita en el comando cualquier complemento que no desee. Se pueden instalar varios idiomas de plantillas a la vez; TANGENTA muestra las plantillas en el idioma de la interfaz (si no, en inglés). Desinstalar: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Hasta la 0.94 había un único paquete `tangenta-templates` con las plantillas en alemán. En una actualización (`apt upgrade`), el paquete de transición vacío del mismo nombre instala las plantillas en alemán como hasta ahora; después puede quitarlo.

### Fedora, AlmaLinux, Rocky Linux, RHEL y openSUSE

Hay un paquete del programa para cada uno de estos sistemas: Fedora 43 (`fc43`), AlmaLinux, Rocky Linux y RHEL 9 y 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) y openSUSE Leap 16 (`suse.lp160`), además de los mismos paquetes complementarios que para Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
```

En openSUSE, use `sudo zypper install` con los mismos archivos. Desinstalar: `sudo dnf remove tangenta` o `sudo zypper remove tangenta` (y del mismo modo los paquetes complementarios).

Desde un repositorio de paquetes, dnf y zypper eligen por sí mismos el idioma de las plantillas: dnf instala las plantillas de cada idioma cuyo paquete de idioma (`langpacks-de`, etc.) esté en el sistema; zypper, las de los idiomas del sistema y además las de inglés. Una actualización desde la 0.94 conserva las plantillas en alemán en su nueva ubicación.

### Otros sistemas Linux (Flatpak)

Para Arch, Mint y todos los demás sistemas con Flatpak. Las plantillas (en los cuatro idiomas), las fuentes y la transferencia de estilo están incluidas en el paquete; las fuentes solo son visibles para TANGENTA. Hay dos paquetes; instale uno u otro:

| Archivo | Contenido |
|---|---|
| `TANGENTA-0.95-x86_64.flatpak` | descarga de Internet los demás modelos de IA cuando hacen falta |
| `TANGENTA-0.95-x86_64-models.flatpak` | con todos los modelos de IA, sin necesidad de Internet |

Durante la instalación, Flatpak obtiene el entorno de ejecución de KDE (Qt 6.10) desde Flathub.

```sh
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Cómo el departamento de TI define una carpeta de plantillas compartida en Linux y macOS se describe en [Carpetas de plantillas](12-dateien.md#template-folders-linux-mac).

> **Consejo:** Para comprobar que los archivos descargados no se han modificado, use el archivo de sumas de verificación `SHA256SUMS-0.95.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.95.txt`

## El primer inicio {#first-start}

Al iniciarse, TANGENTA muestra brevemente una pantalla de presentación con el número de versión. Después se abre la ventana principal con un documento vacío en formato A4 vertical.

La interfaz sigue el idioma de su sistema. Para elegir otro idioma, use **Ver > Idioma**; el cambio se aplica a partir del siguiente inicio (véase [Personalización](13-anpassen.md)).

Lo que ocurre al iniciar se ajusta en **Herramientas > Opciones > Espacio de trabajo > General**, en el campo «Al iniciar TANGENTA:»:

| Ajuste | Efecto |
|---|---|
| Nuevo documento | documento vacío (predeterminado) |
| Nuevo documento desde plantilla | muestra el diálogo de plantillas y abre la plantilla elegida como documento nuevo sin título |
| Abrir documento | muestra el diálogo Abrir |
| Abrir el último documento editado | abre el último archivo guardado o abierto |
| Nada / Pantalla de bienvenida | página de inicio sin documento: **Nuevo documento**, **Abrir** y los archivos abiertos recientemente |

Si abre un archivo con doble clic en el Explorador, TANGENTA muestra el nombre del archivo y el progreso hasta que termina de cargarse, nunca una página vacía.

**Sencillo o Avanzado:** TANGENTA tiene dos formas de trabajar. «Sencillo» muestra a la izquierda una barra con plantillas, formas, texto y fotos y, arriba, solo lo imprescindible; «Avanzado» muestra todas las herramientas, menús y ventanas acoplables. Puede cambiar en cualquier momento arriba a la derecha, junto a los menús. Cuando crea o abre un documento, TANGENTA pregunta cómo desea trabajar en él. ¿Es nuevo en TANGENTA? Empiece con «Sencillo» y lea el capítulo [Trabajar de forma sencilla](21-einfach.md).

<!-- Imagen: ventana principal justo después del primer inicio -->

Encontrará una visión general de los menús, las barras y las ventanas acoplables en el capítulo [La interfaz](02-oberflaeche.md).

## Crear un documento nuevo {#dlg-new-document}

Elija **Archivo > Nuevo** (`Ctrl+N`). TANGENTA crea un documento nuevo con una página A4 en su propia ventana de documento. Al hacerlo, TANGENTA pregunta si desea trabajar en «Sencillo» o en «Avanzado» (véase [La pregunta al crear y abrir](21-einfach.md#simple-perspectives)).

Para un cartel, un folleto, una tarjeta de visita o una publicación para redes sociales también puede usar la [página de inicio](21-einfach.md#simple-start): un clic en un formato o en una plantilla crea el documento directamente con el tamaño adecuado.

Si desea elegir el tamaño y el número de páginas al crear el documento, active la opción «Mostrar el cuadro de diálogo 'Nuevo documento'» en **Herramientas > Opciones > Espacio de trabajo > General**. **Archivo > Nuevo** abre entonces el diálogo «Crear un documento nuevo»:

| Campo | Significado |
|---|---|
| Tamaño de página | A3, A4, A5, A6, Letter, Legal o Personalizado |
| Anchura, Altura | tamaño de página en mm; los campos calculan (`297/2`) |
| Horizontal | intercambia anchura y altura |
| Número de páginas | número de páginas del documento nuevo |
| Vista de páginas | **Vista de una página**, **Vista de varias páginas** (todas las páginas una junto a otra) o **Vista de libro (libro, folleto)** (dobles páginas como un cuadernillo abierto, véase [Vista de libro](11-seiten-ebenen.md#book-view)) |
| Mostrar siempre este cuadro de diálogo | si se desactiva, el diálogo ya no aparece la próxima vez |

## Cambiar el tamaño de página

Puede cambiar el tamaño de página en cualquier momento en la barra de propiedades:

1. Elija la herramienta Selección y haga clic en una zona vacía para que no haya nada seleccionado.
2. La barra de propiedades muestra ahora los campos de página: «Tamaño de papel», «Anchura de página», «Altura de página», los botones «Vertical» y «Horizontal», y «Todas las páginas» o «Página actual».
3. Elija un tamaño o escriba la anchura y la altura y confirme con `Enter`. La página crece o se reduce por igual en todos los lados; el contenido queda en el centro.

En ese mismo estado, ajuste en «Unidades:» la unidad de medida de las reglas y de todos los campos de longitud. Si escribe una unidad en un campo de longitud (`10 pt`, `2 in`, `3 cm`), TANGENTA convierte el valor.

Otras formas:

- **Diseño > Cambiar orientación de página** cambia la página actual entre vertical y horizontal.
- **Herramientas > Opciones > Documento > Tamaño de página** contiene tamaño, orientación, sangrado y resolución.

Encontrará más información sobre las páginas en el capítulo [Páginas y capas](11-seiten-ebenen.md#pages).

## Dibujar la primera forma

1. Pulse `F6` o haga clic en el rectángulo de la caja de herramientas a la izquierda.
2. Mantenga pulsado el botón del ratón y arrastre un rectángulo sobre la página.
    - Con `Ctrl`, se convierte en un cuadrado.
    - Con `Shift`, crece desde el centro.
3. Suelte el botón del ratón. El rectángulo queda seleccionado.
4. Haga clic con el botón izquierdo en una muestra de color de la paleta de colores del borde derecho: el rectángulo recibe ese relleno.
5. Haga clic con el botón derecho en una muestra de color: así cambia el color del contorno.
6. Pulse `Space` para cambiar a la herramienta Selección. Ahora puede mover el rectángulo o escalarlo con los tiradores. Si vuelve a pulsar `Space`, regresa a la herramienta Rectángulo.

Con `F7` dibuja elipses, con `Y` polígonos y con `F5` a mano alzada. El capítulo [Herramientas](03-werkzeuge.md) explica todas las herramientas.

<!-- Imagen: rectángulo con tiradores de selección y, al lado, la paleta de colores -->

[Vídeo: Fundamentos de TANGENTA para principiantes – todas las herramientas importantes en un curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Guardar

TANGENTA guarda los dibujos en su propio formato «Documento TANGENTA» con la extensión `.vek`.

1. Elija **Archivo > Guardar** (`Ctrl+S`).
2. La primera vez que guarda, TANGENTA le pide una carpeta y un nombre de archivo. Si no indica ninguna extensión, se añade `.vek`.
3. A partir de entonces, `Ctrl+S` guarda en el mismo archivo sin preguntar. La barra de estado indica «Guardado: …».

Con **Archivo > Guardar como …** (en Linux y macOS `Ctrl+Shift+S`) guarda con un nombre nuevo o en otra ubicación.

### Copias de seguridad

TANGENTA protege su trabajo de dos maneras. Ambas se ajustan en **Herramientas > Opciones > Espacio de trabajo > Guardar**.

- **Crear copia de seguridad al guardar** (activado): antes de sobrescribir, TANGENTA coloca la versión anterior como `Backup_of_<nombre de archivo>` en la misma carpeta.
- **Hacer copia de seguridad automáticamente** (activado, cada 20 minutos): los documentos modificados se guardan como `AutoBackup_of_<nombre>.vek`, de forma predeterminada en la carpeta temporal del usuario. En «Carpeta predeterminada:» puede elegir en su lugar una carpeta concreta.

> **Consejo:** Para crear otros formatos como PDF, SVG o PNG, use **Archivo > Exportar …** (`Ctrl+E`). Véase [Archivos](12-dateien.md).

## Abrir

1. Elija **Archivo > Abrir …** (`Ctrl+O`).
2. Elija el archivo. La lista «Todos los archivos compatibles» muestra documentos de TANGENTA, dibujos de otros programas (CDR, CMX), PDF e Illustrator, SVG, PostScript y DXF, así como imágenes.

Cada archivo abierto aparece en su propia ventana de documento. Si el documento actual sigue vacío y sin cambios, el archivo abierto lo sustituye. Para cambiar entre documentos abiertos, use `Ctrl+F6` o el menú **Ventana** (véase [Varios documentos](02-oberflaeche.md#windows)).

- Si abre un archivo de imagen, TANGENTA crea un documento nuevo y coloca la imagen en él.
- Los formatos ajenos como CDR, PDF o SVG se convierten en objetos editables. Cada página del archivo pasa a ser una página del documento. Si faltan fuentes, TANGENTA pregunta cómo sustituirlas.
- Con **Archivo > Importar …** (`Ctrl+I`) incorpora imágenes y gráficos vectoriales al documento actual en lugar de abrir uno nuevo.
- Puede arrastrar imágenes desde el administrador de archivos o el navegador directamente al área de dibujo.

En Windows puede asociar los archivos `.vek` con TANGENTA para que se abran con un doble clic: **Herramientas > Opciones > Global > Filtros > Asociar**.

Encontrará más información sobre formatos, importación y exportación en el capítulo [Archivos](12-dateien.md#formats).

## Editar en ThurWiki o en un servidor SharePoint {#remote}

TANGENTA puede editar un dibujo directamente desde **ThurWiki**, desde un **servidor SharePoint local** u otro almacenamiento WebDAV y guardarlo allí de nuevo, igual que Word y Excel.

- **Desde ThurWiki**: en la biblioteca, elija **Editar en TANGENTA** en el documento. La primera vez, el navegador pregunta si puede abrir TANGENTA.
- **Con la dirección**: **Archivo > Abrir desde dirección …** y pegue la dirección del documento (por ejemplo, copiada de SharePoint).

Mientras usted trabaja, el dibujo está **bloqueado** para los demás; la barra de título indica el servidor. **Guardar** (Ctrl+S) lo escribe de vuelta; en ThurWiki, cada vez que se guarda se crea una versión nueva («Guardado con TANGENTA»). Al cerrarlo, TANGENTA libera el bloqueo.

- **Inicio de sesión**: en la red de la empresa, TANGENTA suele iniciar sesión automáticamente en el servidor SharePoint con su cuenta de Windows. Si no, pide usuario y contraseña (véase más abajo).
- **Si otra persona está editando** el dibujo, TANGENTA ofrece abrirlo solo para lectura. Conserve entonces sus cambios con **Guardar como** en un archivo propio.
- **Guardar como** convierte el dibujo en un archivo propio en su equipo y libera el bloqueo en el servidor.
- En **Abiertos recientemente** figura la dirección; un clic vuelve a abrir el dibujo desde el servidor.

### Iniciar sesión {#dlg-remote-login}

Si el servidor exige un inicio de sesión, TANGENTA abre el cuadro de diálogo **Iniciar sesión**. Arriba se indica qué servidor lo pide y para qué dibujo.

| Campo | Efecto |
|---|---|
| **Usuario:** | su nombre de usuario en el servidor |
| **Contraseña:** | la contraseña. En ThurWiki: su nombre de usuario y una **contraseña de aplicación** de su perfil, no la contraseña de su cuenta |
| **Recordar el inicio de sesión en este equipo** | guarda el usuario y la contraseña en el Administrador de credenciales de Windows; la próxima vez TANGENTA ya no pregunta |

**Iniciar sesión** envía los datos. Si eran incorrectos, el cuadro de diálogo se abre de nuevo con el aviso «El usuario o la contraseña eran incorrectos.».

## Deshacer

- **Edición > Deshacer** (`Ctrl+Z`) anula el último paso. La entrada del menú nombra el paso, por ejemplo «Deshacer: Relleno».
- `Ctrl+Shift+Z` restablece el paso deshecho (segunda entrada del menú **Edición**).
- **Edición > Repetir** (`Ctrl+R`) vuelve a aplicar el último comando a la selección actual.

Los botones Deshacer y Rehacer también se encuentran en la barra estándar. Cuántos pasos conserva TANGENTA se ajusta en el campo «Normal:» de **Herramientas > Opciones > Espacio de trabajo > General** (predeterminado: 150).

> **Consejo:** Lo que el Asistente de IA cambia en una respuesta o lo que un script hace en una ejecución se deshace con un solo `Ctrl+Z`.

## Cerrar un documento y salir

- **Archivo > Cerrar** (`Ctrl+F4`) cierra el documento actual, **Archivo > Cerrar todo** cierra todos los documentos.
- Cuando se cierra el último documento, TANGENTA muestra la página de inicio: **Nuevo documento**, **Abrir**, **Primeros pasos**, **Vídeos tutoriales** y los archivos abiertos recientemente para hacer clic. También puede arrastrar archivos a esta área. Las herramientas, las barras y las ventanas acoplables vuelven a aparecer en cuanto hay un documento abierto.
- **Archivo > Salir** (`Alt+F4`) cierra TANGENTA.

Si un documento tiene cambios sin guardar, TANGENTA pregunta antes: «El documento se ha modificado. ¿Guardar los cambios?» Elija Guardar, Descartar o Cancelar.
