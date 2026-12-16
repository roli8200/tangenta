# Trabajar de forma sencilla

TANGENTA ofrece dos formas de trabajar. En «Sencillo» diseña folletos, carteles, tarjetas y publicaciones para redes sociales con pocos clics: las plantillas, las formas, los textos y las fotos están en una barra a la izquierda; basta con hacer clic en ellos o arrastrarlos a la página. «Avanzado» es la interfaz completa con todas las herramientas, menús y ventanas acoplables. Este capítulo explica «Sencillo» paso a paso.

> **Procedimiento:** un folleto desde la página de inicio hasta el PDF para la imprenta, en [Diseñar un folleto en «Sencillo»](18-ablaeufe.md#workflow-flyer-simple).

## Dos formas de trabajar: Sencillo y Avanzado {#simple-perspectives}

Una **perspectiva** es un entorno de trabajo guardado. Solo determina lo que ve en la ventana: barras, menús y ventanas acoplables. Nunca modifica el documento.

| Perspectiva | Para quién | Qué ve |
|---|---|---|
| **Sencillo** | principiantes, escuelas, asociaciones, trabajos rápidos | la barra lateral con plantillas, elementos, texto y fotos, una barra contextual reducida, la tira de páginas y el botón **Descargar**; menús cortos |
| **Avanzado** | todas las personas que trabajan con gráficos vectoriales clásicos | todas las herramientas, menús, ventanas acoplables y la paleta de colores, como hasta ahora |

Ambas perspectivas trabajan sobre el mismo documento. La selección, los pasos de deshacer y las opciones se conservan al cambiar. Así puede cambiar en mitad del trabajo, por ejemplo para un único comando, y volver después.

Además, para quienes cambian de programa están las perspectivas **Adobe® Illustrator®** y **Adobe® InDesign®**: todos los comandos de «Avanzado», dispuestos y con atajos de teclado como en el programa habitual (véase [Para quienes cambian](#perspective-adobe)).

### Cambiar

- **Arriba a la derecha, junto a los menús**, un botón muestra la perspectiva en la que se encuentra, por ejemplo **Avanzado**. Un clic abre la lista de todas las perspectivas: **Sencillo**, **Avanzado**, en **Para quienes cambian** las perspectivas [Adobe® Illustrator® y Adobe® InDesign®](#perspective-adobe), sus perspectivas personalizadas y los comandos para guardar, restablecer y eliminar. Un clic en una perspectiva cambia a ella.
- **Ventana > Perspectiva** contiene la misma lista.
- En «Sencillo», cada menú termina con **Todos los comandos: cambiar a «Avanzado»**.

Cada perspectiva recuerda su propia disposición de barras y ventanas acoplables. Lo que configure en «Avanzado» se queda allí, aunque entretanto trabaje en «Sencillo».

### La pregunta al crear y abrir

Cuando crea o abre un documento, TANGENTA pregunta en la ventana **Elegir perspectiva**: «¿Cómo desea trabajar en «Nombre»?». Esto se aplica a **Archivo > Nuevo**, **Nuevo desde plantilla …**, **Abrir …**, los archivos abiertos recientemente, la página de inicio y los archivos que arrastra a la ventana.

1. Haga clic en **Sencillo** o **Avanzado**. La perspectiva en la que se encuentra está preseleccionada; `Enter` la confirma.
2. Si no quiere volver a ver la pregunta, marque antes la casilla **No volver a preguntar**. TANGENTA abrirá entonces siempre en la perspectiva actual.

Debajo de los dos botones está el enlace **¿Viene de Adobe Illustrator o InDesign? …**. Despliega dos botones más: **Adobe® Illustrator®** y **Adobe® InDesign®**. Si una de ellas es la perspectiva actual, ya aparecen desplegados.

No aparece ninguna pregunta al importar en un documento abierto, al combinar correspondencia ni al recuperar documentos tras un bloqueo del programa.

En **Herramientas > Opciones > Espacio de trabajo > General**, grupo **Perspectiva**:

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Perspectiva al iniciar:** | **Sencillo**, **Avanzado**, **La última usada**, **Adobe® Illustrator®** o **Adobe® InDesign®** | La última usada |
| **Preguntar por la perspectiva al crear y abrir** | vuelve a activar la pregunta después de haber elegido «No volver a preguntar» | activado |

Quien inicia TANGENTA por primera vez o viene de una versión anterior empieza en «Avanzado», salvo que el valor predeterminado del equipo indique otra cosa (véase más abajo).

### Perspectivas personalizadas

Puede guardar la disposición de las barras y las ventanas acoplables con un nombre propio, por ejemplo «Avanzado» con el Administrador de objetos abierto, con el nombre «Fotos».

| Comando en **Ventana > Perspectiva** | Efecto |
|---|---|
| **Guardar perspectiva como …** | guarda la disposición actual con un nombre; se basa en la perspectiva actual (Sencillo, Avanzado, Adobe® Illustrator® o Adobe® InDesign®) |
| Nombre de una perspectiva personalizada | cambia a ella |
| **Restablecer perspectiva** | deja las barras y las ventanas acoplables de la perspectiva actual tal como vienen de fábrica |
| **Eliminar perspectiva personalizada …** | elimina una perspectiva personalizada |

Las perspectivas personalizadas aparecen en la lista del botón de arriba a la derecha y en **Ventana > Perspectiva**. Si hay una perspectiva personalizada elegida, el botón muestra su nombre (abreviado si es muy largo); su información sobre herramientas indica la perspectiva en la que se basa.

### Valor predeterminado para todos los usuarios de un equipo

Las escuelas, las asociaciones y las empresas pueden establecer en qué perspectiva se inicia TANGENTA para los usuarios nuevos y si pregunta al crear y abrir.

| Valor | Significado |
|---|---|
| `DefaultPerspective` | `Simple` (Sencillo), `Advanced` (Avanzado), `Illustrator` (Adobe® Illustrator®) o `InDesign` (Adobe® InDesign®): se aplica a cada usuario que todavía no haya usado ninguna perspectiva (con «Perspectiva al iniciar: La última usada», el valor predeterminado) |
| `AskPerspective` | `1` o `0`: valor predeterminado de «Preguntar por la perspectiva al crear y abrir»; cada usuario puede cambiarlo en las opciones |

- **Windows:** en la instalación, con `PERSPECTIVE=Simple` y `ASKPERSPECTIVE=0`, por ejemplo `TANGENTA-0.96-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. El instalador escribe los valores en `HKLM\Software\TANGENTA` (véase [Instalación](01-erste-schritte.md#setup-silent)).
- **Linux:** en el archivo `/etc/tangenta/tangenta.ini`, en la sección `[Perspective]`; el Flatpak lee el mismo archivo del equipo.
- **macOS:** con las mismas claves en `/Library/Preferences/ch.tangenta.Tangenta.plist` o en un perfil de configuración.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## Para quienes cambian: Adobe® Illustrator® y Adobe® InDesign® {#perspective-adobe}

Quien ha trabajado hasta ahora con Adobe Illustrator o Adobe InDesign se orienta enseguida en las perspectivas **Adobe® Illustrator®** y **Adobe® InDesign®**: las barras y las ventanas acoplables están donde están en el programa habitual, y valen los atajos de teclado de siempre. Ambas perspectivas tienen todos los comandos y menús de «Avanzado»; solo cambian la disposición y los atajos de teclado.

| Perspectiva | Para quién | Qué cambia respecto a «Avanzado» |
|---|---|---|
| **Adobe® Illustrator®** | quienes han diseñado ilustraciones, logotipos y gráficos con Illustrator | herramientas a la izquierda en una columna, la barra de propiedades arriba como panel Control, paneles a la derecha, atajos de teclado como en Illustrator |
| **Adobe® InDesign®** | quienes han maquetado folletos, revistas y documentos de varias páginas con InDesign | páginas y capas arriba a la derecha, estilos y propiedades de texto debajo, atajos de teclado como en InDesign |

### Cambiar {#perspective-adobe-switch}

- **Arriba a la derecha, junto a los menús:** el botón con la perspectiva actual abre la lista de perspectivas; en **Para quienes cambian** están **Adobe® Illustrator®** y **Adobe® InDesign®**. Si una de ellas está elegida, el botón muestra su nombre.
- **Ventana > Perspectiva** contiene la misma lista.
- En la pregunta al crear y abrir, el enlace **¿Viene de Adobe Illustrator o InDesign? …** despliega las dos perspectivas como dos botones más.
- En **Herramientas > Opciones > Espacio de trabajo > General** también puede elegir **Adobe® Illustrator®** o **Adobe® InDesign®** en **Perspectiva al iniciar:**.

El documento, la selección y los pasos de deshacer se conservan al cambiar. Cada perspectiva recuerda su propia disposición de barras y ventanas acoplables; **Ventana > Perspectiva > Restablecer perspectiva** recupera la disposición de fábrica. **Guardar perspectiva como …** crea una perspectiva personalizada basada en Illustrator o InDesign; tiene los mismos atajos de teclado.

### Atajos de teclado {#perspective-adobe-keys}

Valen los atajos de teclado predeterminados de Windows del programa habitual, siempre que TANGENTA tenga un comando que haga lo mismo. Las tablas completas están en [Para quienes cambian](15-tastenkuerzel.md#keys-switchers), en el capítulo de atajos de teclado.

- Si el programa habitual asigna una tecla que TANGENTA usa para otra cosa, vale la tecla del programa habitual, pero solo en esa perspectiva. Ejemplo: en «Avanzado», `F6` elige el rectángulo; en «Adobe® Illustrator®» abre el color del relleno, y allí el rectángulo se obtiene con `M`.
- Todos los demás atajos de TANGENTA siguen funcionando, por ejemplo `F10` para la herramienta Forma.
- Los menús y la información sobre herramientas de cada herramienta muestran los atajos que valen en cada momento.
- Las letras sueltas como `V`, `A`, `P`, `T` o `M` nunca actúan mientras escribe texto o un campo de entrada tiene el cursor.
- Los atajos siguen la lista de Adobe para Windows con teclado estadounidense. Caracteres como `[`, `]`, `;` o `'` están en otro lugar en otros teclados, como el español; si no llega a un atajo, elija el comando en el menú.

### Adobe® Illustrator® {#perspective-illustrator}

| Área | Posición | Equivalente en Illustrator |
|---|---|---|
| Barra de menús | arriba | todos los menús de «Avanzado» |
| Barra de propiedades | debajo de los menús, a todo lo ancho | panel Control |
| Caja de herramientas | a la izquierda, una columna | barra de herramientas |
| Ventanas acoplables arriba a la derecha | **Propiedades de objeto**, **Administrador de objetos**, **Páginas** | Propiedades, Capas, Mesas de trabajo |
| Ventanas acoplables abajo a la derecha | **Transformaciones**, **Dar forma**, **Administrador de símbolos** | Transformar, Buscatrazos, Símbolos |
| Paleta de colores | en el extremo derecho | Muestras |
| Páginas y barra de estado | abajo | barra de estado |

La barra estándar y la paleta del documento están ocultas, como en el programa habitual. La paleta del documento se muestra con **Ventana > Paleta del documento**, y la barra estándar, con un clic derecho en una barra.

Así se llaman en TANGENTA los comandos habituales:

| En Illustrator | En TANGENTA |
|---|---|
| Crear máscara de recorte (`Ctrl+7`) | **Efectos > SuperClip > Colocar dentro de marco …**: después, haga clic en el marco |
| Trazado compuesto (`Ctrl+8`) | **Organizar > Combinar** |
| Crear contornos (`Ctrl+Shift+O`) | **Organizar > Convertir en curvas** |
| Volver a transformar (`Ctrl+D`) | **Edición > Repetir** |
| Contornear (`Ctrl+Y`) | activar y volver a desactivar **Ver > Estructura alámbrica** |
| Mesas de trabajo | páginas (ventana acoplable **Páginas**) |
| Alinear (`Shift+F7`) | cuadro de diálogo **Organizar > Alinear y distribuir > Alinear y distribuir …** |
| Colocar (`Ctrl+Shift+P`) | **Archivo > Importar …** |
| Empaquetar | **Archivo > Recopilar para salida …** |

### Adobe® InDesign® {#perspective-indesign}

| Área | Posición | Equivalente en InDesign |
|---|---|---|
| Barra de menús | arriba | todos los menús de «Avanzado» |
| Barra de propiedades | debajo de los menús, a todo lo ancho | panel Control |
| Caja de herramientas | a la izquierda, una columna | barra de herramientas |
| Ventanas acoplables arriba a la derecha | **Páginas**, **Administrador de objetos** (con la página maestra arriba del todo) | Páginas con páginas maestras, Capas |
| Ventanas acoplables abajo a la derecha | **Estilos**, **Propiedades de texto**, **Propiedades de objeto** | estilos de párrafo y de carácter; Carácter, Párrafo y Ceñir texto; Trazo y Color |
| Reglas y líneas guía | en el borde del área de dibujo | reglas y guías (`Ctrl+R`, `Ctrl+;`) |
| Paleta de colores | en el extremo derecho | Muestras |
| Páginas y barra de estado | abajo | navegación de páginas |

Las reglas y las líneas guía están activadas de fábrica; **Ver > Reglas** y **Ver > Líneas guía** funcionan igual en todas las perspectivas.

| En InDesign | En TANGENTA |
|---|---|
| Colocar (`Ctrl+D`) | **Archivo > Importar …** |
| Paso y repetición (`Ctrl+Alt+U`) | **Edición > Duplicar por pasos …** |
| Estilos de párrafo y de carácter (`F11`, `Shift+F11`) | ventana acoplable **Estilos** |
| Ceñir texto (`Ctrl+Alt+W`) | ventana acoplable **Propiedades de texto**, grupo **Ajuste de texto** |
| Añadir página (`Ctrl+Shift+P`) | **Diseño > Insertar página** |
| Páginas maestras | la página maestra, arriba del todo en la ventana acoplable **Administrador de objetos**; **Organizar > Mover a página maestra** |
| Empaquetar (`Ctrl+Shift+Alt+P`) | **Archivo > Recopilar para salida …** |

### Aviso sobre marcas {#perspective-adobe-trademarks}

Adobe, Illustrator e InDesign son marcas de Adobe Inc. TANGENTA no tiene ninguna relación con Adobe.

## La ventana en «Sencillo» {#simple-window}

| Área | Posición | Para qué |
|---|---|---|
| Barra de menús | arriba | menús cortos con los comandos más importantes; a la derecha, el cambio de perspectiva |
| [Barra superior](#simple-topbar) | debajo | Inicio, Deshacer, nombre y formato del documento, **Cambiar tamaño …**, **Descargar** |
| [Barra contextual](#simple-context) | debajo | color, fuente, tamaño y más para lo que está seleccionado; además, el [menú contextual](#simple-contextmenu) breve con el botón derecho del ratón |
| [Barra lateral](#simple-sidebar) | izquierda | plantillas, diseños, elementos, texto, fotos, búsqueda de imágenes, marca, IA y capas |
| Área de dibujo | centro | la página |
| [Tira de páginas](#simple-pages) | abajo | todas las páginas en miniatura, páginas nuevas, zoom |
| Barra de estado | en el extremo inferior | posición del ratón, información sobre la selección, mensajes |

### Menús y atajos de teclado {#simple-menus}

Los menús de «Sencillo» solo muestran los comandos más importantes:

| Menú | Comandos |
|---|---|
| **Archivo** | Nuevo, Nuevo desde plantilla, Abrir, Abiertos recientemente, Guardar, Guardar como, Guardar como plantilla, **Cambiar tamaño …**, **Descargar …**, Compartir como PDF, Exportar, Imprimir, Salir |
| **Edición** | Deshacer, Rehacer, Cortar, Copiar, Pegar, Duplicar, Eliminar, Seleccionar todo, **Enlace …** (`Ctrl+H`), **Texto alternativo …** |
| **Ver** | Acercar, Alejar, Ajustar a la página, Vista de libro, Idioma |
| **Organizar** | hacia delante y hacia atrás, Agrupar, Desagrupar |
| **Ventana** | Perspectiva |
| **Ayuda** | como en «Avanzado», además de **Volver a mostrar las sugerencias** |

Todos los atajos de teclado funcionan en ambas perspectivas, también los de los comandos que faltan en los menús cortos: `Ctrl+Z` deshace, `F6` elige la herramienta Rectángulo, `Ctrl+Q` convierte en curvas. Además, en «Sencillo» están las [letras T, R, C y L](#simple-letters).

## La página de inicio {#simple-start}

La página de inicio le ayuda a empezar: pregunta «¿Qué desea diseñar?» y muestra formatos y plantillas en los que basta con hacer clic. Aparece en ambas perspectivas cuando no hay ningún documento abierto (por ejemplo, después de cerrar el último documento o al iniciar con **Pantalla de bienvenida**). En «Sencillo», el botón **Inicio** de la barra superior la abre en cualquier momento sobre el documento; un segundo clic vuelve al documento.

**Buscar:** escriba en el campo de búsqueda lo que desea diseñar, por ejemplo «cartel fiesta de verano», «vale» o «tarjeta de visita». La búsqueda encuentra formatos y plantillas por nombre, categoría y palabra clave, también sin tildes ni diéresis («invitacion» encuentra «invitación»). Los resultados aparecen ya mientras escribe. `Enter` abre el primer resultado; la flecha abajo salta a los resultados.

**Formatos:** un clic crea un documento vacío de ese tamaño. En los formatos en píxeles, las reglas muestran píxeles.

| Formato | Tamaño |
|---|---|
| Cartel A3 | 297 × 420 mm |
| Folleto A5 | 148 × 210 mm |
| Tarjeta de visita | 85 × 55 mm |
| Invitación A6 | 105 × 148 mm |
| Calendario A3 horizontal | 420 × 297 mm |
| Publicación de Instagram | 1080 × 1350 px |
| Presentación 16:9 | 1920 × 1080 px |
| Tamaño personalizado … | abre el cuadro de diálogo [Crear un documento nuevo](01-erste-schritte.md#dlg-new-document) |

**A la izquierda** están **Nuevo documento …**, **Nuevo desde plantilla …** y **Abrir …**; debajo, los archivos abiertos recientemente y la ayuda (**Primeros pasos**, **Vídeos tutoriales**). También puede arrastrar archivos directamente a la página de inicio.

**Las plantillas** están a la derecha, con su número:

- Los botones de las categorías (**Todas**, folletos, tarjetas, calendarios … y **Mis plantillas**) muestran solo esa categoría.
- En **Color:** se elige un color principal (Rojo, Naranja, Amarillo, Verde, Azul, Violeta, Oscuro, Claro). Quedan las plantillas cuya imagen de vista previa tiene sobre todo ese color. Un segundo clic quita el filtro.
- Un clic en una plantilla la abre como documento nuevo sin título. La plantilla en sí no cambia.
- Las plantillas de varias páginas van pasando sus páginas al pasar el ratón por encima («2 de 4»).
- La estrella de arriba a la derecha de una plantilla la añade a favoritos; el botón **Favoritos**, junto a **Todas**, muestra solo esas (los mismos favoritos que en la pestaña [Plantillas](#simple-vorlagen)).
- Si no hay plantillas instaladas, aquí se indica dónde ha buscado TANGENTA, con **Elegir carpeta …** e **Instalar plantillas con el programa de instalación …**.

> **Consejo:** Dónde están sus plantillas y cómo crear las suyas se explica en [Plantillas](12-dateien.md#templates).

## La barra superior {#simple-topbar}

La barra superior solo existe en «Sencillo». De izquierda a derecha:

| Parte | Efecto |
|---|---|
| **Inicio** | muestra la [página de inicio](#simple-start) sobre el documento; un segundo clic vuelve al documento |
| Deshacer, Rehacer | como `Ctrl+Z` y `Ctrl+Shift+Z` |
| Nombre y formato | nombre del documento y formato de la página actual, por ejemplo «A3 vertical · 297 × 420 mm» |
| **Cambiar tamaño …** | el mismo documento en otro formato; véase [Cambiar tamaño](#simple-resize) |
| **Descargar** | PDF para la imprenta, PDF para enviar, imagen o SVG; véase [Descargar](#simple-download) |

## La barra lateral {#simple-sidebar}

La barra lateral de la izquierda contiene todo lo que puede llevar a la página. Consta de una columna estrecha con nueve pestañas y, a su lado, el área que muestra la pestaña elegida. Si la ventana es baja, los botones de la columna se hacen más pequeños y, al final, solo muestran su icono; el nombre aparece entonces en la información sobre herramientas.

| Pestaña | Contenido |
|---|---|
| [Plantillas](#simple-vorlagen) | composiciones listas para la página, como página nueva o como documento nuevo |
| [Diseños](#simple-layouts) | diseños básicos con campos de foto, textos y superficies de color para la página actual |
| [Elementos](#simple-elemente) | formas, líneas, iconos, pegatinas, marcos de foto, cuadrículas, gráficos, fondos, tabla, código QR |
| [Texto](#simple-text) | título, subtítulo, texto normal y los estilos de párrafo del documento |
| [Fotos](#simple-fotos) | imágenes propias y las imágenes que ya están en el documento |
| [Búsqueda de imágenes](#simple-bildersuche) | fotos e iconos libres de Internet, con autor y licencia |
| [Marca](#simple-marke) | colores corporativos, fuentes, logotipos y estilos de párrafo del paquete de CI |
| [IA](#simple-ki) | dibujar, mejorar y ampliar imágenes con IA, quitarles el fondo, traducir textos |
| [Capas](#simple-ebenen) | los objetos de la página como lista: seleccionar, ordenar, ocultar, bloquear |

Así se trabaja con la barra lateral:

- **Hacer clic** inserta un elemento en el centro de la página visible y lo selecciona.
- **Arrastrar** lo coloca exactamente donde suelta el botón del ratón.
- Un clic en la pestaña que ya está abierta pliega el área. La página gana así espacio.
- El botón **?** de la parte superior del área abre la ayuda sobre esa pestaña.

Cada inserción es un único paso de deshacer. El color, la fuente y el tamaño se cambian después arriba, en la [barra contextual](#simple-context).

## Plantillas {#simple-vorlagen}

La pestaña **Plantillas** muestra en miniatura las plantillas de las carpetas de plantillas.

- **Buscar plantillas**: el campo de búsqueda encuentra las mismas plantillas que la búsqueda de la página de inicio.
- Los botones de las categorías acotan la lista; **Todas** vuelve a mostrarlo todo.
- Arriba, en **Adecuadas para …**, aparecen las plantillas con el formato de la página actual; debajo, en **Más plantillas**, las demás.
- **Favoritos:** pase el ratón por encima de una plantilla y haga clic en la estrella de arriba a la derecha. La plantilla aparece entonces arriba del todo, en **Favoritos**; un segundo clic en la estrella la vuelve a quitar.
- **Usados recientemente** muestra las plantillas que ha aplicado, insertado o abierto últimamente.
- Si una plantilla tiene varias páginas, las va pasando mientras el ratón está encima; abajo a la izquierda aparece, por ejemplo, «2 de 4».

Un clic en una plantilla abre un menú:

| Comando | Efecto |
|---|---|
| **Aplicar a esta página** | sustituye los objetos de la página actual por una página de la plantilla. Si hay varias páginas, elija la página (por ejemplo, el reverso de un folleto) en el submenú. Si la plantilla tiene otro tamaño, se ajusta y se centra |
| **Insertar como página nueva** | inserta una página elegida o **Las … páginas** de la plantilla después de la página actual, con el tamaño de página de su documento |
| **Sustituir todas las páginas por estas … …** | solo en plantillas de varias páginas: el documento recibe todas las páginas de la plantilla y las páginas anteriores desaparecen. TANGENTA pregunta antes (con **No volver a preguntar**) |
| **Abrir como documento nuevo** | abre la plantilla como documento nuevo sin título |
| **Todas las páginas y plantillas similares …** | abre la [vista de detalle](#simple-vorlagen-details) |
| **Añadir a favoritos** | como la estrella de la miniatura |

Aplicar, insertar y sustituir son, cada uno, un paso de deshacer.

**No se encontraron plantillas:** si todavía no hay plantillas instaladas, en lugar de una lista vacía la pestaña muestra en qué carpeta ha buscado TANGENTA. **Elegir carpeta …** establece la carpeta de plantillas igual que **Herramientas > Opciones > Global > Plantillas** (véase [Carpetas de plantillas](12-dateien.md#template-folders)); en Windows, **Instalar plantillas con el programa de instalación …** abre el instalador guardado con **Cambiar**, donde puede añadir las plantillas; en los demás sistemas, la página de descarga de tangenta.ch. Lo mismo aparece en la [página de inicio](#simple-start).

### Páginas y plantillas similares {#simple-vorlagen-details}

La vista de detalle muestra una plantilla en grande, con todas sus páginas:

1. En **Páginas**, haga clic en la página que necesita. La vista previa grande la muestra.
2. Elija el comando: **Aplicar la página … a esta página**, **Insertar la página … como página nueva**, **Insertar las … páginas**, **Sustituir todas las páginas por estas … …** o **Abrir como documento nuevo**.
3. La estrella de arriba a la derecha añade la plantilla a favoritos.

En **Plantillas similares** aparecen plantillas de la misma categoría, con el mismo color principal o con el mismo formato; un clic muestra sus detalles. **‹ Plantillas** vuelve a la lista.

> **Consejo:** Ya en la lista ve lo que contiene una plantilla de varias páginas: deje el puntero del ratón sobre la miniatura y la plantilla irá pasando sus páginas («2 de 8»).

## Diseños {#simple-layouts}

La pestaña **Diseños** prepara la página actual con un diseño básico: campos de foto, textos y superficies de color, adecuados al formato vertical, horizontal o cuadrado de la página. Las miniaturas muestran cada diseño con el formato de su página y con los colores y las fuentes del documento; los campos grises con degradado representan fotos.

- **Hacer clic** prepara la página actual, y **arrastrar** a la página también. Es un único paso de deshacer.
- Si ya hay algo en la página, TANGENTA pregunta: **Añadir diseño** conserva los objetos existentes, **Sustituir página** los quita (un [fondo](#simple-elemente-backgrounds) bloqueado se mantiene) y **Cancelar** no cambia nada. Con **No volver a preguntar**, la respuesta se aplica en adelante; **Volver a preguntar**, abajo en la pestaña, vuelve a activar la pregunta.
- **Colocar fotos:** arrastre una foto de [Fotos](#simple-fotos), de la [Búsqueda de imágenes](#simple-bildersuche) o del Explorador de archivos a un campo con «Arrastre una foto aquí». Un doble clic mueve la foto dentro del campo.
- **Cambiar los textos:** los textos son textos de muestra con las fuentes del documento (con paquete de CI, con sus estilos de párrafo). Un doble clic selecciona el texto; después, simplemente empiece a escribir.
- **Buscar:** el campo de arriba encuentra diseños por nombre y tipo, por ejemplo «3 fotos», «a sangre», «cita» o «columnas».
- La estrella de una miniatura añade un diseño a **Favoritos**; **Usados recientemente** muestra los diseños aplicados últimamente.

Cada grupo muestra los diseños más importantes; **Ver todo ›** abre el grupo completo y **‹ Diseños** vuelve atrás. «A sangre» significa que la foto llega hasta el borde de la hoja (hasta el sangrado), de modo que tras el corte no queda ningún borde blanco.

### Solo fotos {#simple-layouts-photos}

De uno a seis campos de foto: una foto grande, dos una junto a otra o una encima de otra, una grande a la izquierda con dos a la derecha, tres columnas, cuadrículas de cuatro y de seis campos, cinco fotos y tres polaroids inclinadas. Muchos existen también a sangre. Entre los campos queda siempre la misma separación.

### Foto y texto {#simple-layouts-phototext}

Una foto con título y texto: foto arriba y texto debajo, foto a la izquierda y texto a la derecha, foto a página completa con un campo de título, foto con pie de foto, dos fotos con título, tres fotos con un texto cada una, una foto redonda con texto y una página de revista con dos columnas de texto.

### Texto {#simple-layouts-text}

Páginas solo con texto: título y subtítulo, título y texto, título con dos o tres columnas, una cita, una lista y un programa con horas (tabulación entre la hora y el punto del programa).

### Con bloque de color {#simple-layouts-color}

Diseños con una superficie en el color principal del documento (con paquete de CI, su color corporativo): franja de color arriba, foto con franja de color abajo, mitad foto y mitad color, superficie de color a la izquierda, una tarjeta de invitación sobre un fondo ligeramente tintado, una foto sobre una superficie de color y una cita entre dos fotos. Los textos sobre la superficie de color son claros. El color se cambia como en cualquier objeto, en la [barra contextual](#simple-context).

## Elementos {#simple-elemente}

La pestaña **Elementos** contiene todo lo que necesita para diseñar. Arriba hay un campo de búsqueda y, debajo, las secciones **Formas**, **Líneas**, **Trazos y acentos**, **Ilustraciones**, **Iconos**, **Insignias y pegatinas**, **Marcos y cuadrículas**, **Tablas**, **Gráficos**, **Fondos**, **Mockups** y **Más**. Cada sección muestra los elementos más importantes; **Ver todo ›** abre la sección completa y **‹ Elementos** vuelve a la vista general.

Si hace clic en un elemento, se coloca en el centro de la página visible; si lo arrastra, se coloca donde lo suelte. Los colores se adaptan al documento: si hay un paquete de CI vinculado, TANGENTA usa su color principal. Después, cambie el color en la [barra contextual](#simple-context).

**Favoritos y usados recientemente:** la estrella que aparece arriba a la derecha de una miniatura al pasar el ratón por encima añade el elemento a **Favoritos**; los favoritos aparecen arriba del todo en la pestaña. Debajo, **Usados recientemente** muestra los elementos que ha insertado últimamente.

**Buscar:** escriba en el campo **Buscar formas, iconos, pegatinas …**. Los resultados aparecen ordenados por tipo, los mejores primero. Se busca en los nombres en el idioma de la interfaz y en inglés, también sin tildes: «flecha», «corazón», «rebajas» o «phone». En una sección abierta, el campo **Buscar en «…»** busca solo en ella.

### Formas {#simple-elemente-shapes}

Unas 290 formas en 16 grupos: **Formas básicas**, **Polígonos** (del pentágono al dodecágono, también redondeados), **Estrellas y sellos** (de 4 a 24 puntas, explosiones, sellos en arco y ondulados, rosetas), **Flechas** (flechas de bloque, en ángulo, en arco, circulares y de retorno), **Diagrama de flujo**, **Bocadillos**, **Nubes**, **Corazones**, **Pancartas y cintas**, **Gotas**, **Engranajes**, **Asteriscos**, **Flores y formas orgánicas**, **Formas abstractas**, **Cruces y signos más** y **Formas de contorno**.

**Ver todo ›** muestra cada grupo en una fila; **Todos (…) ›**, junto al nombre del grupo, abre el grupo completo y **‹ Formas** vuelve a todos los grupos. La búsqueda encuentra formas en el idioma de la interfaz y en inglés, también por el nombre del grupo: «engranaje», «gear», «nube», «sello», «diagrama de flujo».

Las formas siguen siendo editables. Los polígonos y las estrellas conservan sus esquinas y puntas, los rectángulos sus esquinas (**Esquinas** en la barra contextual), y los bocadillos y las flechas de las formas perfectas, su tirador; todas las demás son curvas. Cada forma llega en el color principal del documento; el color se cambia en la barra contextual, en **Relleno**, y todas las demás propiedades, en **Más …**. Las formas perfectas también están en la [herramienta](03-werkzeuge.md#tool-shapes).

### Líneas {#simple-elemente-lines}

| Grupo | Elementos |
|---|---|
| **Líneas** | continua, discontinua (corta, larga), de puntos, de trazo y punto, gruesa, finísima, doble |
| **Líneas con flecha** | puntas rellenas y abiertas, punta estrecha, punta de arpón, punta doble, media punta, flechas discontinuas y de puntos |
| **Extremos de línea** | puntos, anillos, cuadrados y rombos (rellenos y vacíos), línea de cota, punto y flecha |
| **Curvas y en ángulo** | línea curva y flecha curva, arco, flecha en ángulo y en escalón, línea ondulada y en zigzag, flecha con bucle |

Si hay una línea seleccionada, la [barra contextual](#simple-context) muestra, junto a **Color** y **Grosor**, los botones **Tipo de trazo** (continua, discontinua, de puntos) y **Extremos de línea**. Este último ofrece arriba la elección rápida (sin flecha, flecha al final, al inicio, en ambos extremos) y, debajo, todos los extremos de línea por separado para **Inicio** y **Final**: flechas abiertas y rellenas, círculo, anillo, cuadrado, rombo (relleno y vacío), barra transversal y punto. Esto vale para cualquier línea, también para una que haya dibujado usted.

### Trazos y acentos {#simple-elemente-strokes}

Unos 130 trazos que parecen hechos a mano: **Subrayados**, **Pinceladas y trazos curvos**, **Separadores y líneas decorativas**, **Flechas dibujadas a mano**, **Círculos y marcas** (rodeado, marca de verificación, signo de exclamación, chispas) y **Llaves y marcos**. Además, las pinceladas con trazo artístico: Pincelada, Subrayado, Trazo curvo, Rodeado, Rotulador y Onda de pincel.

Un trazo es una superficie rellena: se cambia de color en la barra contextual, en **Relleno**, y al ampliarlo crece en proporción.

> **Consejo:** «Rodeado» y «Rotulador» resaltan una palabra en un cartel: arrastre el trazo sobre la palabra y colóquelo detrás del texto con **Posición > Enviar atrás** (o con el botón derecho del ratón: **Capa > Enviar atrás**).

### Ilustraciones {#simple-elemente-graphics}

Más de 9000 ilustraciones en color de tres colecciones libres: caritas, corazones, personas y gestos, animales, plantas, comida y bebida, vehículos, música, oficina y tecnología, símbolos, banderas y los logotipos de marcas conocidas. **Ver todo ›** las muestra ordenados por temas, cada uno con una fila de ejemplos y su propio **Ver todo ›**. Además hay temas para ocasiones: **Fiestas y celebraciones**, **Navidad e invierno**, **Pascua y primavera**, **Carnaval y fiesta**, **Suiza y 1 de agosto** y **Escuela y aprendizaje**.

En un tema, elija arriba el estilo:

| Estilo | Aspecto | Colección |
|---|---|---|
| **En relieve** | degradados suaves, luces y sombras | Microsoft Fluent Emoji (licencia MIT) |
| **Dibujado** | colores nítidos con contorno negro, como dibujadas a mano | OpenMoji (CC BY-SA 4.0) |
| **Plano** | colores nítidos sin contorno | Microsoft Fluent Emoji (licencia MIT) |
| **Logotipos** | logotipos de redes sociales y marcas en el color de la marca | Simple Icons (CC0) |

Busque en inglés o en alemán lo que muestra la ilustración: «heart», «cat», «pizza», «gift», «christmas tree», «dog» o «Schweiz» para la bandera suiza. Los logotipos se encuentran por el nombre de la marca, por ejemplo «Instagram», «WhatsApp» o «YouTube».

Una ilustración llega a la página como objetos vectoriales con sus propios colores: se mantiene nítida al ampliarla y se imprime limpia. Los contornos y las luces suaves se escalan con ella al insertarla. Un logotipo es una sola forma en el color de la marca; se cambia como cualquier forma, con **Relleno**.

#### Cambiar colores {#simple-graphics-colors}

Si selecciona una ilustración de varios colores, la barra contextual muestra, en lugar de **Relleno**, el botón **Cambiar colores** con los colores principales de la ilustración. Un clic abre los colores uno por uno; haga clic en uno y elija el color nuevo. Los tonos más claros y más oscuros del mismo color (sombreados y degradados) cambian con él; los demás colores se mantienen. Cada cambio se puede anular con **Deshacer**. Esto vale también para otros grupos de varios colores.

> **Nota sobre las licencias:** puede usar las ilustraciones libremente, también para impresos comerciales. Quien difunda una ilustración de OpenMoji debe citar la fuente, por ejemplo «Ilustración: OpenMoji, CC BY-SA 4.0». Los logotipos son marcas de sus titulares: úselos solo cuando se refiera a la marca (por ejemplo, «Síguenos en Instagram») y respete las directrices de la marca. Los textos de las licencias acompañan al programa (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

Las ilustraciones están en un archivo propio junto al programa (graphics/graphics.pack, unos 11 MB). Si falta, la sección muestra un aviso; en ese caso, repare la instalación.

### Iconos {#simple-elemente-icons}

Más de 5000 iconos de la colección libre **Tabler Icons** (licencia MIT): teléfono, correo, ubicación, reloj, calendario, persona, casa, coche, corazón, flechas y muchos más. En **Ver todo ›**, elija arriba **Contorno** (líneas) o **Relleno** y, en **Todas las categorías**, una categoría.

Un icono llega a la página como curvas vectoriales, en el color de texto del documento o en el color del CI. Si amplía un icono de contorno, el grosor del trazo crece con él y el icono conserva su aspecto.

> **Consejo:** Busque lo que muestra el icono, no su finalidad: «teléfono» en lugar de «contacto», «ubicación» o «mapa» para una dirección.

### Insignias y pegatinas {#simple-elemente-stickers}

Unos 40 elementos llamativos listos para carteles y folletos: sellos («Nuevo», «Top», «Calidad», «Eco»), explosiones («Rebajas», «Oferta», «¡Guau!»), etiquetas y etiquetas de precio, cintas («Más vendido», «Inauguración»), cintas de esquina, sellos de tampón («Limitado») y bocadillos con texto.

Una pegatina es un grupo de formas y texto. El texto se cambia con un doble clic, y el color, en la barra contextual. Los textos aparecen en el idioma de la interfaz.

### Marcos y cuadrículas {#simple-elemente-frames}

Los **marcos de foto** son marcos vacíos para una foto, más de 120 en nueve grupos:

| Grupo | Marcos |
|---|---|
| **Formas básicas** | círculo, cuadrado, redondeado, óvalo, arco, hexágono, estrella, corazón, triángulo, rombo, cápsula, gota, nube, bocadillo, sello, escudo, entrada … |
| **Película y foto** | Polaroid, foto instantánea horizontal y apilada, tira de película, negativo, diapositiva, tira de fotomatón, copia con borde blanco, esquinas de foto, sello de correos |
| **Dispositivos** | móvil (también en horizontal y con botón), tableta, portátil, pantalla, pantalla con marco inferior, reloj, ventana del navegador, televisor: la pantalla es el marco |
| **Papel** | papel rasgado, tira de papel, foto con cinta adhesiva, esquina ondulada, esquina doblada, nota con chincheta, pila de papeles, borde de papel de barba |
| **Flores**, **Manchas de pintura** | flores, trébol, cuadrifolio; formas orgánicas con una mancha de color detrás en el color principal o secundario |
| **Retro** | marcos decorativos ovalados y con arcos, art déco, marco doble, cartela, arco de ventana, corona de puntos, etiqueta vintage, rayos, borde ondulado |
| **Letras**, **Números** | de la A a la Z y del 0 al 9 en una fuente gruesa: la foto rellena el carácter |

Los ornamentos, las manchas de color y los colores de los dispositivos forman parte del marco: selecciónelo y cambie el color en la barra contextual. Un marco vacío muestra «Arrastre una foto aquí».

Las **cuadrículas y collages** dividen la página en 2 a 25 casillas, unas 160 disposiciones ordenadas por número de casillas: cuadrículas regulares, una casilla grande con otras pequeñas al lado, mosaicos y molinetes, por ejemplo «Cuadrícula: 2 × 2» o «Cuadrícula: 5 casillas, variante 3». La cuadrícula llena la página dentro de los márgenes, con una pequeña separación entre las casillas. Cada casilla es un marco de foto. Las páginas completas con texto e imagen están en [Plantillas](#simple-vorlagen).

Así se coloca una foto en el marco:

- Arrastre una foto de la pestaña **Fotos**, del Explorador de archivos o del escritorio sobre el marco.
- O seleccione el marco y haga clic después en una foto de la pestaña **Fotos**.

La foto llena el marco y queda centrada. Un doble clic en el marco selecciona la foto que contiene: ahora puede moverla o ampliarla hasta que se vea el encuadre adecuado. Técnicamente, el marco es un [SuperClip](07-effekte.md#superclip).

### Tablas {#simple-elemente-tables}

Unas 30 tablas ya diseñadas, ordenadas por finalidad. Cada una tiene un encabezado de color; muchas, además, bandas, etiquetas de color o una fila de totales. Sustituya simplemente los textos de ejemplo por los suyos.

| Grupo | Tablas |
|---|---|
| **Para empezar** | tablas vacías en seis estilos: Encabezado y líneas, Bandas, Sencilla, Título y encabezado, Redondeada, Con borde |
| **Seguimiento** | Inventario (con imágenes), Lista de contactos, Clientes potenciales, Pedidos, Lista de socios |
| **Cálculo** | Presupuesto, Tabla de costes, Partidas de la factura (con IVA), Plan de ahorro, Liquidación de gastos |
| **Tareas** | Seguimiento de tareas, Lista de comprobación, Plan de proyecto, Planificar un evento |
| **Planificación** | Plan semanal, Plan del día, Horario, Menú semanal, Cuadrante de turnos |
| **Educación** | Lista de asistencia, Lista de notas, Deberes |
| **Precios** | Lista de precios, Comparar planes, Carta de bebidas, Paquetes |

- **Cambiar el texto:** doble clic en una celda y escriba, como en cualquier [tabla](03-werkzeuge.md#tool-table).
- **Las sumas se calculan solas:** en Presupuesto, Tabla de costes, Factura, Plan de ahorro, Gastos y Notas hay fórmulas como `=SUMME(B3:B7)` o `=MITTELWERT(B3:D3)` (nombres de función en alemán; también valen los ingleses, `SUM` y `AVERAGE`). Si cambia un número, la suma se actualiza al instante. Los importes aparecen como moneda, por ejemplo «CHF 2’000.00». Los números y la moneda siguen la configuración regional de Windows, no el idioma de la interfaz: con la región Alemania, el mismo importe aparece como «2.000,00 €». La moneda es el euro o el dólar estadounidense donde la región los usa, y si no, el franco suizo.
- **Etiquetas:** los estados como «Hecho», «En curso» o «Pendiente» y las categorías aparecen sobre una marca de color. El texto se escribe como siempre; el color de la marca es el color de relleno de la celda.
- **Celdas de imagen:** en Inventario, la columna **Imagen** muestra campos de imagen vacíos. Arrastre una foto encima, o seleccione la tabla y haga clic en una foto de la pestaña **Fotos**: la foto llena el siguiente campo vacío.

**Cambiar el estilo:** si hay una tabla seleccionada, la [barra contextual](#simple-context) muestra **Estilo**, **Color** y **Líneas**.

| Botón | Efecto |
|---|---|
| **Estilo** | **Líneas**, **Bandas**, **Bandas y líneas**, **Redondeada**, **Marco**, **Cuadrícula**, **Solo línea de encabezado** o **Sencilla (sin color)**; debajo, activar y desactivar **Fila de título**, **Fila de encabezado**, **Filas con bandas**, **Fila de totales**, **Resaltar la primera columna** y **Redondear esquinas**, y **Color de énfasis …** |
| **Color** | el color de énfasis: título y encabezado intensos, bandas y fila de totales con un tono claro |
| **Líneas** | color de las líneas entre las filas |

Otro estilo solo cambia el aspecto; el título, el encabezado y la fila de totales se mantienen. Las filas nuevas adoptan el estilo al instante. Un color propio que dé a una celda tiene prioridad sobre el estilo. Si hay un paquete de CI vinculado, las tablas nuevas llegan en el color principal del CI. En «Avanzado» encontrará el mismo menú en **Estilo de tabla**, en la barra de propiedades.

### Gráficos {#simple-elemente-charts}

Una galería con plantillas en cinco grupos. Cada plantilla es un gráfico real con datos de ejemplo adecuados:

| Grupo | Plantillas |
|---|---|
| **Columnas y barras** | Columnas, Barras, Columnas agrupadas, Barras agrupadas, Columnas apiladas, Barras apiladas, Columnas 100 %, Barras 100 % |
| **Líneas** | Líneas, Línea con puntos, Varias líneas, Líneas suavizadas |
| **Circular y anillo** | Circular, Anillo, Medio anillo, Semicírculo |
| **Áreas** | Áreas, Áreas apiladas, Área suavizada |
| **Progreso** | Progreso, Barra de progreso, Indicador |

- Un clic inserta el gráfico en el centro de la página visible; si lo arrastra, se coloca donde lo suelte.
- **Añadir datos** (arriba en **Ver todo ›**) abre [Datos del gráfico](04-objekte.md#dlg-chart): elija el tipo y escriba sus propios números o péguelos desde Excel y Calc.
- Los números de un gráfico insertado se cambian con **Editar datos …** en la barra contextual o con un doble clic en el gráfico.
- **100 %** muestra las proporciones de cada categoría: cada columna llega hasta el 100 %. **Medio anillo**, **Semicírculo** e **Indicador** dibujan solo la mitad del círculo, de izquierda a derecha pasando por arriba.

Todo lo demás se explica en [Gráficos](04-objekte.md#charts) y [Datos del gráfico](04-objekte.md#dlg-chart).

### Fondos {#simple-elemente-backgrounds}

Un clic coloca un fondo en la página actual: **Colores** (primero los colores del documento o del CI), **Degradados** (entre ellos «Degradado en el color principal» y «Degradado color principal y secundario») y **Patrones** como puntos, rayas, cuadros y ondas.

- El fondo cubre toda la página, incluido el sangrado.
- Queda al fondo de todo, en la capa «Fondo», y está bloqueado. Así no lo moverá por descuido al hacer clic en la página.
- Otro fondo sustituye al anterior.
- **Quitar fondo** (primera entrada) lo vuelve a quitar.

### Mockups {#simple-elemente-mockups}

Un **mockup** muestra su diseño sobre una foto: el folleto en dos manos, la tarjeta de visita entre los dedos, el cartel enmarcado en la pared, el sitio web en el portátil, la etiqueta en la taza. Así usted y sus clientes ven cómo queda el resultado impreso antes de que vaya a la imprenta.

Las fotos están ordenadas por grupos:

| Grupo | Fotos |
|---|---|
| **Impresos** (27) | folleto en las manos, ante una pared clara, en el escritorio, en el casco antiguo, en pila y en el tablón; hoja A4; postales; tarjetas de visita entre los dedos, en vertical, en pila y por delante y por detrás; tarjeta de felicitación; invitación con sobre; libro; revista; folleto de varias páginas; cuaderno; carta de restaurante; papel de carta con sobre; calendario de pared; pegatinas redondas y rectangulares; entrada; foto instantánea |
| **Dispositivos** (17) | portátil, smartphone (en la mano, con el pulgar, en horizontal, en el escritorio, dos uno junto a otro), tableta, monitor, televisor, reloj inteligente, portátil y smartphone juntos |
| **Ropa y bolsas** (12) | camiseta (blanca, negra, en una percha, puesta), sudadera con capucha, sudadera, bolsa de tela, bolsa de papel, delantal |
| **Envases** (15) | taza, taza en las manos, tarro de miel, botella de vino, frasco de cosmética, lata, vela en tarro, vaso de café para llevar (el diseño sigue la curvatura); bolsa de café, caja de envío, caja de producto (cara frontal y lateral), caja de pizza, caja de regalo, etiqueta en la tapa, tubo |
| **Paredes y marcos** (16) | póster enmarcado, con cinta adhesiva, en una pared de ladrillo y con listones de madera; marco de fotos; lienzo; tres marcos; valla publicitaria; parada de autobús; escaparate; roll-up; caballete publicitario; letrero de puerta |

**Insertar:** haga clic en una foto. TANGENTA crea después de la página actual una página nueva «Mockup» del tamaño de la foto y coloca la foto en ella. En la zona de la foto aparece su página, deformada en perspectiva y con la luz de la foto: las sombras y las luces se mantienen, y los dedos y las tiras adhesivas quedan por encima del diseño. Si la foto tiene varias zonas (por ejemplo, el anverso y el reverso de dos tarjetas de visita), la segunda zona muestra la página siguiente.

- Si al hacer clic hay objetos seleccionados, el mockup muestra solo esos objetos, por ejemplo un logotipo.
- Si arrastra una foto a la página, se coloca en ese lugar de la página actual en lugar de en una página nueva.
- Si hay un mockup seleccionado, un clic en otra foto solo cambia la foto; lo que muestra se mantiene.

**Se actualiza solo:** si cambia su página, el mockup cambia con ella al instante. Un mockup se guarda con el documento y se incluye en resolución completa al descargar como PDF o imagen. La forma más rápida de obtener una imagen del mockup es descargar la página «Mockup» como PNG o JPG.

En la barra contextual de un mockup:

| Botón | Efecto |
|---|---|
| **Muestra: página …** | qué página aparece en la zona (con varias zonas, la primera; las demás, las páginas siguientes) |
| **Rellenar** / **Mostrar entero** | Rellenar cubre toda la zona y recorta lo que sobresale; Mostrar entero muestra la página completa con un borde blanco |
| **Cambiar foto** | otra foto, la misma página |
| **Convertir en imagen** | el mockup se convierte en una foto normal y ya no cambia con el diseño |

> **Consejo:** Si el formato de página se ajusta a la foto (A5 vertical para el folleto, 85 × 55 mm para la tarjeta de visita), el diseño se ve sin borde y sin sangrado. Si no, elija **Mostrar entero**.

Las fotos se generaron para TANGENTA con una IA de imágenes; no muestran personas reales ni marcas. Están en el archivo «mockups.tgm», junto al programa. Si falta, la sección muestra un aviso; los mockups ya insertados se conservan, porque la foto y las zonas se guardan en el documento.

#### Insertar mockup (Avanzado) {#dlg-mockup}

En «Avanzado», **Edición > Mockup …** abre el mismo catálogo como cuadro de diálogo: arriba, el grupo y un campo de búsqueda; debajo, las fotos. En **El mockup muestra:** elija una página o los objetos seleccionados; con **En una página nueva después de la actual (con el tamaño de la foto)** decide si el mockup recibe una página propia o se coloca en el centro de la página actual. Un doble clic en una foto la inserta enseguida.

En la barra de propiedades de un mockup están los mismos ajustes que en la barra contextual de «Sencillo»: qué página muestra cada zona, **Rellenar** o **Mostrar entero**, **Cambiar foto …** y **Convertir en imagen**. Como cualquier objeto, un mockup se puede mover, escalar, girar y dotar de transparencia o de sombra.

### Más {#simple-elemente-more}

| Elemento | Efecto |
|---|---|
| **Tabla** | 3 × 3 celdas en el centro de la página; véase [Tabla](03-werkzeuge.md#tool-table) |
| **Código QR** | dirección web, contacto o texto como código QR; véase [Código QR](07-effekte.md#dlg-qrcode) |
| **Factura QR** | recibo de pago suizo con código QR; véase [Factura QR suiza](07-effekte.md#dlg-qrbill) |
| **Código de barras** | EAN-13 y otros; el contenido se cambia en la barra contextual; véase [Código de barras](07-effekte.md#barcode) |

## Texto {#simple-text}

| Botón | Efecto |
|---|---|
| **Añadir título** | título grande |
| **Añadir subtítulo** | tamaño mediano |
| **Añadir texto** | texto normal para más información |

El texto nuevo se coloca como **cuadro de texto** en el centro de la página y queda seleccionado. Haga doble clic en el texto para cambiarlo. La fuente, el tamaño, el color y la alineación se cambian en la [barra contextual](#simple-context).

### El cuadro de texto {#simple-textfeld}

Un cuadro de texto ajusta las líneas del texto a su anchura, como un párrafo en una carta:

- **Escribir:** si una línea se hace demasiado larga, el texto salta a la línea siguiente y el cuadro se hace más alto. Si borra texto, vuelve a hacerse más bajo.
- **Cambiar la anchura:** arrastre el tirador izquierdo o el derecho. El texto se vuelve a repartir en líneas; las letras no cambian.
- **Más grande o más pequeño:** arrastre un tirador de esquina. El cuadro crece junto con la fuente, sin deformarse.
- **Girar:** arrastre el [tirador de rotación](#simple-handles) redondo que hay debajo del cuadro.

Un cuadro de texto nuevo es tan ancho como su texto de muestra; con la letra `T`, al menos la mitad de ancho que la página. Si su texto se alarga, ensanche el cuadro con el tirador lateral.

Los textos de documentos antiguos y de algunas plantillas no tienen ajuste de línea (texto artístico): cada línea es tan larga como su texto. Si arrastra allí un tirador lateral, el texto se convierte en un cuadro de texto con esa anchura, con la misma fuente y el mismo tamaño. Un doble clic edita ambos tipos por igual.

Otras plantillas tienen marcos de texto con altura fija. Si cambia su texto en «Sencillo», el marco se convierte en un cuadro de texto y crece con el texto; así no desaparece ningún texto en la parte inferior del marco. Los marcos con varias columnas y los marcos enlazados conservan su altura fija.

> **Consejo:** En «Avanzado», un cuadro de texto es un marco de texto de párrafo cuya altura sigue al texto; véase [Cuadros de texto con altura automática](06-text.md#text-autoheight).

Si el documento tiene un paquete de CI, los textos toman sus estilos de párrafo (título, subtítulo, texto base). En **Estilos de párrafo del documento** aparecen todos los estilos de párrafo como muestras: un clic aplica ese estilo al texto seleccionado; si no hay ningún texto seleccionado, inserta un texto nuevo con ese estilo.

> **Consejo:** La tecla `T` inserta un texto al instante; véase [Las letras T, R, C y L](#simple-letters).

## Fotos {#simple-fotos}

La pestaña **Fotos** es para sus propias imágenes:

- **Insertar imagen …** elige un archivo de imagen de su equipo.
- Arrastre imágenes desde el Explorador de archivos al campo **Arrastre sus imágenes aquí o directamente a la página**, o directamente a la página o a un marco de foto.
- **Imágenes del documento** muestra las imágenes que ya están en el documento (primero las de la página actual). Un clic vuelve a insertar una imagen; si la arrastra, la coloca en ese lugar o en un marco de foto. Si hay un marco de foto seleccionado, la imagen entra en el marco.
- **Buscar imágenes en Internet ›** abre la pestaña [Búsqueda de imágenes](#simple-bildersuche).

## Búsqueda de imágenes {#simple-bildersuche}

La pestaña **Búsqueda de imágenes** contiene toda la [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search): fotos e iconos libres de Wikimedia Commons, Openverse y otros archivos, con autor y licencia.

1. Escriba en el campo de búsqueda lo que debe aparecer en la foto, por ejemplo «girasol», y haga clic en **Buscar**.
2. Haga clic en una foto: se coloca en el centro de la página. O arrástrela al lugar deseado o sobre un marco de foto.
3. Si hay un marco de foto seleccionado, la foto en la que hace clic entra en el marco. Un doble clic muestra la foto en grande.

En **Fotos e iconos** elige qué se busca; **Fuentes y licencias** muestra los archivos, el interruptor **solo de uso libre** y las claves. **Mostrar:** oculta los resultados de archivos concretos, **Cargar más** trae más resultados y **Resolución:** determina qué versión se inserta. El autor y la licencia aparecen después en el nombre de la imagen (pestaña **Capas** o Administrador de objetos) y brevemente en la barra de estado. Algunos archivos requieren una clave; cómo introducirla se explica en [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search).

> **Atención:** Muchas licencias libres exigen citar al autor. Escriba el crédito en su obra terminada tal como lo pide la licencia.

## Marca {#simple-marke}

La pestaña **Marca** muestra la imagen corporativa de su empresa o asociación a partir del [paquete de CI](17-ci-projekte.md#ci-overview) al que está vinculado el documento:

| Parte | Efecto |
|---|---|
| **Colores corporativos** | Un clic colorea el objeto seleccionado. El color queda vinculado al CI: si el color corporativo cambia en el CI, se actualiza en el documento. |
| **Fuentes** | las fuentes permitidas; un clic las aplica al texto seleccionado |
| **Logotipos** | un clic inserta el logotipo |
| **Estilos de párrafo** | los estilos del CI, como en la pestaña Texto |

Si el documento no está vinculado a ningún paquete de CI, la pestaña lo indica y ofrece **Vincular paquete de CI …** (véase [Vincular un documento a un CI](17-ci-projekte.md#dlg-ci-link)). Debajo aparecen los **Colores del documento**, listos para hacer clic.

## IA {#simple-ki}

La pestaña **IA** reúne las funciones de IA en botones grandes. Un botón aparece atenuado mientras no haya nada adecuado seleccionado; su información sobre herramientas indica el motivo.

| Botón | Efecto | Requiere |
|---|---|---|
| **Dibujar con IA** | un modelo de imagen dibuja la foto como dibujo a lápiz, al carboncillo o a la acuarela | cuenta de IA con modelo de imagen |
| **Mejorar imagen** | optimizar colores y luz con IA | cuenta de IA con modelo de imagen |
| **Ampliar imagen** | completa la imagen que falta hasta el borde de la página con sangrado | cuenta de IA con modelo de imagen |
| **Aumentar resolución** | más píxeles para la impresión; el tamaño en la página no cambia | solo este equipo |
| **Quitar fondo** | elimina el fondo, en este equipo y sin subir nada | solo este equipo |
| **Trazos artísticos** | lápiz, carboncillo, acuarela y estilos pictóricos como Monet o Van Gogh, sin nube | solo este equipo |
| **Traducir texto** | traduce las páginas de un documento multilingüe (véase [Documentos multilingües](11-seiten-ebenen.md#languages)) | cuenta de IA |
| **Asistente de IA** | trabajar con la IA en el documento: preguntar, modificar, diseñar (véase [Asistente de IA](09-ki.md#docker-ai)) | cuenta de IA |

Los botones de imagen abren las versiones sencillas de las herramientas de imagen; véase [Editar imágenes](#simple-image). Si todavía no hay ninguna cuenta de IA configurada, **Configurar IA …** lleva a **Herramientas > Opciones > Global > IA** (véase [Cuentas de IA](09-ki.md#dlg-ai-accounts)). Para las imágenes hace falta una cuenta de OpenAI o Google Gemini con clave de API; el proveedor factura según el consumo. Quitar fondo, Aumentar resolución y Trazos artísticos se calculan en su equipo y no cuestan nada.

## Capas {#simple-ebenen}

La pestaña **Capas** enumera los objetos de la página actual. Lo de arriba está delante.

- **Un clic** en una entrada selecciona el objeto.
- **Arrastrar** en la lista cambia el orden: lo que arrastra hacia arriba queda después delante de los demás objetos.
- El **ojo** oculta un objeto y lo vuelve a mostrar. Los objetos ocultos no aparecen ni en pantalla ni al imprimir ni en los PDF y las imágenes.
- El **candado** bloquea un objeto: ya no se puede mover ni modificar. Así protege, por ejemplo, un fondo.

Si todavía no hay nada en la página, la pestaña lo indica. El [Administrador de objetos](11-seiten-ebenen.md#docker-objects) de «Avanzado» ofrece más posibilidades.

## Las letras T, R, C y L {#simple-letters}

En «Sencillo», una sola letra inserta al instante un objeto en el centro de la página visible y lo selecciona:

| Tecla | Inserta |
|---|---|
| `T` | un [cuadro de texto](#simple-textfeld); puede empezar a escribir enseguida |
| `R` | un rectángulo |
| `C` | un círculo |
| `L` | una línea |

Las letras solo actúan si no está editando un texto y ningún campo de entrada tiene el cursor. Al escribir en un texto o en un campo, escriben como siempre. En «Avanzado», estas letras no tienen este efecto.

## La barra contextual {#simple-context}

La barra contextual de arriba solo muestra lo imprescindible para lo que ha seleccionado. Es la barra de propiedades de «Avanzado» en una forma reducida y con botones grandes.

| Selección | Botones |
|---|---|
| nada | **Formato de página** (con **Tamaño personalizado**), anchura y altura, **Vertical** y **Horizontal**, **Fondo** (color de las páginas), **Sangrado:** |
| texto | **Fuente**, **Más pequeño**, tamaño de fuente, **Más grande**, **Color**, **Negrita**, **Cursiva**, **Alineación** (a la izquierda, centrado, a la derecha, justificado), **Subrayado**, **Tachado**, **Mayúsculas y minúsculas**, **Lista**, **Espaciado**, **Transparencia**; véase [Dar formato al texto](#simple-context-text) |
| forma, grupo, marco de foto | **Relleno**, **Contorno** (grosor y color, **Sin contorno**), **Esquinas** (en rectángulos), **Transparencia**, **Reflejar** |
| ilustración de varios colores | **Cambiar colores** en lugar de **Relleno**; véase [Cambiar colores](#simple-graphics-colors); además **Contorno**, **Transparencia** y **Reflejar** |
| línea | **Color**, **Grosor**, **Tipo de trazo**, **Extremos de línea** (también **Inicio** y **Final** por separado; véase [Líneas](#simple-elemente-lines)), **Transparencia**, **Reflejar** |
| imagen | las herramientas de imagen; véase [Editar imágenes](#simple-image); además **Borde**, **Transparencia** y **Reflejar** |
| gráfico | **Tipo**, **Editar datos …**, **Colores**, **Leyenda**, Mostrar valores, Apilado, **Transparencia** |
| tabla | **Estilo**, **Color**, **Líneas**, **Transparencia**; véase [Tablas](#simple-elemente-tables) |

Con cualquier selección se añaden: **Posición** (hacia delante y hacia atrás, alinear con la página; véase [Posición](#simple-position)), **Copiar formato** (véase [Copiar formato](#simple-format-painter)), **Duplicar** (`Ctrl+D`), **Eliminar** (`Del`), **Bloquear** o **Desbloquear** y **Más …**.

Si la ventana es estrecha, los botones solo muestran su icono (el nombre aparece entonces en la información sobre herramientas) y el campo de la fuente se estrecha.

**Más …** abre los cuadros de diálogo completos como en «Avanzado»; según la selección, por ejemplo **Carácter y párrafo …**, **Estilos …**, **Relleno …**, **Relleno degradado …**, **Pluma de contorno …**, **Esquinas …**, **Transformar …** y **Propiedades de objeto …**. Si no hay nada seleccionado, ofrece **Configurar página …**, **Fondo …** y **Administrar páginas …**; con una imagen, todos los comandos del menú **Mapas de bits**.

**Elegir colores:** un botón de color abre una selección con los **Colores corporativos** del CI, los **Colores del documento** y los **Colores básicos**; **Ninguno** quita el color y **Más colores …** abre el cuadro de diálogo de color completo. Un color corporativo queda vinculado al CI.

**Sangrado:** hasta dónde pueden sobrepasar el borde de la página los fondos y las imágenes. Las imprentas suelen pedir 3 mm. El valor también se aplica a **PDF para la imprenta**.

### Dar formato al texto {#simple-context-text}

Si está editando un texto, los botones actúan sobre la selección o sobre el párrafo que contiene el cursor; si el texto solo está seleccionado, sobre todo el texto.

| Botón | Efecto |
|---|---|
| **Subrayado**, **Tachado** | línea debajo del texto o a través de él; un segundo clic la quita |
| **Mayúsculas y minúsculas** (aA) | **Como se escribió**, **MAYÚSCULAS**, **minúsculas** o **Versalitas**. Solo cambia la presentación: si vuelve a elegir **Como se escribió**, el texto aparece tal como lo escribió |
| **Lista** | **Sin lista**, **Viñetas** (•) o **Numeración** (1., 2., 3. …). Los números cuentan a lo largo de los párrafos numerados consecutivos; cada párrafo (`Enter`) es un punto de la lista |
| **Espaciado** | **Espaciado de caracteres** (en milésimas del tamaño de fuente, de −200 a 800; 0 = normal) e **Interlineado** (del 50 al 300 %; 100 % = normal), cada uno con un control deslizante. Mientras arrastra, ve el efecto; todo junto es un paso de deshacer |
| **Transparencia** | como en las formas; 0 % = opaco |

### Líneas, borde y reflejar {#simple-context-lines}

| Botón | Efecto |
|---|---|
| **Tipo de trazo** (en líneas) | continua, discontinua, de puntos y otros estilos de línea |
| **Extremos de línea** (en líneas) | **Sin flecha**, **Flecha al final**, **Flecha al inicio**, **Flechas en ambos extremos** |
| **Borde** (en imágenes) | un marco alrededor de la imagen: **Sin borde**, un grosor (una imagen sin borde recibe entonces uno gris oscuro) y **Color del borde …** |
| **Reflejar** | **Reflejar horizontalmente** (intercambiar izquierda y derecha) o **Reflejar verticalmente** (intercambiar arriba y abajo) |

### Posición {#simple-position}

**Posición** abre un desplegable con dos partes. Permanece abierto hasta que hace clic fuera de él; así puede probar varias posiciones seguidas.

| Parte | Botones |
|---|---|
| **Capa** | **Traer al frente**, **Traer adelante**, **Enviar atrás**, **Enviar al fondo**. Un fondo bloqueado queda siempre abajo del todo |
| **Alinear con la página** | **Izquierda**, **Centro**, **Derecha**, **Arriba**, **Medio**, **Abajo**: desplaza la selección al borde de la página o al centro de la página |

Si hay varios objetos seleccionados, **Alinear con la página** los mueve como un conjunto; su posición relativa se mantiene. Cada clic es un paso de deshacer. Si quiere alinear objetos entre sí o colocarlos con precisión en milímetros, cambie a «Avanzado» para ese paso (**Organizar > Alinear y distribuir**) o use **Más … > Transformar …**.

### Copiar formato {#simple-format-painter}

**Copiar formato** (el rodillo) da a un objeto el aspecto de otro:

1. Seleccione el objeto que ya tiene el aspecto que desea.
2. Haga clic en **Copiar formato** en la barra contextual (o en el [menú contextual](#simple-contextmenu)). El puntero del ratón se convierte en un rodillo.
3. Haga clic en el objeto que debe recibir ese formato. `Esc` cancela.

| De → a | Qué se transfiere |
|---|---|
| texto → texto | fuente, tamaño, color, negrita, cursiva y los demás formatos de carácter, el formato de párrafo (alineación, espaciado), contorno y transparencia; el texto en sí no cambia |
| forma → forma | relleno, contorno (color, grosor, tipo de trazo, extremos de línea) y transparencia |
| texto → forma, forma → texto | el color (el color del texto pasa a ser el relleno y viceversa), contorno y transparencia |
| de una imagen o a una imagen | borde y transparencia |

Copiar el formato es un paso de deshacer; después queda seleccionado el destino.

## Tiradores: cambiar el tamaño y girar {#simple-handles}

Un objeto seleccionado muestra tiradores redondos en las esquinas, barras en los lados y, debajo, el **tirador de rotación**, un botón redondo con una flecha.

| Tirador | Efecto |
|---|---|
| esquina | cambia el tamaño de forma proporcional, nada se deforma; un texto crece junto con la fuente |
| lado | solo cambia la anchura o la altura de una forma o de una imagen. Un texto solo tiene los tiradores izquierdo y derecho: cambian la anchura del [cuadro de texto](#simple-textfeld) y las letras no cambian. Un marco de texto con altura fija tiene además los tiradores superior e inferior para su altura; un texto girado solo tiene las esquinas |
| tirador de rotación | gira alrededor del centro de la selección. Encaja en 0°, 45°, 90° …; con `Shift` o `Ctrl` gira en pasos de [Restringir ángulo](20-optionen.md#opt-ws-edit) (predeterminado 15°). El ángulo aparece junto al puntero del ratón, contado en el sentido de las agujas del reloj (un cuarto de vuelta a la derecha muestra 90°) |

- Si hay varios objetos seleccionados o un grupo contiene texto, solo hay esquinas y el tirador de rotación; así ninguna fuente se deforma.
- `Shift` al arrastrar un tirador cambia el tamaño desde el centro.
- Si el tirador de rotación queda por abajo fuera de la ventana, aparece encima del objeto.

En «Avanzado» se aplican los tiradores habituales: un segundo clic en la selección muestra los tiradores para girar e inclinar.

## El menú contextual {#simple-contextmenu}

En «Sencillo», un clic con el botón derecho del ratón en un objeto abre un menú breve:

| Entrada | Efecto |
|---|---|
| **Editar datos del gráfico …** | solo en un gráfico, arriba del todo: abre el cuadro de diálogo [Datos del gráfico](04-objekte.md#dlg-chart) |
| **Copiar**, **Pegar**, **Duplicar**, **Eliminar** | como `Ctrl+C`, `Ctrl+V`, `Ctrl+D` y `Del` |
| **Copiar formato** | véase [Copiar formato](#simple-format-painter) |
| **Alinear con la página ›** | **Izquierda**, **Centro**, **Derecha**, **Arriba**, **Medio**, **Abajo**, como en [Posición](#simple-position) |
| **Capa ›** | **Traer al frente**, **Traer adelante**, **Enviar atrás**, **Enviar al fondo** |
| **Enlace …**, **Texto alternativo …** | un enlace o una descripción para lectores de pantalla en el objeto |
| **Bloquear objeto** o **Desbloquear objeto** | un objeto bloqueado ya no se puede mover ni modificar |
| **Agrupar** o **Desagrupar** | reúne varios objetos seleccionados en un grupo o lo vuelve a disolver |
| **Todos los comandos …** | abre en el mismo lugar el menú contextual completo como en «Avanzado» |

Un clic con el botón derecho en un lugar vacío ofrece **Pegar**, **Seleccionar todo** y **Todos los comandos …**.

## Editar imágenes {#simple-image}

Cuando selecciona una imagen, la barra contextual muestra las herramientas de imagen. Ofrecen las funciones de imagen de «Avanzado» en forma sencilla: un clic o unas pocas propuestas con vista previa, como mucho un control deslizante **Intensidad** y luego **Aplicar**. **Más …** abre en cada caso el cuadro de diálogo completo con todos los ajustes. Cada **Aplicar** es un paso de deshacer.

| Botón | Efecto |
|---|---|
| **Mejorar** | optimizar la imagen con IA: colores, luz y nitidez |
| **Ampliar** | ampliar la imagen con IA, por ejemplo hasta el borde de la página con sangrado |
| **Quitar fondo** | eliminar el fondo con un clic; la flecha de al lado abre el **Asistente de recorte …** |
| **Efectos** | trazos artísticos, filtros de foto, efectos creativos y 3D con imágenes de vista previa |
| **Recortar** | trazar un marco alrededor de la imagen y recortar |
| **Enderezar** | enderezar un horizonte torcido con un control deslizante |
| **Calcar** | convertir en vectores (SuperTrace) |
| **Aumentar resolución** | más píxeles con IA para la impresión; el tamaño en la página no cambia |

Si un botón aparece atenuado, su información sobre herramientas indica el motivo, por ejemplo «La imagen está bloqueada. Desbloquéela primero para editarla.».

### Mejorar {#simple-image-improve}

El cuadro de diálogo **Mejorar imagen** ofrece las propuestas **Natural**, **Vivo**, **Cálido**, **Frío** y **Luminoso**.

- **Mejorar con IA** envía la imagen al proveedor de IA configurado. La IA suele tardar entre medio minuto y dos minutos. Cada petición da una variante; **Aplicar** la acepta y **Otra variante** vuelve a preguntar.
- **Ajustar automáticamente sin IA** equilibra los tonos y los colores directamente en TANGENTA, sin IA y sin coste.

Si falta una cuenta de IA con modelo de imagen, **Configurar IA …** lleva a las opciones. Más información: [Optimizar imagen con IA](08-bitmaps.md#dlg-ai-image).

### Ampliar {#simple-image-expand}

El cuadro de diálogo **Ampliar imagen** hace que la IA pinte en los bordes la imagen que falta. Propuestas:

| Propuesta | Efecto |
|---|---|
| **Hasta el borde de la página con sangrado** | después, la imagen sobrepasa el borde de la página |
| **Relación de aspecto …** | completa la imagen hasta otra relación de aspecto |
| **Rellenar el marco** | llena por completo el marco de foto |
| **Libre (mm por lado) …** | medidas propias para cada lado |

La vista previa muestra el tamaño nuevo en píxeles y el borde a cuadros que pinta la IA. **Ampliar con IA** lo inicia. Más información: [Ampliar la imagen con IA](08-bitmaps.md#dlg-ai-expand).

### Quitar fondo

**Quitar fondo** elimina el fondo con un clic. El modelo de IA calcula en este equipo y no se sube ninguna imagen. Una ventana muestra los pasos **Cargar modelo**, **La IA busca el motivo** y **Calcular bordes**. Para imágenes difíciles (pelo, cristal, colores parecidos), la flecha junto al botón abre el [Asistente de recorte](08-bitmaps.md#dlg-cutout-assistant).

### Efectos {#simple-image-effects}

El cuadro de diálogo **Efectos** muestra a la izquierda imágenes de vista previa de su foto, ordenadas por grupos:

| Grupo | Efectos |
|---|---|
| **Trazos artísticos** | Lápiz, Carboncillo, Acuarela, Pintura al óleo y los estilos pictóricos Monet, Renoir, Van Gogh, Seurat y Cézanne |
| **Filtros de foto** | Automático, Más cálido, Más frío, Más claro, Más vivo, Blanco y negro, Duotono, Desenfoque, Más nítido |
| **Creativo** | Viñeta, Marco, Mosaico, Cristales, Bloque de vidrio, Semitono, Póster, Solarizar, Vidrio ahumado |
| **3D** | Relieve, Esfera, Abombar, Pellizcar, Girar, Perspectiva, Cilindro, Rizo de página |

1. Haga clic en una imagen de vista previa. A la derecha aparece la vista previa grande.
2. Con **Intensidad:** ajuste la fuerza del efecto.
3. **Comparar antes y después** muestra el original para compararlo.
4. Haga clic en **Aplicar**.

**Más …** abre el cuadro de diálogo completo de ese efecto; véase [Efectos de mapa de bits](08-bitmaps.md#dlg-bitmap-effects).

### Recortar

**Recortar** coloca sobre la imagen un marco con tiradores. Arrastre los tiradores hasta que dentro del marco quede solo el encuadre deseado, y haga doble clic en el marco o pulse `Enter`.

### Enderezar {#simple-image-straighten}

Arrastre el control deslizante **Girar:** hasta que el horizonte o los bordes queden paralelos a las líneas guía. Después, el borde se recorta de forma que no queden esquinas vacías. **0°** devuelve el control deslizante a cero. Más información: [Enderezar imagen](08-bitmaps.md#dlg-straighten).

### Calcar {#simple-image-trace}

Calcar convierte la imagen en superficies vectoriales que se pueden ampliar y cambiar de color sin pérdida de calidad. Elija una propuesta:

| Propuesta | Para |
|---|---|
| **Logotipo** | pocas superficies de color nítidas con bordes lisos |
| **Foto detallada** | muchos colores y detalles finos |
| **Dibujo lineal** | líneas oscuras sobre fondo claro, por ejemplo un boceto |

Más información: [SuperTrace](08-bitmaps.md#dlg-trace).

### Aumentar resolución

**Aumentar resolución** abre el cuadro de diálogo [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale). Este aumenta la resolución de las fotos demasiado pequeñas para la impresión y, si lo desea, de todas las imágenes del documento a la vez.

### Dibujar con IA {#simple-image-draw}

Elija un estilo (**Lápiz**, **Carboncillo**, **Tinta**, **Acuarela**, **Impresionismo**) y, si lo desea, escriba lo que quiere, por ejemplo «trazo suave» o «más color». **Dibujar** envía la imagen al modelo de imagen. Más información: [Dibujar con IA](08-bitmaps.md#dlg-ai-art).

## Páginas: la tira de páginas {#simple-pages}

La tira de páginas de abajo muestra todas las páginas en miniatura. La página actual aparece resaltada.

| Parte | Efecto |
|---|---|
| Clic en una miniatura | cambia a esa página |
| Arrastrar una miniatura | reordena las páginas (un paso de deshacer) |
| Clic con el botón derecho | **Duplicar** o **Eliminar** la página |
| **+** | inserta después de la página actual una página del mismo tamaño |
| **Vista de cuadrícula** | muestra todas las páginas una junto a otra (vista de varias páginas); allí también puede editarlas |
| Zoom | **Ajustar a la página** o un nivel fijo del 25 % al 400 % |

En una ventana baja (por ejemplo, en un portátil pequeño), la tira se estrecha: las miniaturas se hacen más pequeñas y llevan su número dentro. Así queda más espacio para la página.

## Cambiar tamaño {#simple-resize}

**Cambiar tamaño …** en la barra superior o en el menú **Archivo** convierte su documento en el mismo documento con otro formato, por ejemplo un cartel A4 en una publicación de Instagram.

1. Elija un formato de la lista:
    - **Papel**: de A0 a A6, Letter, Legal, Tarjeta de visita
    - **Pantalla y redes sociales**: Publicación de Instagram, Instagram cuadrado, Historia de Instagram, Publicación de Facebook, Miniatura de YouTube, Presentación 16:9 (en píxeles)
    - **Tamaño personalizado …**: anchura y altura en mm o px
2. En los formatos de papel, elija la **Orientación:** **Vertical** u **Horizontal**. Debajo de la lista se indica el tamaño nuevo de la página.
3. Decida si se crea una copia o se modifica este documento (véase más abajo).
4. Haga clic en **Crear copia** o en **Cambiar tamaño**.

| Ajuste | Efecto |
|---|---|
| **Cambiar este documento** desactivado (predeterminado) | TANGENTA crea una copia con el formato nuevo, por ejemplo «Cartel (A4 vertical)». Su documento se queda como está. |
| **Cambiar este documento** activado | cambia el formato de este documento; un paso de deshacer |

El contenido se escala de forma proporcional y se centra; nada se deforma. Si la relación de aspecto no coincide, queda espacio en el borde. En una foto, **Ampliar** (Ampliar la imagen con IA) completa ese espacio hasta el borde. Si el formato de página está bloqueado por el CI, TANGENTA lo indica y no cambia nada.

> **Consejo:** TANGENTA convierte los formatos en píxeles a mm con 96 ppp. Al descargar como imagen, la imagen se genera exactamente con esos píxeles.

## Descargar {#simple-download}

**Descargar** en la barra superior (o **Archivo > Descargar …**) no pregunta por formatos de archivo, sino por la finalidad:

| Finalidad | Resultado |
|---|---|
| **PDF para la imprenta** | formato final con sangrado (valor de la barra contextual; si no, 3 mm), sangrado que falta reflejado, valor preestablecido Preimpresión (CMYK); cada página en una hoja propia con formato final (TrimBox) y sangrado (BleedBox) |
| **PDF para enviar** | PDF pequeño, fuentes incrustadas, texto con búsqueda, [enlaces](04-objekte.md#links) en los que se puede hacer clic |
| **Imagen PNG** | para pantalla y web, una imagen por página |
| **Imagen JPG** | para fotos y correo, archivos pequeños, una imagen por página |
| **SVG** | gráfico vectorial para la web, un archivo por página |

1. Haga clic en **Descargar** y elija la finalidad.
2. En **Páginas:**, elija **Todas** o **Solo** e introduzca las páginas, por ejemplo `1-3, 5`.
3. Haga clic en **Descargar** y elija la carpeta y el nombre del archivo. Para la imprenta, TANGENTA propone «Nombre – listo-para-imprimir.pdf».

Después, la barra de estado indica dónde está el archivo. Las imágenes de varias páginas llevan un número en el nombre, por ejemplo `Cartel-1.png`, `Cartel-2.png`. Los formatos de papel se generan como imagen a 150 ppp; los formatos de pantalla, exactamente con sus píxeles.

Si el documento está vinculado a un CI, TANGENTA comprueba las reglas del CI antes de generar un PDF, igual que con **Compartir como PDF**. CMYK requiere Ghostscript; si falta, el PDF se genera igualmente y la barra de estado indica lo que falta.

> **Atención:** Para la impresión, las fotos necesitan unos 300 ppp en el tamaño impreso. Cómo encontrar las fotos demasiado pequeñas y aumentar su resolución se muestra en [Aumentar la resolución de las imágenes para imprimir](18-ablaeufe.md#workflow-upscale).

Más información: [Preparar para la impresión](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exportar](12-dateien.md#dlg-export).

## Sugerencias la primera vez {#simple-hinweise}

La primera vez que trabaja en «Sencillo», TANGENTA muestra tres breves sugerencias con una flecha:

1. **Todo para insertar** señala la barra lateral.
2. **Editar** señala la barra contextual.
3. **¿Listo?** señala **Descargar**.

**Siguiente** pasa a la siguiente sugerencia, **Listo** cierra la última y **Omitir** las cierra todas. Las sugerencias solo aparecen cuando hay un documento abierto, nunca sobre la página de inicio y nunca junto con la pregunta por la perspectiva. No bloquean nada: puede seguir trabajando al lado.

TANGENTA muestra las sugerencias solo una vez. **Ayuda > Volver a mostrar las sugerencias** (solo en «Sencillo») las muestra de nuevo.
