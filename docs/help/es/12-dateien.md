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

### Abrir e importar {#import}

- **Archivo > Abrir …** (`Ctrl+O`) abre un archivo como documento independiente. Los archivos vectoriales (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) reciben un documento nuevo con su tamaño de página; cada página del archivo se convierte en una página del documento. Las imágenes se abren en un documento A4 nuevo.
- Si TANGENTA ya está en marcha, un doble clic en un archivo del Explorador lo abre en el programa en ejecución y trae su ventana al frente; no se inicia un segundo programa. Si hay un cuadro de diálogo abierto, el archivo se abre en cuanto se cierre. Con `tangenta --new-instance` inicia a propósito un segundo programa.
- **Archivo > Importar …** (`Ctrl+I`) coloca uno o varios archivos en el documento actual. Un archivo vectorial llega como grupo a la página actual. Si tiene varias páginas (por ejemplo, un PDF), el cuadro de diálogo **Importar páginas** pregunta cuáles: **Todas las páginas**, **Solo la página:** o **Páginas de:** … **a** …. Una sola página llega a la página actual; varias, como páginas nuevas detrás de ella; lo existente no cambia (consulte [Importar páginas](#dlg-import-pages)).

Si un archivo de TANGENTA contiene el mismo número de objeto más de una vez (por ejemplo, procedente de un script que genera archivos), TANGENTA hace que los números sean únicos al abrirlo. Las referencias como el texto en trayecto, los clones y los conectores apuntan entonces al objeto de la misma página. Un mensaje indica cuántos números y referencias se han ajustado; revise el documento y guárdelo. El texto en trayecto solo sigue un trayecto situado en la misma página o en la página maestra.

Los archivos vectoriales se leen como curvas y texto editables. Si faltan fuentes utilizadas en el archivo, TANGENTA pregunta si debe sustituirlas o convertirlas en curvas (consulte [Sustitución de fuentes al abrir](06-text.md#dlg-font-match)).

| Formato | Notas |
|---|---|
| PDF, AI | TANGENTA lee directamente los archivos PDF y los archivos AI compatibles con PDF; los archivos AI más antiguos, mediante Ghostscript. |
| EPS, PS | se convierten a PDF mediante Ghostscript y después se leen |
| SVG | incluidos los archivos de Inkscape |
| DXF | dibujos de programas CAD |
| Imágenes | consulte [Mapas de bits](08-bitmaps.md) |

### Importar páginas {#dlg-import-pages}

Si importa con **Archivo > Importar …** un archivo con varias páginas (PDF, AI, CDR …), el cuadro de diálogo **Importar páginas** pregunta: «‹Archivo› tiene n páginas. ¿Cuáles desea importar?»

| Opción | Efecto |
|---|---|
| **Todas las páginas** | cada página del archivo se convierte en una página nueva detrás de la actual |
| **Solo la página:** | una página; llega como grupo a la página actual |
| **Páginas de:** … **a** … | un rango; varias páginas llegan como páginas nuevas detrás de la actual |

Si el archivo debe ser un documento propio, ábralo con **Archivo > Abrir …** en lugar de importarlo.

### Archivos CDR y CMX {#cdr}

TANGENTA abre directamente los archivos CDR y CMX, sin ningún programa adicional. Importa curvas, rellenos (incluidos los rellenos degradados y los rellenos de malla), contornos, transparencia, contenido de marcos (como SuperClip en TANGENTA), texto, capas y todas las páginas.

Al exportar, elija como tipo de archivo entre **CDR – dibujo vectorial (versión 16, X6)** y **CDR – dibujo vectorial (versión 13, X3)**. Se escriben las curvas, los rellenos, los contornos, las capas y las páginas.

## Colocar página {#dlg-place-page}

Con **Insertar > Colocar página …** (también en **Edición**) coloca una página de este u otro documento de TANGENTA como **objeto vinculado** en la página actual, de forma parecida a un archivo colocado en un programa de maquetación. El objeto muestra la página con todos sus objetos como vectores y la sigue por sí mismo: si cambia la página de origen, el objeto cambia con ella.

1. Elija **Este documento** u **Otro archivo:** y, con **Examinar …**, un documento (.vek).
2. Elija la página en la lista con las miniaturas. Las páginas que se mostrarían a sí mismas (por ejemplo, la página actual) están bloqueadas.
3. **Colocar** pone la página a tamaño original en el centro de la página actual.

El objeto se puede mover, escalar, girar e inclinar como cualquier otro; el contenido se deforma con él. En el [Administrador de objetos](11-seiten-ebenen.md#docker-objects) se llama, por ejemplo, «Página 3 de flyer.vek».

**Barra de propiedades** (objeto seleccionado):

| Elemento | Efecto |
|---|---|
| Origen | nombre del archivo o «Este documento»; en rojo si falta el origen (la información sobre herramientas indica la ruta completa) |
| Lista de páginas | muestra otra página del mismo origen (un paso de deshacer) |
| Recortar a la página | activado: el marco es la página de origen; desactivado: el marco es el rectángulo delimitador del contenido |
| Incluir los objetos de la página maestra | muestra también los objetos de la página maestra del origen (predeterminado: activado) |
| **Editar origen** | este documento: salta a la página de origen; otro archivo: lo abre en TANGENTA. Un doble clic en el objeto tiene el mismo efecto |
| **Actualizar** | vuelve a cargar el archivo de origen |
| **Desvincular** | sustituye el objeto por un grupo de copias editables de los objetos de origen, en la misma posición y con el mismo tamaño; si el contenido sobresale del marco, un SuperClip lo recorta como antes. Un paso de deshacer |

El relleno y el contorno del objeto actúan como fondo y línea de marco de la página colocada; un objeto nuevo no tiene ninguno de los dos.

**Otros archivos:** se guarda la ruta relativa al documento (y además la absoluta como respaldo); si mueve ambos archivos juntos, el vínculo se mantiene. TANGENTA vigila el archivo: si lo guarda (también desde TANGENTA), TANGENTA vuelve a cargar la página colocada; si el documento no está en primer plano, a más tardar cuando vuelva a él. El documento recuerda el último estado visto del origen. **Si falta el archivo**, el objeto muestra ese estado con un símbolo de aviso naranja «Falta el archivo»; la barra de estado lo indica al abrir, y la comprobación previa de **Compartir como PDF** también. Si la página falta en el origen, aparece una cruz roja.

**Autorreferencia:** una página no puede mostrarse a sí misma, ni directamente ni a través de otras páginas o archivos (A muestra B, B muestra A). TANGENTA lo rechaza al colocar; si ya existe un círculo así en un archivo, el objeto queda vacío y lleva el símbolo de aviso «La página se muestra a sí misma».

**Idiomas:** si la página de origen tiene versiones de idioma (consulte [Documentos multilingües](11-seiten-ebenen.md#languages)), el objeto muestra la versión en el idioma que el documento muestra o emite en ese momento; si falta, el original. Los números de página y las variables de texto de la página de origen muestran los valores de su propio documento.

**Salida:** PDF, SVG, la impresión y las demás exportaciones emiten la página colocada como vectores; el texto sigue siendo texto (como en el resto del documento). **Recopilar para salida** copia también los documentos vinculados.

## Guardar

- **Archivo > Guardar** (`Ctrl+S`) guarda en el formato de TANGENTA `.vek`.
- **Archivo > Guardar como …** (`Ctrl+Shift+S`) guarda con un nombre nuevo.

Los archivos de TANGENTA (`.vek`) son archivos ZIP; las imágenes insertadas se guardan en ellos sin cambios. En **Herramientas > Opciones > Espacio de trabajo > Guardar**, active **Crear copia de seguridad al guardar**.

En Windows, puede establecer en **Herramientas > Opciones > Global > Filtros > Asociar** que los archivos `.vek` se abran en TANGENTA al hacer doble clic en ellos.

## Plantillas {#templates}

> **Procedimiento:** paso a paso en [Crear y compartir una plantilla](18-ablaeufe.md#workflow-template).

Una plantilla (extensión **.vte**) es un documento a partir del cual se crean documentos nuevos una y otra vez: papel con membrete, un calendario, un folleto con una maquetación fija. Se comporta como una plantilla de Word:

- **Archivo > Guardar como plantilla …** guarda una copia del documento como plantilla en su **carpeta de plantillas propia** (de forma predeterminada «TANGENTA-Vorlagen» en Documentos), con una imagen de vista previa de la primera página. Una subcarpeta se convierte en una categoría del cuadro de diálogo de plantillas. El documento abierto conserva su nombre.
- **Archivo > Nuevo desde plantilla …** (también en la página de inicio) abre el [cuadro de diálogo de plantillas](#dlg-templates). Este crea a partir de la plantilla elegida un **documento nuevo sin título**; la plantilla en sí no cambia. Un doble clic en un archivo .vte en el Explorador también crea un documento nuevo.

### El cuadro de diálogo de plantillas {#dlg-templates}

El cuadro de diálogo **Nuevo desde plantilla** (título «Elegir una plantilla»):

| Parte | Efecto |
|---|---|
| Categorías a la izquierda | **Todas las plantillas**, las categorías (subcarpetas de las carpetas de plantillas, p. ej. folletos, invitaciones, tarjetas de visita) y **Mis plantillas** |
| **Buscar …** arriba a la derecha | filtra las plantillas por el texto buscado |
| Mosaicos | las plantillas con imagen de vista previa; las plantillas propias llevan la marca «plantilla propia». Un doble clic abre la plantilla como documento nuevo |
| Línea inferior | de qué carpetas proceden las plantillas (para todos los usuarios y propias, como enlaces) y dónde se configuran las carpetas (**Herramientas > Opciones … > Global > Plantillas**) |
| **Examinar …** | elige una plantilla (.vte) o un dibujo (.vek) de otra carpeta |
| **Nuevo documento** | abre la plantilla marcada como documento nuevo |

Si todavía no hay plantillas, aparece un aviso que explica cómo crear plantillas propias con **Archivo > Guardar como plantilla …**.

### Plantillas en varios idiomas

Las plantillas incluidas están disponibles en alemán, inglés, francés e italiano; los idiomas que se instalan se eligen durante la instalación (véase [Instalación](01-erste-schritte.md)). Para ello, la carpeta de plantillas contiene una subcarpeta por idioma con el código del idioma (`de`, `en`, `fr`, `it`, y también `es`, `pt`, `zh`) y, dentro de ella, las categorías. El cuadro de diálogo de plantillas muestra solo las plantillas en el idioma de la interfaz; si no las hay, las inglesas y, si tampoco, las alemanas. Las subcarpetas con otro nombre son categorías normales, de modo que sus propias plantillas aparecen siempre.

Un documento creado a partir de una plantilla recuerda el idioma de esta: los campos de fecha escriben los meses y los días de la semana en ese idioma, la separación silábica lo sigue (en documentos sin [versiones de idioma](11-seiten-ebenen.md#languages) propias) y la parte de pago de la [factura QR](07-effekte.md#dlg-qrbill) con el resguardo aparece en ese idioma.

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

> **Procedimiento:** paso a paso en [Exportar para la web y las redes sociales](18-ablaeufe.md#workflow-web).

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
| **TTF – fuente TrueType (selección como glifo)** | véase [Exportar como carácter de fuente](#dlg-export-glyph) |

### Exportar como carácter de fuente {#dlg-export-glyph}

Con el tipo de archivo **TTF – fuente TrueType (selección como glifo)**, los objetos seleccionados se convierten en un carácter de una fuente, por ejemplo un logotipo o un símbolo que después puede escribir en cualquier programa. Seleccione primero los objetos que forman el carácter. En el cuadro de diálogo **Exportar como carácter de fuente**, indique:

| Campo | Efecto |
|---|---|
| **Nombre de la fuente:** | nombre de la fuente; una fuente de TANGENTA existente (el mismo archivo) se amplía con el carácter |
| **Carácter:** | la tecla o el carácter al que se asigna el objeto |
| **Altura del objeto:** | en unidades de fuente; un eme tiene 1000 unidades y las mayúsculas miden unas 700 |
| **Borde inferior (línea base = 0):** | a qué distancia por encima (positivo) o por debajo (negativo) de la línea base empieza el objeto |
| **Espaciado a izquierda y derecha:** | espacio en blanco junto al carácter |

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

> **Procedimiento:** paso a paso en [PDF listo para la imprenta](18-ablaeufe.md#workflow-print-pdf).

Puede crear un PDF de dos maneras:

- **Archivo > Compartir como PDF …**: en el cuadro de diálogo de guardar, elija un valor preestablecido en **Valor preest. de PDF:**; **Configuración …** abre todos los ajustes.
- **Archivo > Exportar …** con el tipo de archivo PDF abre directamente el cuadro de diálogo **Configuración de PDF**. Si hay algo seleccionado, el rango de exportación se establece en **Selección**.

Los valores preestablecidos integrados son **Preimpresión**, **Web**, **Distribución de documentos**, **Edición**, **PDF/X-1a**, **PDF/X-3**, **Archivar (CMYK)** y **Archivar (RGB)**. Use **+** para guardar los ajustes actuales como valor preestablecido propio y **−** para eliminar un valor preestablecido propio. TANGENTA recuerda el último valor preestablecido utilizado.

![Configuración de PDF, pestaña General](img/dlg-pdf.png)

| Pestaña | Ajustes principales |
|---|---|
| **General** | **Rango de exportación** (**Documento actual**, **Selección**, **Página actual**, **Páginas:** p. ej. `1-3, 5`), **Tamaño de página** (**Como se define en TANGENTA** o **Determinado por los objetos seleccionados**), **Valor preest. de PDF:**, **Compatibilidad:** (Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Color** | **Generar colores como:** **Nativo** (como en el documento, RGB), **RGB**, **CMYK** o **Escala de grises**; **Incrustar perfil de color: sRGB IEC61966-2.1**; **Conservar sobreimpresiones del documento** |
| **Documento** | **Autor:**, **Palabras clave:**, **Asunto:**, **Optimizar para visualización rápida en la web**, **Incluir hipervínculos** ([enlaces](04-objekte.md#links) en los que se puede hacer clic; desactivado con PDF/X), **Generar marcadores** (uno por página con su nombre), **Generar miniaturas**, **Al iniciar, mostrar:**, **Codificación** ASCII 85 o binaria, **Accesibilidad**: **Avisar de imágenes sin texto alternativo** (comprobación previa) |
| **Objetos** | **Compresión de mapas de bits** (ninguna, ZIP, JPEG con calidad JPEG), **Submuestreo de mapas de bits** para color, escala de grises y monocromo, **Comprimir texto y dibujos lineales**, **Exportar todo el texto como curvas**, **Incrustar fuentes en el documento**, **Incrustar fuentes Base 14**, **Subconjuntos de fuentes**, **Representar los rellenos complejos como mapas de bits** (para filmadoras antiguas) |
| **Preimpresión** | **Límite de sangrado:** en mm, **Marcas de impresora**: **Marcas de corte**, **Marcas de registro**, **Información del archivo**, **Escalas densitométricas**. Con sangrado o marcas, la página del PDF se hace más grande; el formato final (TrimBox) y el sangrado (BleedBox) se guardan en el PDF. |
| **Seguridad** | **Contraseña para abrir el documento**, **Contraseña de permisos**, **Impresión permitida:**, **Cambios permitidos:**, **Permitir copiar texto, imágenes y otro contenido** |
| **Sin problemas** / **Problemas** | Comprobación previa: enumera los posibles problemas con una explicación. **No volver a comprobar** la desactiva. Si informa de errores, TANGENTA pregunta antes de escribir el archivo. Con mapas de bits de menos de 150 ppp (CMYK y PDF/X), indica la resolución más baja y propone como solución [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale). |

Algunos ajustes requieren Ghostscript: la salida en CMYK y en escala de grises, PDF/X, PDF/A-2b, la protección con contraseña, el autor y las palabras clave, los marcadores, las miniaturas y la visualización rápida en la web. Si falta Ghostscript, TANGENTA escribe igualmente el PDF e indica lo que falta. La comprobación previa le avisa de antemano.

## Imprimir {#dlg-print}

> **Procedimiento:** paso a paso en [Imprimir en su propia impresora](18-ablaeufe.md#workflow-print).

**Archivo > Imprimir …** (`Ctrl+P`) abre el cuadro de diálogo de impresión. A la izquierda se ajusta en cuatro pestañas qué se imprime y cómo; a la derecha, una **Vista previa** muestra la hoja: el papel con la proporción y la orientación correctas, encima la página y, rayado, el borde no imprimible de la impresora. La línea inferior indica papel, orientación, escala y hoja, por ejemplo «A4 horizontal · 100 % · Hoja 1 de 8». Con ◀ y ▶ se recorren las hojas. Si la página se reduce o se recorta, el marco y la línea se tiñen de rojo. La vista previa sigue cada cambio.

**El papel se adapta a la página.** Con **Página: Ajustar orientación** (opción predeterminada), el papel gira por hoja: las páginas en horizontal van a papel en horizontal y las páginas en vertical, a papel en vertical, aunque se alternen en el mismo trabajo. Si un controlador de impresora no admite el cambio en mitad del trabajo, TANGENTA gira el contenido 90° en lugar de reducirlo. Lo mismo vale para la vista previa de impresión y la combinación de correspondencia.

### General

| Área | Ajuste |
|---|---|
| **Destino** | **Impresora:** (está preseleccionada la predeterminada y se recuerda la última usada) con **Ajustes de la impresora …** (abre el cuadro de diálogo del sistema con los ajustes del controlador; vale lo que devuelva). **Página:** **Ajustar orientación** (entre paréntesis figura la orientación efectiva), **Vertical** u **Horizontal**. Además **Estado**, **Ubicación** y **Comentario** de la impresora. **Imprimir en archivo (PDF)** pide un nombre de archivo al imprimir. |
| **Intervalo de impresión** | **Todas las páginas**, **Página actual**, **Selección** (solo los objetos elegidos) o **Páginas:** con una entrada como `1-3, 5`. Además **Pares e impares**, **Solo impares** o **Solo pares** (para Todas las páginas y Páginas, por ejemplo para la impresión a doble cara a mano). Una entrada no válida se pone en rojo. |
| **Copias** | **Número de copias:** e **Intercalar** (1-2-3, 1-2-3 en lugar de 1-1, 2-2, 3-3); el esquema muestra las pilas. |
| **Imprimir como imagen** | Envía cada página a la impresora como imagen con la resolución elegida (**dpi**); ayuda con impresoras que reproducen mal líneas, degradados o fuentes. |

Bajo las pestañas se ajusta el **Estilo de impresión**: ajustes guardados de papel, orientación, tamaño, doble cara y color. **Estándar de TANGENTA** es el predeterminado. Si sus ajustes difieren de todos los estilos, figura **Modificado (sin guardar)**; **Guardar como …** crea un estilo propio y **Eliminar** lo quita. Los estilos valen para todos los documentos.

### Color

**Color**, **Escala de grises** o **Blanco y negro**. TANGENTA convierte por sí mismo la escala de grises y el blanco y negro (para ello la página se imprime como imagen y la vista previa ya la muestra así; la resolución se ajusta en **Imprimir como imagen** de la pestaña General).

### Diseño

| Área | Ajuste |
|---|---|
| **Papel y tamaño** | **Papel:** **Como el documento** o uno de los tamaños que conoce la impresora. Si la impresora no tiene el papel de la página, la pestaña Problemas lo indica y la página va al papel predeterminado. **Tamaño:** **Tamaño real (100 %)** (predeterminado), **Ajustar al papel** o **Tamaño personalizado** en porcentaje. La página queda centrada en el papel. |
| **Doble cara** | **Desactivado**, **Borde largo** o **Borde corto**, solo si la impresora puede. |
| **Imposición** | Muestra cómo van las páginas a los pliegos: la disposición (**Página completa**, **Libro**, **Folleto** …) o la hoja de etiquetas, el tamaño del pliego y el número de pliegos. **Imposición …** abre la [imposición](#dlg-imposition); allí también se ajustan marcas de corte, sangrado y marcas de plegado. |

### Problemas

La pestaña se llama **Sin problemas** o **n problemas**, con un signo de advertencia. Comprueba el intervalo de impresión elegido como la [comprobación previa a la impresión](21-einfach.md#simple-print-check) (texto en el borde, letra pequeña, contraste débil, imágenes con poca resolución, marcadores olvidados, CI) y además los ajustes: página y papel con distinta orientación en orientación fija, página más grande que el papel al 100 % (se recorta) y reducción. Un clic en un resultado muestra el lugar en el documento.

### Botones

**Vista previa de impresión** abre la vista previa grande con los mismos ajustes; el botón **»** a su lado muestra u oculta la vista previa de la derecha (TANGENTA lo recuerda); **Imprimir** imprime; **Cancelar** cierra; **Aplicar** recuerda los ajustes sin imprimir; **Ayuda** (`F1`) abre esta sección. TANGENTA recuerda en el documento el intervalo, las copias, la orientación y el tamaño (**Documento** en **Herramientas > Opciones**) y, para todos los documentos, la última impresora usada.

En **Herramientas > Opciones > Global > Imprimir** se especifica si de forma predeterminada solo se imprime la página actual, qué estilo de impresión rige y cómo se orienta el papel de forma predeterminada (**Orientación del papel al imprimir:**, vale para la combinación de correspondencia y para imprimir sin cuadro de diálogo). En **Compatibilidad del controlador**, **La impresora puede ajustar los tamaños de página del documento** determina si el papel adopta el tamaño del pliego; sin esta opción queda el papel de la impresora, la hoja se centra encima y se reduce si es necesario. El texto siempre se imprime como curvas.

Las etiquetas y las disposiciones como «Libro» de las opciones del documento se distribuyen entre las hojas al imprimir (en las etiquetas con posición inicial, llenado y bordes; consulte [Etiquetas](#label-printing)).

### Vista previa de impresión {#dlg-print-preview}

**Archivo > Vista previa de impresión …** muestra las páginas tal como se imprimirán (todas las páginas, o solo la actual si en **Herramientas > Opciones … > Global > Imprimir** está activado **Imprimir solo la página actual de forma predeterminada**). La barra superior es la vista previa de impresión del sistema: ajustar a la página o ajustar al ancho, zoom, orientación vertical y horizontal, paso de una página a otra, configuración de página e impresión. Las etiquetas y las disposiciones como «Libro» aparecen en sus hojas como al imprimir.

Para la impresión y la exportación, los objetos 3D se calculan con la resolución de la salida y se recortan con nitidez con su contorno como trazado vectorial; consulte [3D en impresión y exportación](07-effekte.md#print-3d).

## Configurar la hoja de etiquetas {#dlg-label-stock}

El cuadro de diálogo para etiquetas propias y medidas de hoja: consulte [Etiquetas](#labels).

## Etiquetas {#labels}

> **Procedimiento:** paso a paso en [Tarjetas de visita y etiquetas en una hoja](18-ablaeufe.md#workflow-step-repeat).

Para hojas de etiquetas (etiquetas de dirección, identificadores con nombre, adhesivos, etiquetas de CD), cambie a **Etiquetas** en **Herramientas > Opciones … > Documento > Etiqueta** y elija la hoja en el árbol **Tipos de etiqueta**. El catálogo comprende unas 1500 hojas de más de 30 fabricantes (Avery, Avery Zweckform, Herma, Endisch, Rayfilm, Online Labels, Dymo, Brother y otros) con etiquetas rectangulares, redondas y ovaladas y discos CD/DVD en A4, Letter y otros tamaños de hoja. Los datos de las plantillas proceden de la base de plantillas de gLabels (licencia MIT).

- **Campo de búsqueda** sobre el árbol: escriba fabricante, referencia o tamaño, por ejemplo «L7160», «Zweckform», «70 x 37», «rund» o «CD». Si escribe varias palabras, deben coincidir todas. El árbol muestra solo los resultados; en **Etiquetas propias** están sus hojas guardadas.
- Cada entrada se llama «Número – ancho × alto mm, n por hoja». A la derecha, la vista previa muestra la hoja con todas las etiquetas en su forma (esquinas redondeadas, círculos, orificio de CD); debajo hay una línea como «63,5 × 38,1 mm · 3 × 7 = 21 por hoja · A4».
- Con **OK**, cada página del documento adquiere el tamaño de una etiqueta. Diseñe una página por etiqueta.
- **Personalizar etiqueta …** permite introducir las medidas; consulte más abajo.
- **Papel normal** vuelve atrás: cada página se imprime de nuevo como hoja completa; el árbol y los botones quedan atenuados.
- En etiquetas redondas, ovaladas y de esquinas redondeadas, el área de dibujo muestra la forma como línea guía discontinua (solo con **Mostrar borde de página**). Lo que queda fuera está oscurecido y se omite al imprimir.

### Al imprimir {#label-printing}

En **Al imprimir**, en la página **Etiqueta**, se ajusta cómo van las páginas a la hoja:

| Ajuste | Efecto |
|---|---|
| **Empezar en la etiqueta n.º:** | para hojas ya empezadas: la primera etiqueta que se imprime; las posiciones anteriores quedan vacías. La vista previa las muestra en gris. |
| **Cada página:** **ocupa una etiqueta** | cada página va a la siguiente etiqueta libre; cuando la hoja está llena, empieza una nueva |
| **Cada página:** **llena toda la hoja** | la misma etiqueta en todas las posiciones; cada página da una hoja propia (la primera, desde la posición inicial) |
| **Cada página:** **se imprime varias veces** | cada página va n veces seguidas a la hoja |
| **Imprimir también los bordes de las etiquetas** | dibuja los bordes de todas las etiquetas; para una prueba en papel normal |

**Archivo > Imprimir …** y la vista previa de impresión distribuyen así las páginas en las hojas. Lo mismo vale al **exportar** como PDF (**Archivo > Exportar …**, formato PDF): en **Etiquetas** elija **Hojas de etiquetas (para imprimir)** (predeterminado, una página PDF por hoja) o **Etiquetas individuales** (una página PDF por etiqueta). En un documento de etiquetas, **Archivo > Compartir como PDF …** también escribe las hojas, una página PDF por hoja.

En «Sencillo» se hace con la pestaña **Etiquetas** de la barra lateral: **Importar …** (la importación adapta la etiqueta a las columnas de la lista), las columnas aparecen como {marcadores} en la etiqueta y cada etiqueta se puede cambiar por separado (consulte [Etiquetas](21-einfach.md#simple-labels)); la asignación es después una combinación de correspondencia normal con los nombres de columna como {marcadores}.

### Etiquetas desde los menús y la ventana acoplable {#labels-dock}

El asistente **¿Para qué necesita etiquetas?** (primero el fin, luego la hoja) se inicia en ambas perspectivas con **Archivo > Etiquetas nuevas …** (bajo **Nuevo desde plantilla …**), también sin documento abierto, y con el mosaico **Etiquetas** de la página de inicio. El menú **Herramientas > Etiquetas** contiene:

- **Etiquetas nuevas …**: como en el menú Archivo.
- **Importar lista …**: carga la lista de direcciones (CSV, Excel, Calc). Antes de aceptarla, en el cuadro de diálogo [Importar lista](21-einfach.md#simple-labels-import) comprueba los encabezados de columna y los nombres de los campos.
- **Etiqueta nueva** (`Ctrl+Intro`): crea otra etiqueta.
- **Cambiar hoja de etiquetas …**: elegir otra hoja; el tamaño de todos los diseños de la hoja cambia a la vez.
- **Ventana acoplable Etiquetas**: muestra u oculta la ventana acoplable.
- **Prueba de impresión** e **Imprimir etiquetas …**.

Lo que necesita un documento de etiquetas está atenuado sin él; la barra de estado indica el motivo.

En todas las perspectivas excepto «Sencillo» (también Illustrator e InDesign), la ventana acoplable **Etiquetas** se abre a la derecha en cuanto se activa un documento de etiquetas (también tras abrir un archivo); con otros documentos está oculta. En «Sencillo», las mismas secciones están en la pestaña **Etiquetas** de la barra lateral (consulte [Etiquetas](21-einfach.md#simple-labels)). Sigue el flujo de trabajo de arriba abajo: **elegir hoja, cargar lista, diseñar etiqueta, imprimir**. Cuatro secciones numeradas van una bajo otra; su encabezado (flecha, número, título y, a la derecha, un resumen discreto) pliega y despliega la sección, TANGENTA lo recuerda, y toda la ventana acoplable se desplaza si falta espacio. Los comandos están como iconos planos en una fila de herramientas cada uno (el nombre figura en la información sobre herramientas) y las opciones, como filas con el rótulo a la izquierda; solo **Prueba de impresión** e **Imprimir …** son botones con marco. Cada comando aparece exactamente una vez:

1. **Hoja:** el nombre de la hoja («Avery 7160») y, a la derecha, el enlace **Cambiar hoja …**; el tamaño y el número por hoja («64 × 38,1 mm · 21 por hoja») figuran en el encabezado.
2. **Lista:** una fila de herramientas con los iconos **Importar …** (con lista vacía, con texto y en azul), **Etiqueta nueva**, **Eliminar fila** y **Columnas** (menú; incluye **Generar números …**), y a la derecha el desplazamiento **‹ 4 de 7 ›**. Debajo, la tabla; la fila elegida es la etiqueta actual en el área de dibujo. Cuántas veces se imprime una etiqueta figura en la columna **Cantidad** de la tabla. **Etiqueta nueva** (también `Ctrl+Intro`) crea una etiqueta nueva tras la seleccionada; los campos de la lista (direcciones) quedan vacíos y los textos fijos del diseño se conservan.
3. **Diseñar:** arriba **Insertar campo** (menú) y **Como las demás**; debajo, las filas **Vista** (**Datos** o **Marcadores**: los valores de la lista o los campos como {Nombre}; los {campos} nuevos se escriben en ambas vistas), **Se aplica a** (**Todas** o **Solo esta**) y **Diseño** (selección). Si hay algo que decir («La etiqueta 4 conserva su propio color · **Cambiar también allí**»), la línea de aviso está debajo.
4. **Imprimir:** arriba, una fila de herramientas con **Posiciones usadas** y el botón del lápiz detrás; a la derecha, «Hoja 1 de 2» con **‹ ›** para desplazarse (también con la rueda del ratón sobre el papel); debajo, la hoja entera como vista previa (un clic en una etiqueta lleva a ella); abajo a la derecha, **Prueba de impresión** e **Imprimir …** (azul). El lápiz (o un clic en **Posiciones usadas**) activa el marcado: el botón queda pulsado en azul, una barra de información azul y estrecha muestra las instrucciones y **Listo**, el área alrededor de la hoja tiene un borde azul, y **Prueba de impresión** e **Imprimir …** esperan hasta que haga clic en **Listo**. Si ya hay posiciones marcadas, figura allí, por ejemplo, «Posiciones usadas: 9».

En el área de dibujo se edita la etiqueta actual con todas las herramientas; `Re Pág` y `Av Pág` recorren las etiquetas. Lo que hacen **Vista** y **Se aplica a** está en [Sección 3 «Diseñar»](21-einfach.md#simple-labels-strip). Si cierra la ventana acoplable, queda cerrada para ese documento; con **Herramientas > Etiquetas > Ventana acoplable Etiquetas** o **Ventana > Ventanas acoplables** la recupera. Como cualquier ventana acoplable, se puede mover y desacoplar; también como ventana flotante sigue siendo utilizable.

La [combinación de correspondencia](#dlg-print-merge) pone cada registro en la etiqueta siguiente: registros por páginas del documento dan las etiquetas, con posición inicial y bordes como arriba. **Llena toda la hoja** y **varias veces** no valen en este caso.

### Personalizar etiqueta {#dlg-label-custom}

Si su hoja no está en el catálogo o la impresora imprime desplazado, introduzca usted mismo las medidas en **Herramientas > Opciones … > Documento > Etiqueta** con **Personalizar etiqueta …** (con los valores de la hoja elegida). La vista previa del cuadro de diálogo sigue cada entrada.

| Campo | Efecto |
|---|---|
| **Hoja:** | A4, Letter, Legal, A5, A6, A3 o **Tamaño personalizado …** con **Ancho de la hoja** y **Alto de la hoja** |
| **Forma:** | **Rectángulo** (con **Radio de esquina**), **Redondo** (un **Diámetro**), **Óvalo** o **CD/DVD** (diámetro y **Diámetro del orificio**) |
| **Ancho de la etiqueta**, **Alto de la etiqueta** | tamaño de una etiqueta; cada página adquiere este tamaño |
| **Columnas**, **Filas** | cuántas etiquetas hay una al lado de otra y una debajo de otra en una hoja |
| **Margen izquierdo**, **Margen derecho**, **Margen superior**, **Margen inferior** | distancia de la cuadrícula a los bordes de la hoja; así se compensa una impresora que imprime desplazado |
| **Separación horizontal**, **Separación vertical** | hueco entre las etiquetas |

Tres modos van juntos: sin marca, introduce **Margen izquierdo**, **Margen superior** y las separaciones; TANGENTA calcula los márgenes derecho e inferior. **Márgenes automáticos (cuadrícula centrada)** calcula todos los márgenes a partir de las separaciones. **Separación automática** calcula las separaciones a partir de los márgenes; con **Márgenes iguales**, el margen derecho es igual al izquierdo y el inferior, igual al superior.

Si las etiquetas no caben en la hoja, aparece un aviso rojo en el cuadro de diálogo y **OK** queda bloqueado.

**Guardar como etiqueta propia …** guarda la hoja con un nombre; después está para todos los documentos en **Etiquetas propias**. **Eliminar** quita de nuevo una hoja guardada.

Si quiere el mismo motivo varias veces en papel normal o en cartulina sin crear una página para cada ejemplar, use en la [imposición](#dlg-imposition) la disposición **Repetir el diseño (p. ej., tarjetas de visita)**.

## Combinar correspondencia {#dlg-print-merge}

> **Procedimiento:** paso a paso en [Combinar correspondencia](18-ablaeufe.md#workflow-print-merge).

La combinación de correspondencia imprime un documento varias veces con datos variables, por ejemplo identificadores con nombre, invitaciones o vales.

1. Escriba marcadores de posición en sus textos, por ejemplo «Estimado {Nombre} {Apellido}». Los nombres de campo van entre llaves { }. Los marcadores entre las comillas « » de documentos más antiguos siguen funcionando.
2. Cree una tabla de datos como archivo CSV, por ejemplo en una hoja de cálculo. La primera fila contiene los nombres de campo (Nombre, Apellido …) y cada una de las filas siguientes, un registro. TANGENTA reconoce el separador (punto y coma, coma, tabulación) por sí mismo.
3. Elija **Archivo > Combinar correspondencia …** y **Abrir tabla de datos …**.
4. Con **Vista previa del registro:** o un clic en la tabla, el área de dibujo muestra el aspecto de un registro. **Mostrar marcadores** vuelve a mostrar los campos.
5. Si es necesario, limite la salida en **Registros:**, por ejemplo «1-3, 7». Vacío significa todos.
6. **Guardar como PDF …** escribe todos los registros en un PDF (cada registro con todas las páginas); **Imprimir …** los envía a la impresora.

Si en **Documento > Etiqueta** hay elegida una [hoja de etiquetas](#labels), cada registro va a la etiqueta siguiente; las hojas se llenan, con la posición inicial **Empezar en la etiqueta n.º** para hojas ya empezadas.

El cuadro de diálogo muestra qué marcadores contiene el documento y cuáles de ellos no tienen columna en la tabla. Los marcadores sin columna se quedan sin cambios.

## Recopilar para salida {#collect-output}

> **Procedimiento:** paso a paso en [Recopilar archivos para entregarlos](18-ablaeufe.md#workflow-collect).

**Archivo > Recopilar para salida …** reúne todo lo que necesita una imprenta u otro equipo en una carpeta nueva «‹Nombre› – Salida» dentro de la carpeta de destino elegida:

- una copia del documento (.vek) y un PDF de todas las páginas,
- en la carpeta «Fuentes», los archivos de todas las fuentes utilizadas en el documento,
- en la carpeta «Imágenes», las imágenes en su forma original,
- en la carpeta «Documentos vinculados», los documentos de los que proceden las [páginas colocadas](#dlg-place-page); la copia del documento remite a estos archivos,
- el informe «Info-salida.txt» con los tamaños de página, las fuentes, las imágenes y su resolución efectiva.

Las fuentes sin archivo de fuente y las imágenes por debajo de 200 ppp se indican al final y en el informe. Para las imágenes demasiado pequeñas, el mensaje propone como solución **Mapas de bits > Aumentar resolución con IA …** (véase [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale)).

> **Atención:** Compruebe la licencia de una fuente antes de pasar a otros sus archivos de fuente.

## Imposición {#dlg-imposition}

> **Procedimientos:** paso a paso en [Qué disposición para qué](18-ablaeufe.md#workflow-imposition), [Cuadernillo con grapado a caballete](18-ablaeufe.md#workflow-booklet), [Pliego de 8 páginas](18-ablaeufe.md#workflow-signature) y [Tarjetas de visita y etiquetas en una hoja](18-ablaeufe.md#workflow-step-repeat).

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

**Imprimir …** imprime las hojas impuestas; **Guardar como PDF …** las escribe en un archivo PDF. Como en **Compartir como PDF**, la ventana de guardar ofrece un **Valor preest. de PDF:**; **Configuración …** abre la configuración de PDF, por ejemplo para CMYK, PDF/X o **Exportar todo el texto como curvas** (pestaña **Objetos**). La imposición fija el rango de exportación, el sangrado y las marcas; por eso no aparecen **Rango de exportación**, **Tamaño de página** ni la pestaña **Preimpresión**.

### Preparar para la impresión {#print-ready}

> **Procedimiento:** paso a paso en [PDF listo para la imprenta](18-ablaeufe.md#workflow-print-pdf).

Las imprentas suelen pedir los datos como PDF en el **formato final más sangrado**: para un calendario A3 con 2 mm de sangrado, cada página del PDF mide 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Después de imprimir, se corta al formato final.

1. Abra **Archivo > Imposición …** y elija **Preparar para imprenta (formato final + sangrado)** en **Disposición**.
2. Establezca el **Sangrado**, por ejemplo **2 mm** (TANGENTA propone 2 mm). TANGENTA desactiva las marcas de corte y la información del archivo, porque las imprentas no suelen quererlas.
3. **Tamaño:** **Tamaño original** si el documento ya tiene el formato final; si no, por ejemplo, **A A3** para ampliar páginas A4 a A3.
4. Deje activada **Completar el sangrado que falta (reflejar el borde de la página)** si hay fotos o superficies que terminan exactamente en el borde de la página.
5. **Guardar como PDF …**: el nombre propuesto es «… – listo-para-imprimir.pdf».

El PDF contiene el formato final (TrimBox) y el sangrado (BleedBox) de cada página para que la imprenta corte correctamente. El formato del papel no importa aquí: cada página se convierte en una hoja de PDF propia.

> **Consejo:** En la perspectiva «Sencillo», **Archivo > Descargar … > PDF para la imprenta** hace lo mismo en un solo paso: sangrado de la barra contextual (si no, 3 mm), sangrado que falta reflejado, valor preestablecido Preimpresión. Véase [Descargar](21-einfach.md#simple-download).
