# Trabajar de forma sencilla

TANGENTA ofrece dos formas de trabajar. En «Sencillo» diseña folletos, carteles, tarjetas y publicaciones para redes sociales con pocos clics: las plantillas, las formas, los textos y las fotos están en una barra a la izquierda; basta con hacer clic en ellos o arrastrarlos a la página. «Avanzado» es la interfaz completa con todas las herramientas, menús y ventanas acoplables. Este capítulo explica «Sencillo» paso a paso.

> **Procedimiento:** un folleto desde la página de inicio hasta el PDF para la imprenta, en [Diseñar un folleto en «Sencillo»](18-ablaeufe.md#workflow-flyer-simple).

## Dos formas de trabajar: Sencillo y Avanzado {#simple-perspectives}

Una **perspectiva** es un entorno de trabajo guardado. Solo determina lo que ve en la ventana: barras, menús y ventanas acoplables. Nunca modifica el documento.

| Perspectiva | Para quién | Qué ve |
|---|---|---|
| **Sencillo** | principiantes, escuelas, asociaciones, trabajos rápidos | la barra lateral con plantillas, elementos, texto y fotos, una barra contextual reducida, la tira de páginas y **Archivo > Descargar …**; menús cortos |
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

- **Windows:** en la instalación, con `PERSPECTIVE=Simple` y `ASKPERSPECTIVE=0`, por ejemplo `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. El instalador escribe los valores en `HKLM\Software\TANGENTA` (véase [Instalación](01-erste-schritte.md#setup-silent)).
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
| [Barra superior](#simple-topbar) | debajo | Inicio, Deshacer, nombre y formato del documento, **Cambiar tamaño …**, **Buscar**, **Opciones** (engranaje) |
| [Barra contextual](#simple-context) | debajo | color, fuente, tamaño y más para lo que está seleccionado; además, el [menú contextual](#simple-contextmenu) breve con el botón derecho del ratón |
| [Barra lateral](#simple-sidebar) | izquierda | plantillas, marca, diseños, elementos, texto, fotos, búsqueda de imágenes, IA, etiquetas y capas |
| Área de dibujo | centro | la página |
| [Tira de páginas](#simple-pages) | a la derecha (o abajo) | todas las páginas en miniatura, páginas nuevas, zoom |
| Barra de estado | en el extremo inferior | posición del ratón, información sobre la selección, mensajes |

### Menús y atajos de teclado {#simple-menus}

Los menús de «Sencillo» solo muestran los comandos más importantes:

| Menú | Comandos |
|---|---|
| **Archivo** | Nuevo, Nuevo desde plantilla, Abrir, Abiertos recientemente, Guardar, Guardar como, Guardar como plantilla, **Cambiar tamaño …**, **Descargar …**, **Comprobar antes de imprimir …**, Compartir como PDF, Exportar, Imprimir, Salir |
| **Edición** | Deshacer, Rehacer, Cortar, Copiar, Pegar, Duplicar, Eliminar, Seleccionar todo, **Enlace …** (`Ctrl+H`), **Texto alternativo …** |
| **Insertar** | Imagen desde archivo, Imagen desde la búsqueda, Generar imagen con IA, Crear tabla nueva, Gráfico, Código QR, Código de barras, Factura QR suiza, Etiquetas, Mockup |
| **Ver** | Acercar, Alejar, Ajustar a la página, Vista de libro, **Páginas a la derecha** o **Páginas abajo**, **Mostrar margen de seguridad**, Líneas guía, **Columnas y márgenes …**, Idioma |
| **Organizar** | hacia delante y hacia atrás, Agrupar, Desagrupar |
| **Ventana** | Perspectiva, **Opciones …** (`Ctrl+J`) |
| **Ayuda** | como en «Avanzado» (arriba del todo, la **Búsqueda de comandos …**), además de **Volver a mostrar las sugerencias** |

Todos los atajos de teclado funcionan en ambas perspectivas, también los de los comandos que faltan en los menús cortos: `Ctrl+Z` deshace, `F6` elige la herramienta Rectángulo, `Ctrl+Q` convierte en curvas. Además, en «Sencillo» están las [letras T, R, C y L](#simple-letters).

Lo que no muestran los menús cortos se encuentra con la [Búsqueda de comandos](#simple-command-search): pulse `/` o `Ctrl+F` y escriba lo que desea hacer.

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
| Etiquetas | Hoja con etiquetas, consulte [Etiquetas](#simple-labels) |

**Página vacía:** La fila más discreta de debajo crea un documento vacío en un tamaño de papel: **A3**, **A4**, **A5** y **A6**; si Windows está configurado para EE. UU. o Canadá, también **Letter** y **Legal**. El conmutador **Vertical | Horizontal** gira la vista previa de las tarjetas y la página nueva (A4 horizontal = 297 × 210 mm); TANGENTA recuerda su elección. **Tamaño personalizado …** al final de la fila abre el cuadro de diálogo [Crear un documento nuevo](01-erste-schritte.md#dlg-new-document). La búsqueda también encuentra estos formatos («A4», «vacía»).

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
| **Seleccionar**, **Editar trayecto** | las dos herramientas: **Seleccionar** (flecha) marca, mueve, cambia el tamaño, gira y estira; **Editar trayecto** cambia los puntos y las curvas de una forma o línea (como la herramienta Forma `F10` en «Avanzado»). Después de escribir, un clic junto al texto o `Esc` vuelve a Seleccionar |
| Nombre y formato | nombre del documento y formato de la página actual, por ejemplo «A3 vertical · 297 × 420 mm» |
| **Cambiar tamaño …** | el mismo documento en otro formato; véase [Cambiar tamaño](#simple-resize) |
| **Cambiar tamaño …** | en un [documento de etiquetas](#simple-labels), a la vez el tamaño de todas las etiquetas; la hoja se cambia en la pestaña **Etiquetas**, en **1 Hoja** (**Cambiar hoja …**), y **Insertar campo** está en **3 Diseñar** |
| **Buscar** | abre la [Búsqueda de comandos](#simple-command-search): encontrar cualquier comando y la ayuda, también con `/` |
| **Opciones** (engranaje, en el extremo derecho) | abre las [Opciones](20-optionen.md): ajustes del programa y del documento. Lo mismo hace **Ventana > Opciones …** (`Ctrl+J`); también la búsqueda de comandos encuentra «Opciones» |

## La barra lateral {#simple-sidebar}

La barra lateral de la izquierda contiene todo lo que puede llevar a la página. Consta de una columna estrecha con diez pestañas y, a su lado, el área que muestra la pestaña elegida. Si la ventana es baja, los botones de la columna se hacen más pequeños y, al final, solo muestran su icono; el nombre aparece entonces en la información sobre herramientas.

| Pestaña | Contenido |
|---|---|
| [Plantillas](#simple-vorlagen) | composiciones listas para la página, como página nueva o como documento nuevo |
| [Marca](#simple-marke) | colores corporativos, fuentes, logotipos y estilos de párrafo del paquete de CI; [brandings, colores y fuentes](#simple-marke-styles) para todo el documento |
| [Diseños](#simple-layouts) | diseños básicos con campos de foto, textos y superficies de color para la página actual |
| [Elementos](#simple-elemente) | formas, líneas, iconos, pegatinas, marcos de foto, cuadrículas, gráficos, fondos, tabla, código QR |
| [Texto](#simple-text) | título, subtítulo, texto normal, los estilos de párrafo del documento y [combinaciones de fuentes](#simple-text-combos) ya preparadas |
| [Fotos](#simple-fotos) | imágenes propias y las imágenes que ya están en el documento |
| [Búsqueda de imágenes](#simple-bildersuche) | fotos e iconos libres de Internet, con autor y licencia |
| [IA](#simple-ki) | dibujar, mejorar y ampliar imágenes con IA, quitarles el fondo, traducir textos |
| [Etiquetas](#simple-labels) | hoja, lista, diseño e impresión de un documento de etiquetas; si no, **Crear etiquetas …** |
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
- **Buscar:** el campo de arriba encuentra diseños por nombre, tipo y ocasión, por ejemplo «3 fotos», «a sangre», «cita», «tarjeta de visita» o «factura QR».
- La estrella de una miniatura añade un diseño a **Favoritos**; **Usados recientemente** muestra los diseños aplicados últimamente.

Cada grupo muestra los diseños más importantes; **Ver todo ›** abre el grupo completo y **‹ Diseños** vuelve atrás. «A sangre» significa que la foto llega hasta el borde de la hoja (hasta el sangrado), de modo que tras el corte no queda ningún borde blanco.

### Diseños en «Avanzado» {#dlg-insert-layout}

En «Avanzado» y en las perspectivas para quienes cambian de programa, **Insertar > Diseño …** abre los mismos diseños en el cuadro de diálogo **Insertar diseño**: búsqueda, grupos, favoritos y «Usados recientemente» como en la pestaña. Un clic coloca el diseño en la página actual y cierra el cuadro de diálogo; si la página ya contiene algo, TANGENTA pregunta como se describe arriba. **Cerrar** termina sin cambios. Para rellenar un campo de foto: selecciónelo y elija **Insertar > Imagen desde archivo …**. El diseño coloca además líneas guía verdes en los bordes de sus campos: fotos, textos y objetos propios se ajustan a ellas con **Ajustar a > Líneas guía**, incluso después de mover o eliminar un campo. Las líneas pertenecen al diseño: si un diseño nuevo sustituye la página, desaparecen con él, y **Deshacer** retira juntos el diseño y sus líneas. Las líneas guía propias se mantienen.

### Collage de fotos y cuadrícula {#simple-layouts-photos}

De uno a dieciséis campos de foto: una foto grande, dos una junto a otra o una encima de otra, una grande a la izquierda o a la derecha con dos al lado, tres columnas, una foto grande con una franja o con fotos pequeñas alrededor, un mosaico, un molinillo de cinco campos, una escalera de tres fotos, dos formatos verticales desplazados, tres fotos redondas, cuadrículas de cuatro a dieciséis campos y tres o cuatro Polaroids inclinados. Muchos existen también a sangre. La separación entre los campos es la misma en todas partes.

### Foto y texto {#simple-layouts-phototext}

Una foto con título y texto: foto arriba y texto debajo, foto a la izquierda y texto a la derecha, foto a página completa con un cuadro de título, foto con pie de foto, dos fotos con título, tres fotos con un texto cada una, una foto redonda con texto, una página de revista con dos columnas de texto, una retícula suiza con columna lateral, un retrato con foto redonda, un Polaroid con texto, una foto de galería con mucho espacio en blanco, una franja de fotos, un cuadro de título desplazado sobre la foto y texto entre dos fotos. Además, una foto ancha con dos columnas de texto, dos fotos una al lado de la otra con texto debajo, una foto sangrada a la derecha, tres fotos una debajo de otra, una foto redonda con texto centrado, dos fotos con pie de foto, una foto sangrada abajo, una foto con cita, una foto con lista con viñetas y dos fotos en diagonal con textos.

### Texto {#simple-layouts-text}

Páginas solo con texto: título y subtítulo, título y texto, título con dos o tres columnas, una cita, una lista y un programa con horas (tabulación entre la hora y el punto del programa). Además, páginas asimétricas con columna lateral, letra grande, preguntas y respuestas, tres pasos numerados, dos artículos uno encima de otro, dos listas comparadas y un título abajo con mucho espacio en blanco. Son novedad un título con cuatro columnas, un cartel con fecha y lugar, un inicio de capítulo con inicial grande, una hoja informativa con recuadro, preguntas a la izquierda y respuestas a la derecha, un poema en columna estrecha, un índice, tres apartados con subtítulos, un plan semanal y una hoja de contacto con cuatro campos.

### Con bloque de color {#simple-layouts-color}

Diseños con una superficie en el color principal del documento (con un paquete CI, su color corporativo): banda de color arriba, foto con banda de color abajo, mitad foto y mitad color, superficie de color a la izquierda, una tarjeta de invitación sobre fondo ligeramente teñido, una foto sobre una superficie de color, una cita entre dos fotos, una foto sobre una superficie de color desplazada, una franja de color estrecha, un cuadro de título en el centro de la foto, un marco de color, una esquina de color, un tablero de fotos y superficies de color, tres tarjetas de color, una etiqueta de color y una banda de color sobre la foto. Además, una escalera de superficies de color sobre la foto, una cuadrícula de fotos y color, una columna de color entre dos fotos, un marco de barras de color, tres bandas de color arriba, una superficie oscura con foto, dos fotos sobre una superficie de color, dos superficies de color junto a la foto, una foto pequeña sobre una superficie de color grande, un recuadro de título arriba a la izquierda sobre la foto, una foto entre dos superficies de color, tres fotos sobre una franja de color, una cita sobre color, cuatro franjas de color en el borde y una superficie oscura con dos columnas de texto. Los textos sobre la superficie de color son claros. El color se cambia como en cualquier objeto en la [barra contextual](#simple-context).

### Diseños por ocasión {#simple-layouts-occasions}

Otras categorías preparan una página para un fin concreto: **Folleto**, **Cartel**, **Invitación**, **Tarjeta de felicitación**, **Tarjeta de visita**, **Carta**, **Factura y presupuesto**, **Menú**, **Redes sociales** y **Presentación**. Son disposiciones de marcadores de posición, no plantillas terminadas: casillas de foto, textos de muestra, líneas y superficies de color dentro de la caja tipográfica, con distancia al borde. Cada categoría ofrece de 18 a 31 disposiciones distintas, por ejemplo retícula suiza, título de revista, páginas divididas, marcos de color, Polaroids y fotos redondas, listas de precios, programas con horarios, vale, factura por tiempo dedicado, recordatorio de pago, albarán, menú de gala, diapositivas de equipo y de calendario, tarjetas plegadas, tarjetas con bolsillo para fotos, tarjetas de visita con foto o esquina de color, cartas con campo de logotipo o columna lateral, diapositivas de cifras clave, hitos y paquetes.

- Cada diseño está pensado para determinados formatos, por ejemplo «Tarjeta de visita 85 × 55 mm» o «Diapositiva 16:9 o 4:3»; la información sobre herramientas de la miniatura los indica. Los diseños para la orientación de su página (vertical, horizontal, cuadrada) aparecen primero en cada categoría. En otros formatos se adaptan igualmente.
- **Carta** y **Factura y presupuesto** colocan la dirección según la norma suiza (SN 010130) a la derecha, en la ventana del sobre C5/C6: a 118 mm del borde izquierdo y a 50 mm del borde superior. **Factura con factura QR** añade abajo la parte de pago con el recibo (210 × 105 mm), con beneficiario, moneda e idioma de **Herramientas › Opciones › Global › Factura QR**; los demás campos terminan por encima. En una página más pequeña que A4 vertical falta la parte de pago.
- Los colores y las fuentes siguen el estilo del documento (funciones de color en la pestaña **Marca**) o el paquete de CI.
- Todos los textos están marcados como texto de muestra: [Comprobar antes de imprimir](#simple-print-check) los señala hasta que los cambie.

## Elementos {#simple-elemente}

La pestaña **Elementos** contiene todo lo que necesita para diseñar. Arriba hay un campo de búsqueda y, debajo, las secciones **Formas**, **Líneas**, **Trazos y acentos**, **Ilustraciones**, **Imágenes IA** (véase [Generar imagen con IA](#simple-elemente-ai)), **Iconos**, **Insignias y pegatinas**, **Marcos y cuadrículas**, **Tablas**, **Gráficos**, **Fondos**, **Mockups** y **Más**. Cada sección muestra los elementos más importantes; **Ver todo ›** abre la sección completa y **‹ Elementos** vuelve a la vista general.

Si hace clic en un elemento, se coloca en el centro de la página visible; si lo arrastra, se coloca donde lo suelte. Los colores se adaptan al documento: si hay un paquete de CI vinculado, TANGENTA usa su color principal. Después, cambie el color en la [barra contextual](#simple-context).

**Favoritos y usados recientemente:** la estrella que aparece arriba a la derecha de una miniatura al pasar el ratón por encima añade el elemento a **Favoritos**; los favoritos aparecen arriba del todo en la pestaña. Debajo, **Usados recientemente** muestra los elementos que ha insertado últimamente.

**Buscar:** escriba en el campo **Buscar formas, iconos, pegatinas …**. Los resultados aparecen ordenados por tipo, los mejores primero. Se busca en los nombres en el idioma de la interfaz y en inglés, también sin tildes: «flecha», «corazón», «rebajas» o «phone». En una sección abierta, el campo **Buscar en «…»** busca solo en ella. Si la búsqueda no encuentra nada, la pestaña propone **Generar imagen con IA: «…»**: un clic abre el cuadro de diálogo con el término de búsqueda como descripción (véase [Generar imagen con IA](#simple-elemente-ai)).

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
| **Líneas dibujadas a mano** | subrayados de pincel, líneas finas, trazos de lápiz y de tiza, líneas de rizos, trazos ascendentes, trazos escalonados, trazos curvos, separadores y líneas decorativas (también con un rizo en el centro) |

Las líneas dibujadas a mano son las mismas que en [Trazos y acentos](#simple-elemente-strokes); la vista general de las líneas muestra cuatro de ellas en la segunda fila.

Si hay una línea seleccionada, la [barra contextual](#simple-context) muestra, junto a **Color** y **Grosor**, los botones **Tipo de trazo** (continua, discontinua, de puntos) y **Extremos de línea**. Este último ofrece arriba la elección rápida (sin flecha, flecha al final, al inicio, en ambos extremos) y, debajo, todos los extremos de línea por separado para **Inicio** y **Final**: flechas abiertas y rellenas, círculo, anillo, cuadrado, rombo (relleno y vacío), barra transversal y punto. Esto vale para cualquier línea, también para una que haya dibujado usted.

### Trazos y acentos {#simple-elemente-strokes}

Unos 135 trazos que parecen hechos a mano: **Subrayados** (entre ellos líneas finas, líneas de rizos, trazos ascendentes y trazos escalonados), **Pinceladas y trazos curvos**, **Separadores y líneas decorativas**, **Flechas dibujadas a mano**, **Círculos y marcas** (rodeado, marca de verificación, signo de exclamación, chispas) y **Llaves y marcos**. Además, las pinceladas con trazo artístico: Pincelada, Subrayado, Trazo curvo, Rodeado, Rotulador y Onda de pincel.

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

### Generar imagen con IA {#simple-elemente-ai}

Si no encuentra ninguna foto ni ilustración adecuada, una IA pinta una imagen según su descripción: una foto, una ilustración, una acuarela o un gráfico plano.

Así se abre el cuadro de diálogo **Generar imagen con IA**:

| Dónde | Qué |
|---|---|
| Pestaña **Elementos**, sección **Imágenes IA** (después de las ilustraciones) | el botón grande **Generar imagen con IA …**; los dos ejemplos de debajo abren el cuadro de diálogo con esa frase |
| Búsqueda en la pestaña **Elementos** o [Búsqueda de imágenes](#simple-bildersuche) sin resultados | **Generar imagen con IA: «…»** con el término de búsqueda como descripción |
| Pestaña [IA](#simple-ki) | **Generar imagen con IA** |
| [Barra contextual](#simple-context) de un marco de foto vacío | **Imagen IA …**: la imagen se crea directamente con la relación de aspecto del marco |

1. Describa lo que debe mostrar la imagen, por ejemplo «lago de montaña con panorama alpino en otoño». Puede escribir en español.
2. Haga clic en un **Estilo**: **Foto**, **Ilustración**, **Acuarela**, **Plano**, **3D**, **Dibujo**, **Óleo** o **Cómic**.
3. La **Relación de aspecto** ya viene elegida de forma adecuada: como el marco de foto seleccionado, como la imagen seleccionada o, si no, como la página. En **Variantes** elija 1, 2, 3 o 4 imágenes.
4. Haga clic en **Generar imágenes** y después en la mejor variante.
5. **Insertar** la coloca en el centro de la página (con la relación de aspecto de la página, a página completa), **Colocar en el marco** en el marco de foto seleccionado y **Sustituir imagen** en lugar de la imagen seleccionada. Es un paso de deshacer.

Encima del botón se indica a qué proveedor se envía su descripción; el proveedor factura según el consumo, y cada variante es una imagen propia. Para ello hace falta una cuenta de IA de OpenAI o Google Gemini con clave de API; si falta, **Configurar IA …** lleva a las opciones.

> **Para imprimir:** Una imagen de la IA tiene entre unos 1000 y 1500 píxeles; en un folleto A4, unos 125 ppp. Deje marcada la casilla **Después, aumentar la resolución para imprimir**: tras insertarla se abre [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale) con la imagen nueva, que aumenta la resolución a 300 ppp en su equipo y sin coste.

Después, el origen y la descripción aparecen en el nombre de la imagen (pestaña **Capas**), y la descripción también como texto alternativo. Todos los ajustes en detalle: [Generar imagen con IA](08-bitmaps.md#dlg-ai-generate).

### Iconos {#simple-elemente-icons}

Más de 5000 iconos de la colección libre **Tabler Icons** (licencia MIT): teléfono, correo, ubicación, reloj, calendario, persona, casa, coche, corazón, flechas y muchos más. En **Ver todo ›**, elija arriba **Contorno** (líneas) o **Relleno** y, en **Todas las categorías**, una categoría.

Un icono llega a la página como curvas vectoriales, en el color de texto del documento o en el color del CI. Si amplía un icono de contorno, el grosor del trazo crece con él y el icono conserva su aspecto.

> **Consejo:** Busque lo que muestra el icono, no su finalidad: «teléfono» en lugar de «contacto», «ubicación» o «mapa» para una dirección.

### Insignias y pegatinas {#simple-elemente-stickers}

Unos 90 elementos llamativos ya preparados para carteles y folletos, ordenados en grupos: **Sellos y calidad** («Nuevo», «Garantía», «Comprobado», «Premium», «Bio»), **Cintas y esquinas** (cinta con muesca, cinta curvada, banderín, marcapáginas), **Etiquetas y colgantes** (etiqueta de precio, etiqueta de regalo, identificador con nombre, entrada), **Avisos y señales**, **Sellos de tinta** («Pagado», «Hecho», «Original», «Muestra», «Borrador»), **Precios y promociones** («Rebajas», «−30 %», «2 por 1», «Black Week», «Envío gratis»), **Bocadillos y redes sociales** («¡Hola!», «Me gusta», «En directo», «Suscribirse»), **Ocasiones y temporadas** (aniversario de 10, 25 y 50 años, Año Nuevo, Pascua, otoño, invierno, Navidad, «Recién inaugurado») y **Valoración y distinciones** (5 estrellas, medallas del 1.º al 3.er puesto, copa, «Ganador», «Ganador de la prueba»).

Una pegatina es un grupo de formas y texto. El texto se cambia con un doble clic, y el color, en la barra contextual. Los textos aparecen en el idioma de la interfaz.

### Marcos y cuadrículas {#simple-elemente-frames}

Los **marcos de foto** son marcos vacíos para una foto, unos 340 en once grupos:

| Grupo | Marcos |
|---|---|
| **Formas básicas** | círculo, cuadrado, redondeado, óvalo, arco, hexágono, estrella, corazón, triángulo, rombo, cápsula, gota, nube, bocadillo, sello, escudo, entrada; además squircle, formas suaves, arco y doble arco con borde, banderín, oblicuo, onda arriba, guijarro y judía … |
| **Película y foto** | Polaroid, foto instantánea horizontal y apilada, tira de película, negativo, diapositiva, tira de fotomatón, copia con borde blanco, esquinas de foto, sello de correos, hoja de contactos, paspartú, marco de madera, tarjeta de identificación, foto en una pinza |
| **Dispositivos** | móvil (también en horizontal y con botón), tableta, portátil, pantalla, pantalla con marco inferior, reloj, ventana del navegador, televisor: la pantalla es el marco, consola portátil, cámara digital, tableta con teclado, pantalla sobre trípode |
| **Papel** | papel rasgado, tira de papel, foto con cinta adhesiva, esquina ondulada, esquina doblada, nota con chincheta, pila de papeles, borde de papel de barba, papel con borde ondulado y en zigzag, foto con chincheta, foto en un sobre |
| **Flores**, **Manchas de pintura** | flores, trébol, cuadrifolio; formas orgánicas con una mancha de color detrás en el color principal o secundario |
| **Retro** | marcos decorativos ovalados y con arcos, art déco, marco doble, cartela, arco de ventana, corona de puntos, etiqueta vintage, rayos, borde ondulado, arcoíris, rayas, tablero de ajedrez, televisor, cámara y casete |
| **Fiestas y ocasiones** | bola de Navidad, estrella de puntas, corazón con borde, doble corazón, huevo de Pascua, etiqueta de regalo, corona, globo, guirnalda de banderines, árbol de Navidad, lazo |
| **Collages** | varios marcos de foto en una forma: divididos en diagonal, círculos, panal, hilera de arcos, mezcla de formas, triángulos, revista y escalera |
| **Letras**, **Números** | de la A a la Z y del 0 al 9 en una fuente gruesa: la foto rellena el carácter |

Los ornamentos, las manchas de color y los colores de los dispositivos forman parte del marco: selecciónelo y cambie el color en la barra contextual. Un marco vacío muestra «Arrastre una foto aquí».

Las **cuadrículas y collages** dividen la página en 2 a 25 casillas, unas 165 disposiciones ordenadas por número de casillas: cuadrículas regulares, una casilla grande con otras pequeñas al lado, mosaicos y molinetes, por ejemplo «Cuadrícula: 2 × 2» o «Cuadrícula: 5 casillas, variante 3». La cuadrícula llena la página dentro de los márgenes, con una pequeña separación entre las casillas. Cada casilla es un marco de foto. Las páginas completas con texto e imagen están en [Plantillas](#simple-vorlagen).

Así se coloca una foto en el marco:

- Arrastre una foto de la pestaña **Fotos**, del Explorador de archivos o del escritorio sobre el marco.
- O seleccione el marco y haga clic después en una foto de la pestaña **Fotos**.

La foto llena el marco y queda centrada. Un doble clic en el marco selecciona la foto que contiene: ahora puede moverla o ampliarla hasta que se vea el encuadre adecuado. Técnicamente, el marco es un [SuperClip](07-effekte.md#superclip).

### Tablas {#simple-elemente-tables}

Casi 60 tablas ya diseñadas, ordenadas por finalidad. Cada una tiene un encabezado de color, muchas además franjas, etiquetas de color, celdas combinadas en varias filas o columnas, un encabezado en dos niveles o una fila de totales resaltada. Sustituya sin más los textos de ejemplo por los suyos.

| Grupo | Tablas |
|---|---|
| **Para empezar** | tablas vacías en seis estilos: Encabezado y líneas, Bandas, Sencilla, Título y encabezado, Redondeada, Con borde |
| **Seguimiento** | Inventario (con imágenes), Lista de contactos, Clientes potenciales, Pedidos, Lista de socios |
| **Cálculo** | Presupuesto, Tabla de costes, Partidas de la factura (con IVA), Plan de ahorro, Liquidación de gastos, Presupuesto con descuento, Informe trimestral, Presupuesto anual, Caja de la asociación, Inventario con valor, Cifras clave con año anterior, Libro de viaje, Cuotas de socios, Registro de tiempo, Hoja de horas, Nómina, Comparación objetivo-real |
| **Tareas** | Seguimiento de tareas, Lista de comprobación, Plan de proyecto, Planificar un evento |
| **Planificación** | Plan semanal, Plan del día, Horario, Menú semanal, Cuadrante de turnos, Calendario mensual, Plan de turnos con bloques, Calendario con barras, Programa del congreso, Horario con clases dobles |
| **Educación** | Lista de asistencia, Lista de notas, Deberes, Boletín con promedio |
| **Precios** | Lista de precios, Comparar planes, Carta de bebidas, Paquetes, Lista de precios con grupos, Comparación con marcas de verificación |
| **Con estilo** | Clasificación, Valores nutricionales, Costes del proyecto por fase, Tarjetas de cifras clave, Ocupación (escala de colores), Noche de juegos |

- **Cambiar el texto:** doble clic en una celda y escriba, como en cualquier [tabla](03-werkzeuge.md#tool-table).
- **Celdas combinadas:** Informe trimestral, Hoja de horas y Comparación objetivo-real tienen un encabezado en dos niveles; Presupuesto anual, Boletín y Costes del proyecto agrupan filas; Horario, Plan de turnos y Calendario muestran clases dobles, turnos y barras como una sola celda. Otras celdas las combina como en cualquier [tabla](03-werkzeuge.md#tool-table) con **Combinar celdas** en el menú **Tabla**.
- **Los totales se calculan solos:** Presupuesto, Tabla de costes, Líneas de factura, Presupuesto con descuento (descuento, IVA 8,1 % y total), Informe trimestral, Inventario, Cifras clave, Registro de tiempo, Nómina, Clasificación, Plan de ahorro, Hoja de gastos y Lista de notas contienen fórmulas como `=SUMME(B3:B7)` o `=MITTELWERT(B3:D3)` (los nombres alemanes de SUMA y PROMEDIO). Si cambia un número, el total es correcto al instante. Los importes aparecen como moneda, por ejemplo «CHF 2’000.00». Los números y la moneda siguen la configuración regional de Windows, no el idioma de la interfaz: con la región Alemania, el mismo importe se lee «2.000,00 €». La moneda es el euro o el dólar estadounidense donde la región los usa; en los demás casos, el franco suizo.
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

Una galería de plantillas en seis grupos. Cada plantilla es un gráfico real con datos de ejemplo adecuados:

| Grupo | Plantillas |
|---|---|
| **Columnas y barras** | Columnas, Barras, Columnas agrupadas, Barras agrupadas, Columnas apiladas, Barras apiladas, Columnas 100 %, Barras 100 % |
| **Líneas** | Líneas, Línea con puntos, Varias líneas, Líneas suavizadas |
| **Circular y anillo** | Circular, Anillo, Medio anillo, Semicírculo |
| **Áreas** | Áreas, Áreas apiladas, Área suavizada |
| **Progreso** | Progreso, Barra de progreso, Indicador |
| **3D** | 31 plantillas: Columnas 3D (simples, agrupadas, apiladas, 100 %), Cilindros (simples, agrupados, apilados), Conos y pirámides (simples, apilados), Barras 3D (simples, agrupadas, apiladas, 100 %), Barras como cilindros, conos o pirámides, Circular 3D (también con sectores separados y resaltado), Anillo 3D (también con sectores separados), Semianillo 3D, Semicírculo 3D, Áreas 3D (una detrás de otra, apiladas, 100 %, suavizadas), Líneas 3D (también suavizadas) |

- Un clic inserta el gráfico en el centro de la página visible; si lo arrastra, se coloca donde lo suelte.
- **Añadir datos** (arriba en **Ver todo ›**) abre [Datos del gráfico](04-objekte.md#dlg-chart): elija el tipo y escriba sus propios números o péguelos desde Excel y Calc.
- Los números de un gráfico insertado se cambian con **Editar datos …** en la barra contextual o con un doble clic en el gráfico.
- **100 %** muestra las proporciones de cada categoría: cada columna llega hasta el 100 %. **Medio anillo**, **Semicírculo** e **Indicador** dibujan solo la mitad del círculo, de izquierda a derecha pasando por arriba.
- **3D** muestra columnas y barras como cuerpos delante de un suelo y una pared trasera, el gráfico circular y el anillo inclinados con una pared lateral, áreas y líneas como cintas una detrás de otra. Las etiquetas permanecen planas y bien legibles. Cualquier gráfico (salvo el progreso) también puede mostrarse en 3D después con **3D** en la barra contextual: allí elige además la forma del cuerpo (prisma, cilindro, cono, pirámide), la inclinación y, en circular y anillo, **Separar piezas**.

Todo lo demás se explica en [Gráficos](04-objekte.md#charts) y [Datos del gráfico](04-objekte.md#dlg-chart).

### Fondos {#simple-elemente-backgrounds}

Un clic coloca un fondo en la página actual: **Colores** (primero los colores del documento o del CI, después 66 tonos básicos claros, medios y oscuros), **Degradados** (entre ellos «Degradado en el color principal» y «Degradado color principal y secundario», además de más de 70 degradados y halos de luz combinados) y 36 **Patrones** como puntos, rayas, cuadros, rombos y ondas: unos suaves en el color principal del documento, otros en mundos de color fijos como Arena, Salvia, Cielo, Rosado, Noche o Tiza.

- El fondo cubre toda la página, incluido el sangrado.
- Queda al fondo de todo, en la capa «Fondo», y está bloqueado. Así no lo moverá por descuido al hacer clic en la página.
- Otro fondo sustituye al anterior. La miniatura del fondo actual aparece marcada mientras no lo haya modificado.
- **Quitar fondo** (primera entrada) lo vuelve a quitar.

**Ajustar el fondo:** haga clic en un lugar de la página donde solo haya fondo. Entonces queda seleccionado: lo indica un marco de color alrededor de la página. Sigue bloqueado: las teclas de flecha no lo mueven, y arrastrar dibuja como siempre un marco de selección. La [barra contextual](#simple-context) muestra ahora el grupo **Fondo**:

| Botón | Efecto |
|---|---|
| **Color** | en un color: el color del fondo; en **Degradados** también un degradado |
| **Color 1**, **Color 2**, **Dirección** | en un degradado: sus dos colores y la dirección (**Desde arriba**, **Diagonal**, **Desde la izquierda**, **Radial**); en **Degradados** otro degradado |
| **Motivo**, **Base**, **Tamaño** | en un motivo: el color del motivo, el color de base detrás de él y el tamaño de la baldosa |
| **Transparencia** | como en otros objetos, 0 % = opaco |
| **Cambiar …** | abre **Elementos › Fondos**; un clic en una miniatura lo sustituye, y sigue seleccionado |
| **Separar** | lo convierte en un objeto normal en el mismo lugar, abajo del todo en la página. Después se puede mover, escalar y girar |
| **Quitar** | lo elimina (también con `Supr`) |

Cada cambio es un paso de deshacer. `Esc` o un clic en otro objeto anula la selección. El [menú contextual](#simple-contextmenu) de un lugar vacío ofrece además **Editar fondo** y **Quitar fondo**. Recolorear mediante la [Marca](#simple-marke-styles) sigue funcionando.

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
- Si hay un mockup seleccionado, un clic en otra foto solo cambia la foto; lo que muestra se mantiene. Si el mockup está solo en su página, la página adopta las proporciones de la nueva foto (mismo lado largo); si no, la nueva foto cabe en el área de la anterior.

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

En «Avanzado», **Insertar > Mockup …** abre el mismo catálogo como cuadro de diálogo: arriba, el grupo y un campo de búsqueda; debajo, las fotos. En **El mockup muestra:** elija una página o los objetos seleccionados; con **En una página nueva después de la actual (con el tamaño de la foto)** decide si el mockup recibe una página propia o se coloca en el centro de la página actual. Un doble clic en una foto la inserta enseguida.

En la barra de propiedades de un mockup están los mismos ajustes que en la barra contextual de «Sencillo»: qué página muestra cada zona, **Rellenar** o **Mostrar entero**, **Cambiar foto …** y **Convertir en imagen**. Como cualquier objeto, un mockup se puede mover, escalar, girar y dotar de transparencia o de sombra.

### Más {#simple-elemente-more}

Los cuatro elementos aparecen como miniaturas con una vista previa real y su nombre debajo. Un clic actúa así:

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

### Combinaciones de fuentes {#simple-text-combos}

En **Combinaciones de fuentes** hay unas 100 composiciones de texto ya preparadas. Cada una es un grupo de textos en dos o tres fuentes combinadas, a veces con una línea, un marco, una etiqueta o una franja de color. Están ordenadas por secciones; cada sección muestra cuatro composiciones, **Ver todo ›** muestra la sección completa y **‹ Todas las combinaciones** vuelve atrás.

| Sección | Ejemplos |
|---|---|
| **Títulos y subtítulos** | Titular con subtítulo, Título con barra, etiqueta o resaltado, Capítulo, número grande |
| **Rebajas y descuentos** | Rebajas por triplicado, Porcentaje grande, Botón rebajas, Cinta de rebajas, Black Week, Liquidación, Etiqueta de descuento |
| **Precios y promociones** | Precio, Etiqueta de precio, Precio en círculo, 2 por 1, Nueva colección, Envío gratis, Vale |
| **Ocasiones y eventos** | Fiesta de verano, Festival, Inauguración, Concierto, Mercado semanal, Fiesta en la piscina, Noche de juegos, Lectura |
| **Invitaciones y Save the Date** | Invitación, Estás invitado, Save the Date con marco o con fecha, cena, cumpleaños, Boda |
| **Citas y avisos** | Cita, Cita enmarcada, Frase, ¿Sabía que…?, Dato en cifras, Aviso importante, Nota a mano |
| **Cartas y menús** | Menú del día, Carta de cafés, Platos con precio, Menú de mediodía, Brunch, Happy Hour, Pizza, Postres |
| **Horarios e información** | Horario (también como tabla), Abierto, Cerrado por vacaciones, Contacto, Dirección, Reserva, Wi-Fi, Buscamos personal |
| **Etiquetas** | Casero, Etiqueta de tarro, Sello natural, Hecho a mano, Nuevo, Etiqueta artesanal, Limitado, Etiqueta de regalo, Vegano |
| **Saludos y festividades** | Bienvenidos, Gracias, Feliz Navidad, Feliz Año Nuevo |

Todos los textos son textos de muestra: mientras no cambie uno, [Comprobar antes de imprimir](#simple-print-check) lo señala.

- **Hacer clic** inserta la composición en el centro de la página, como máximo con tres quintos de la anchura de la página. **Arrastrar** la coloca donde suelte el botón del ratón. Ambas acciones son un paso de deshacer.
- **Cambiar el texto:** haga doble clic en un texto del grupo y escriba el suyo.
- **Colores:** las composiciones llegan con los colores del documento (paquete de CI o [paleta de colores](#simple-marke-styles)); después, cámbielos con **Cambiar colores** en la barra contextual.
- **Fuentes:** de fábrica, cada composición usa fuentes libres que vienen con TANGENTA. Si el documento tiene un paquete de CI o un [branding](#simple-marke-brandings), encima aparece el interruptor **Con las fuentes del CI** o **Con las fuentes del documento**: activado, los títulos llegan con la fuente de títulos y los demás textos con la fuente de texto. Si el CI no permite fuentes ajenas, el interruptor está siempre activado.

Si en su equipo falta alguna de las fuentes previstas, TANGENTA usa una similar que esté instalada. Con **Herramientas > Instalar fuentes** puede instalar después las fuentes incluidas.

## Fotos {#simple-fotos}

La pestaña **Fotos** es para sus propias imágenes:

- **Insertar imagen …** elige un archivo de imagen de su equipo. Si hay un marco de foto seleccionado, la imagen va a ese marco; si no hay nada seleccionado y la página tiene exactamente un marco de foto vacío, va allí.
- Arrastre imágenes desde el Explorador de archivos al campo **Arrastre sus imágenes aquí o directamente a la página**, o directamente a la página o a un marco de foto.
- **Imágenes del documento** muestra las imágenes que ya están en el documento (primero las de la página actual). Un clic vuelve a insertar una imagen; si la arrastra, la coloca en ese lugar o en un marco de foto. Si hay un marco de foto seleccionado, la imagen entra en el marco.
- **Buscar imágenes en Internet ›** abre la pestaña [Búsqueda de imágenes](#simple-bildersuche).

## Búsqueda de imágenes {#simple-bildersuche}

La pestaña **Búsqueda de imágenes** contiene toda la [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search): fotos e iconos libres de Wikimedia Commons, Openverse y otros archivos, con autor y licencia.

1. Escriba en el campo de búsqueda lo que debe aparecer en la foto, por ejemplo «girasol», y haga clic en **Buscar**.
2. Haga clic en una foto: se coloca en el centro de la página. O arrástrela al lugar deseado o sobre un marco de foto.
3. Si hay un marco de foto seleccionado, la foto en la que hace clic entra en el marco. Un doble clic muestra la foto en grande.

Si la búsqueda no encuentra nada, debajo del aviso aparece **Generar imagen con IA: «…»**: la IA pinta lo que busca (véase [Generar imagen con IA](#simple-elemente-ai)).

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

Sin paquete de CI, la pestaña empieza con la tarjeta **Estilo actual** (véase abajo). Debajo figuran los colores **usados en el documento**: un clic en un color abre la selección de color, y el color elegido lo sustituye en todo el documento, en todas las páginas, en un solo paso de deshacer (como [Cambiar el color en todas partes](#simple-color-replace)). Siguen los brandings y, abajo del todo, la fila **Vincular paquete de CI …** (véase [Vincular un documento a un CI](17-ci-projekte.md#dlg-ci-link)). Con paquete de CI, su tarjeta está arriba y la tarjeta **Estilo actual**, debajo.

### Estilo del documento {#simple-marke-styles}

La tarjeta **Estilo actual** muestra de un vistazo lo que rige en el documento: arriba el nombre del branding (o **Estilo propio**, con **(modificado)** si después ha cambiado un color o una fuente), debajo las cinco funciones de color y la fuente de títulos y de texto, y abajo una pequeña vista previa. Con la tarjeta cambia los colores y las fuentes de todo el documento de una vez: todas las páginas, un clic, un paso de deshacer. Así adapta una plantilla en segundos a los colores de su asociación o de su empresa, también sin paquete de CI.

El estilo es un estado del documento y se guarda con él, aunque el documento aún esté vacío: si elige un branding, un color o una fuente, los elementos, diseños y textos nuevos salen enseguida con ese estilo. Los documentos antiguos sin estilo guardado muestran los colores y las fuentes que TANGENTA encuentra en sus objetos.

#### Funciones de color {#simple-marke-roles}

El estilo tiene cinco funciones de color, como campos redondos con el nombre debajo (el valor del color figura en la información sobre herramientas):

| Función | Debajo del campo | Qué incluye |
|---|---|---|
| **Color principal** | Princ. | el color vivo con más superficie, por ejemplo una franja de color o el título |
| **Color secundario** | Secund. | el siguiente color vivo |
| **Acento** | Acento | el color restante más intenso, a menudo pequeños detalles llamativos |
| **Fondo** | Fondo | el color de fondo de las páginas o el [fondo](#simple-elemente-backgrounds) |
| **Texto** | Texto | el color de la mayor parte del texto |

Un clic en un campo abre la selección de color (con **Más colores …**); el color nuevo sustituye esa función en todo el documento. Los tonos más claros y más oscuros del mismo color cambian con él: un tono suave del color principal se convierte en un tono suave del nuevo. Aunque en el documento no haya objetos con esa función, el color rige de inmediato: en el fondo establece el color de fondo de las páginas, en las demás funciones los elementos, diseños y textos nuevos llevan ese color. Un documento sin estilo muestra para las funciones que faltan un color base discreto.

#### Fuentes del documento {#simple-marke-fonts}

Debajo de las funciones de color están la **fuente de títulos** (la fuente más grande del documento) y la **fuente de texto** (la que tiene más caracteres), cada una escrita con su propia fuente; sin texto en el documento rige la fuente guardada del estilo. Un clic abre una lista con un campo de búsqueda; la fuente elegida se aplica a todos los títulos o a todo el resto del texto, los estilos de párrafo cambian con ella, en un solo paso de deshacer. Cuentan como títulos los textos claramente más grandes que el texto corrido (al menos una cuarta parte), los párrafos con un estilo de título y los textos «Título» y «Subtítulo» de la pestaña Texto.

#### Brandings {#simple-marke-brandings}

Un **branding** es un conjunto de colores y fuentes: una paleta de cinco colores, uno para cada función, y un par de fuentes formado por la fuente de títulos y la de texto. Hay unos 100 brandings, ordenados por categorías: **Profesional**, **Moderno**, **Elegante**, **Folleto**, **Cálido**, **Frío**, **Naturaleza**, **Juguetón**, **Primavera**, **Verano**, **Otoño**, **Invierno**, **Retro** y **Festivo**. Cada categoría muestra una fila de tres ejemplos; **Mostrar todo ›** muestra la categoría completa, **‹ Todos los brandings** vuelve atrás. Las miniaturas muestran una página pequeña con los colores del branding y un título en la fuente de títulos.

Si deja el ratón un momento sobre un branding, junto a la tira de páginas aparece una página de muestra grande: título y subtítulo en la fuente de títulos, un párrafo en la fuente de texto, las superficies de color en el color principal, secundario y de acento, el color de fondo como página y un campo de foto como marcador de posición. Así ve con exactitud los colores y las fuentes sin cambiar nada. La vista previa desaparece en cuanto el ratón sale de la miniatura.

Un clic aplica el branding a todo el documento, en un solo paso de deshacer. Los colores recolorean el documento: superficies, degradados, motivos, contornos, texto, sombras de bloque, tablas y gráficos, además de los estilos de párrafo, la [paleta del documento](05-fuellung-kontur.md) y el color de fondo de las páginas. Si el documento aún no tiene fondo y el fondo de la paleta no es blanco, las páginas lo reciben como color de fondo, para que, por ejemplo, el texto claro de una paleta oscura siga siendo legible. Si, en cambio, el fondo es oscuro o de un color intenso (por ejemplo, un cartel rojo con texto blanco) y la paleta es clara, lo claro y lo oscuro se quedan como están: el fondo toma el color principal de la paleta (o su color de texto oscuro), el texto su fondo claro. Las fuentes: todos los títulos llevan la fuente de títulos, el resto del texto la fuente de texto. Qué es un título lo decide el tamaño de letra en cada página por separado: una carta con largas listas de precios en letra pequeña no convierte en título el texto corrido de un folleto en otra página.

El texto sigue siendo legible: si tras el cambio de colores un texto apenas se distingue de su fondo (por ejemplo, un título en un color secundario claro sobre papel blanco), conserva su tono y se vuelve más oscuro o más claro hasta leerse bien; el texto neutro toma el color de texto o de fondo de la paleta. En un degradado cuenta el color en el lugar del texto. El texto claro sigue claro y el oscuro sigue oscuro; solo cambia de lado si en el suyo no basta ni siquiera el blanco o el negro y el otro lado se lee claramente mejor. Si no, se mantiene, igual que el texto sobre fotos y los colores corporativos de una CI. Por lo demás, **Comprobar antes de imprimir …** no avisa de contraste débil después de un branding.

El branding elegido cuenta después como estilo del documento y se guarda con él: las formas, pegatinas, diseños, textos y combinaciones de fuentes nuevos llevan sus colores y fuentes. El branding elegido aparece enmarcado mientras no lo haya modificado. Una miniatura en gris necesita una fuente que falta en su equipo; su información emergente y el aviso de arriba llevan a **Instalar fuentes …**.

#### Qué se mantiene {#simple-marke-keep}

Los objetos y las capas bloqueados conservan sus colores y fuentes (el fondo bloqueado de la capa «Fondo» sí cambia de color), igual que las fotos y los mockups. Los colores vinculados a un color corporativo del CI siguen unidos al CI.

Con paquete de CI aparece primero el **CI** como branding (colores corporativos y fuentes del CI). Si el CI no permite colores ni fuentes ajenos, solo está este; si permite solo uno de los dos, los brandings cambian únicamente la parte permitida.

### Colores de las fotos {#simple-photo-colors}

Si el documento tiene fotos, la sección **Colores de las fotos** muestra sus colores principales (primero los de las fotos de la página actual). Un clic en un color colorea el objeto seleccionado. **Aplicar como paleta de colores** crea con ellos una paleta: los colores más intensos pasan a ser el color principal y el secundario, el más claro (aclarado) el fondo y el más oscuro el color del texto. Los mismos colores de las fotos aparecen en la selección de color de la barra contextual, en **Colores de fotos**. Los colores de una sola foto se aplican con el botón derecho del ratón sobre la foto: **Usar los colores de la foto**.

### Cambiar el color en todas partes {#simple-color-replace}

Sustituir un color del documento por otro en todas las páginas:

1. En la pestaña **Marca**, haga clic en **Cambiar el color en todas partes …**.
2. En **¿Qué color sustituir?**, elija un color del documento.
3. Elija el color nuevo.

Se sustituye exactamente ese color, en todos los lugares donde aparece: rellenos, pasos de degradado, patrones, contornos, texto, efectos y estilos. La opacidad se mantiene. Los objetos bloqueados y las fotos se quedan como están. Todo junto es un paso de deshacer.

Desde la barra contextual es más rápido: con un objeto seleccionado, abra la selección de color, active abajo **Cambiar en todas partes** y haga clic en el color nuevo. Así no solo el objeto recibe el color nuevo, sino todos los lugares del documento que tenían el color anterior.

Si hay objetos que llevan el color como color corporativo vinculado del CI, TANGENTA pregunta en la ventana **Cambiar el color en todas partes**: esos objetos siguen unidos al CI y conservan su color; **Cambiar el resto** sustituye el color en todos los demás lugares.

## IA {#simple-ki}

La pestaña **IA** reúne las funciones de IA en botones grandes. Un botón aparece atenuado mientras no haya nada adecuado seleccionado; su información sobre herramientas indica el motivo.

| Botón | Efecto | Requiere |
|---|---|---|
| **Generar imagen con IA** | una imagen nueva según su descripción, de 1 a 4 variantes (véase [Generar imagen con IA](#simple-elemente-ai)) | cuenta de IA con modelo de imagen |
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

## Búsqueda de comandos {#simple-command-search}

La **Búsqueda de comandos** encuentra cualquier comando de TANGENTA, también los que faltan en los menús cortos de «Sencillo», y además los apartados adecuados de la ayuda. Así puede usar, por ejemplo, «Adaptar texto a trayecto», «Combinar correspondencia» o «Imposición» sin cambiar a «Avanzado».

Así se abre:

- pulse `/` (solo en «Sencillo», no mientras escribe en un texto o en un campo),
- pulse `Ctrl+F` (en todas las perspectivas excepto «Adobe® InDesign®»: allí `Ctrl+F` busca texto, como de costumbre),
- haga clic en **Buscar** en la [barra superior](#simple-topbar) o
- elija **Ayuda > Búsqueda de comandos …**.

Escriba lo que desea hacer, por ejemplo «curvas», «sangrado» o «insertar página». Los resultados aparecen ya mientras escribe, también sin tildes («pagina» encuentra «página») y con palabras en inglés («export»).

| Parte de la lista | Significado |
|---|---|
| **Comandos** | el nombre del comando, debajo su menú (por ejemplo **Mapas de bits**) y a la derecha el atajo de teclado; los interruptores muestran **activado** o **desactivado** |
| comandos en gris | no están disponibles en ese momento; debajo se indica el motivo, por ejemplo «Seleccione primero una imagen.» |
| **Ayuda** | apartados de la ayuda; un clic abre la ayuda en ese lugar |
| **Buscar en toda la ayuda: «…»** | abre la ayuda con todas las páginas que contienen estas palabras |

Sin término de búsqueda, la lista muestra **Usados recientemente** y **Sugerencias** acordes con la selección; con una imagen, por ejemplo, **Aumentar resolución con IA …**.

Con `↑` y `↓` elige un resultado, `Enter` lo ejecuta y `Esc` cierra la búsqueda; un clic en un resultado equivale a `Enter`. El comando actúa exactamente igual que desde el menú, con su propio paso de deshacer. En «Avanzado» también existe la Búsqueda de comandos (`Ctrl+F`, **Ayuda > Búsqueda de comandos …**).

## La barra contextual {#simple-context}

La barra contextual de arriba solo muestra lo imprescindible para lo que ha seleccionado. Es la barra de propiedades de «Avanzado» en una forma reducida y con botones grandes.

| Selección | Botones |
|---|---|
| nada | **Formato de página** (con **Tamaño personalizado**), anchura y altura, **Vertical** y **Horizontal**, **Fondo** (color de las páginas), **Sangrado:** |
| texto | **Fuente**, **Más pequeño**, tamaño de fuente, **Más grande**, **Color**, **Negrita**, **Cursiva**, **Alineación** (a la izquierda, centrado, a la derecha, justificado), **Subrayado**, **Tachado**, **Mayúsculas y minúsculas**, **Lista**, **Espaciado**, **Efectos**, **Transparencia**; véase [Dar formato al texto](#simple-context-text) y [Efectos de texto](#simple-text-effects) |
| forma, grupo, marco de foto | **Relleno**, **Contorno** (grosor y color, **Sin contorno**), **Esquinas** (en rectángulos), **Transparencia**, **Reflejar**; en un marco de foto vacío, primero **Imagen IA …** (véase [Generar imagen con IA](#simple-elemente-ai)) |
| ilustración de varios colores | **Cambiar colores** en lugar de **Relleno**; véase [Cambiar colores](#simple-graphics-colors); además **Contorno**, **Transparencia** y **Reflejar** |
| línea | **Color**, **Grosor**, **Tipo de trazo**, **Extremos de línea** (también **Inicio** y **Final** por separado; véase [Líneas](#simple-elemente-lines)), **Transparencia**, **Reflejar** |
| imagen | las herramientas de imagen; véase [Editar imágenes](#simple-image); además **Borde**, **Transparencia** y **Reflejar** |
| gráfico | **Tipo**, **Editar datos …**, **Colores**, **Leyenda**, Mostrar valores, Apilado, **3D**, **Transparencia** |
| tabla | **Estilo**, **Color**, **Líneas**, **Transparencia**; véase [Tablas](#simple-elemente-tables) |
| fondo de la página | **Color** o **Color 1**, **Color 2** y **Dirección** o **Motivo**, **Base** y **Tamaño**, además de **Transparencia**, **Cambiar …**, **Separar** y **Quitar**; véase [Fondos](#simple-elemente-backgrounds) |

Con cualquier selección (salvo el fondo) se añaden: **Posición** (hacia delante y hacia atrás, alinear con la página; véase [Posición](#simple-position)), **Copiar formato** (véase [Copiar formato](#simple-format-painter)), **Duplicar** (`Ctrl+D`), **Eliminar** (`Del`), **Bloquear** o **Desbloquear** y **Más …**.

Si la ventana es estrecha, los botones solo muestran su icono (el nombre aparece entonces en la información sobre herramientas) y el campo de la fuente se estrecha.

**Más …** abre los cuadros de diálogo completos como en «Avanzado»; según la selección, por ejemplo **Carácter y párrafo …**, **Estilos …**, **Relleno …**, **Relleno degradado …**, **Pluma de contorno …**, **Esquinas …**, **Transformar …** y **Propiedades de objeto …**. Si no hay nada seleccionado, ofrece **Configurar página …**, **Fondo …** y **Administrar páginas …**; con una imagen, todos los comandos del menú **Mapas de bits**.

**Elegir colores:** un botón de color abre una selección con los **Colores corporativos** del CI, los **Colores del documento**, los **Colores de fotos** (colores principales de las fotos del documento; véase [Colores de las fotos](#simple-photo-colors)) y los **Colores básicos** (40 colores: tonos de gris y luego un tono por columna en los grados claro, intenso, profundo y oscuro); **Ninguno** quita el color y **Más colores …** abre el cuadro de diálogo de color completo. Un color corporativo queda vinculado al CI. En un **relleno** (no en el contorno ni en el texto) siguen los **Degradados** como en [Fondos](#simple-elemente-backgrounds), los dos primeros con los colores del documento; **Mostrar todo** los muestra todos. Un clic rellena los objetos seleccionados con el degradado; su dirección depende del objeto. El degradado actual aparece marcado. Si el color anterior aparece también en otras partes del documento, abajo aparece el interruptor **Cambiar en todas partes**: activado, el color elegido lo sustituye en todas las páginas; véase [Cambiar el color en todas partes](#simple-color-replace).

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

### Efectos de texto {#simple-text-effects}

**Efectos**, en la barra contextual, abre con un texto seleccionado una selección con imágenes de vista previa: cada miniatura muestra los primeros caracteres de su texto con su fuente y su color y con el efecto. Un clic aplica el efecto a todos los textos seleccionados; debajo, con el control deslizante **Intensidad**, ajusta su fuerza.

| Grupo | Efecto | Resultado |
|---|---|---|
| **Estilo** | **Ninguno** | quita el efecto de estilo; el texto hueco vuelve a rellenarse |
| | **Sombra** | sombra inclinada bajo el texto; intensidad = distancia y suavidad |
| | **Elevar** | sombra suave justo debajo: el texto flota sobre la página |
| | **Hueco** | solo el contorno de las letras en el color del texto; intensidad = grosor del trazo |
| | **Contorno** | borde de color alrededor de las letras, el relleno se mantiene; intensidad = anchura del borde |
| | **Resplandor** | brillo suave del color del texto (con texto negro o gris, en el color principal del documento) |
| | **Desplazado** | letras huecas sobre una superficie de color desplazada |
| | **Fondo** | superficie de color detrás del texto para resaltarlo; intensidad = cuánto sobresale del texto |
| | **Bloque** | sombra maciza, como tallada en un bloque |
| **Forma** | **Recto** | quita la deformación |
| | **Arco** | texto en arco; control hacia la derecha = por arriba, hacia la izquierda = por debajo |
| | **Ola** | texto en una ola |
| | **Abombado** | texto más alto en el centro |
| | **Perspectiva** | el texto se aleja hacia el fondo |

- Un estilo y una forma se pueden combinar, por ejemplo **Sombra** con **Arco**. El control deslizante actúa sobre el último efecto en el que hizo clic; la etiqueta de su izquierda lo indica.
- Cada clic es un paso de deshacer, igual que cada movimiento del control deslizante.
- Contorno, Fondo, Desplazado y Bloque usan un color del documento que destaque claramente del texto (normalmente el color secundario).
- El texto sigue siendo texto: puede seguir cambiándolo con un doble clic. Si después cambia mucho el texto o la anchura, vuelva a hacer clic en la forma para que se ajuste de nuevo.
- Los efectos son los de «Avanzado»: [Sombra y sombra de bloque](07-effekte.md), contorno del texto y [Envoltura](07-effekte.md#docker-envelope). Allí ajusta con precisión el color, la dirección y todo lo demás. En el PDF y al imprimir se ven igual que en la página.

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
| **Usar los colores de la foto** | solo en una foto: sus colores principales como paleta de colores para todo el documento; véase [Colores de las fotos](#simple-photo-colors) |
| **Bloquear objeto** o **Desbloquear objeto** | un objeto bloqueado ya no se puede mover ni modificar |
| **Agrupar** o **Desagrupar** | reúne varios objetos seleccionados en un grupo o lo vuelve a disolver |
| **Todos los comandos …** | abre en el mismo lugar el menú contextual completo como en «Avanzado» |

Un clic con el botón derecho en un lugar vacío ofrece **Pegar**, **Seleccionar todo** y **Todos los comandos …**; si la página tiene un [fondo](#simple-elemente-backgrounds), además **Editar fondo** (lo selecciona, la barra contextual muestra sus botones) y **Quitar fondo**.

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

La tira de páginas a la derecha de la página muestra todas las páginas como miniaturas pequeñas una debajo de otra. La página actual aparece resaltada.

| Parte | Efecto |
|---|---|
| Clic en una miniatura | cambia a esa página |
| Doble clic en una miniatura | cambia a esa página y la ajusta a la ventana |
| Teclas de flecha | a la página siguiente o anterior |
| Arrastrar una miniatura | reordena las páginas (un paso de deshacer) |
| Clic derecho en una miniatura | **Duplicar** o **Eliminar** la página, además de **Páginas a la derecha** y **Páginas abajo** |
| Clic derecho al lado | **Páginas a la derecha** y **Páginas abajo** |
| **+** | inserta después de la página actual una página del mismo tamaño |
| **Vista de cuadrícula** | muestra todas las páginas una junto a otra (vista de varias páginas); allí también puede editarlas |
| Zoom | **Ajustar a la página** o un nivel fijo del 25 % al 400 % |

### A la derecha o abajo {#simple-pages-placement}

Las pantallas panorámicas (16:9) tienen poca altura, y los formatos verticales como folletos, carteles y cartas dependen de la altura. Por eso la tira está desde el principio a la derecha: la página resulta más grande. Quien trabaja sobre todo en horizontal quizá la prefiera debajo de la página.

- **Ver › Páginas abajo**: la tira queda horizontal bajo la página, con las miniaturas una junto a otra.
- **Ver › Páginas a la derecha**: de nuevo vertical a la derecha.

Los mismos dos comandos están en el menú contextual de la tira. TANGENTA recuerda su elección para el próximo inicio. Si abre con **Más …** una ventana acoplable como **Propiedades del objeto**, queda a la izquierda de la tira; la tira conserva su anchura.

### Tamaño de la tira {#simple-pages-size}

Arrastre la tira por su borde hacia la página para hacerla más ancha o más estrecha (abajo: más alta o más baja): las miniaturas crecen y se reducen con ella y se mantienen nítidas. Con una tira muy estrecha, el número de página aparece en la miniatura. TANGENTA recuerda el tamaño por separado para la derecha y para abajo.

En una ventana pequeña la tira se vuelve más compacta: las miniaturas se hacen más pequeñas y llevan su propio número. A la derecha ocurre en una ventana estrecha (menos de 1400 píxeles de ancho), abajo en una ventana baja (menos de 900 píxeles de alto). Así queda más espacio para la página.

## Cambiar tamaño {#simple-resize}

**Cambiar tamaño …** en la barra superior o en el menú **Archivo** convierte su documento en el mismo documento con otro formato, por ejemplo un cartel A4 en una publicación de Instagram.

1. Elija un formato de la lista:
    - **Papel**: de A0 a A6, Letter, Legal, Tarjeta de visita
    - **Pantalla y redes sociales**: Publicación de Instagram, Instagram cuadrado, Historia de Instagram, Publicación de Facebook, Miniatura de YouTube, Presentación 16:9 (en píxeles)
    - **Tamaño personalizado …**: anchura y altura en mm o px
2. En los formatos de papel, elija la **Orientación:** **Vertical** u **Horizontal**. Debajo de la lista se indica el tamaño nuevo de la página. Con **Tamaño personalizado …** la orientación intercambia anchura y altura (Horizontal: la anchura es el lado más largo).
3. Decida si se crea una copia o se modifica este documento (véase más abajo).
4. Haga clic en **Crear copia** o en **Cambiar tamaño**.

| Ajuste | Efecto |
|---|---|
| **Cambiar este documento** desactivado (predeterminado) | TANGENTA crea una copia con el formato nuevo, por ejemplo «Cartel (A4 vertical)». Su documento se queda como está. |
| **Cambiar este documento** activado | cambia el formato de este documento; un paso de deshacer |

El contenido se escala de forma proporcional y se centra; nada se deforma. Si la relación de aspecto no coincide, queda espacio en el borde. En una foto, **Ampliar** (Ampliar la imagen con IA) completa ese espacio hasta el borde. Si el formato de página está bloqueado por el CI, TANGENTA lo indica y no cambia nada.

> **Consejo:** TANGENTA convierte los formatos en píxeles a mm con 96 ppp. Al descargar como imagen, la imagen se genera exactamente con esos píxeles.

## Etiquetas {#simple-labels}

Para remitentes, direcciones, rótulos, frascos, lomos de carpeta, identificadores y etiquetas redondas hay en la [página de inicio](#simple-start) el mosaico **Etiquetas**. La búsqueda también lo encuentra con «adhesivo», «etiqueta de dirección» o «label». Lo mismo se inicia en cualquier momento con **Archivo > Etiquetas nuevas …**, en «Sencillo» y en «Avanzado»; allí hay además el menú **Herramientas > Etiquetas** (consulte [Etiquetas](12-dateien.md#labels)).

**Dos pasos:** primero el cuadro de diálogo pregunta **¿Para qué necesita etiquetas?** Cada mosaico muestra un pequeño ejemplo: **Remitente**, **Direcciones**, **Rótulos** (cajitas, compartimentos, archivo), **Frascos y regalos**, **Lomos de carpeta**, **Identificadores**, **Inventario** (números), **Redondas y CD/DVD** y **Propias** (vacío). Después pregunta **¿Qué hoja?** Escriba en el campo de búsqueda el número del envase (por ejemplo «3474» o «L7160») o elija uno de los mosaicos. Arriba están las hojas usadas recientemente y debajo las adecuadas para su fin. **Todos los fabricantes** despliega la lista completa de unas 1500 hojas. **Crear** crea el documento: la página es una etiqueta, ya diseñada, con los colores y las fuentes del documento.

En un documento de etiquetas, la barra superior muestra el tamaño como «Etiqueta 70 × 37 mm (Avery Zweckform 3474)» y, al lado, **Cambiar tamaño …**. Otra hoja se elige en la pestaña **Etiquetas**, en **1 Hoja**, con el enlace **Cambiar hoja …** (abre solo el segundo paso). Ambas cosas cambian a la vez el tamaño de todas las etiquetas de la hoja.

**La pestaña «Etiquetas»:** al abrir un documento de etiquetas, a la izquierda de la barra lateral se abre la pestaña **Etiquetas** (un segundo clic en la pestaña la cierra, como las demás). Es más ancha que las otras y sigue el flujo de trabajo de arriba abajo: **1 Hoja**, **2 Lista**, **3 Diseñar**, **4 Imprimir**. En un documento normal muestra «Este documento no tiene etiquetas» y la tarjeta **Crear etiquetas …** (lo mismo que **Archivo > Etiquetas nuevas …**).

**Cada etiqueta por separado:** con la sección **3 Diseñar** edita cada etiqueta por sí sola sin perder el diseño común. Aparece en todo documento de etiquetas con una página, también en los antiguos; no hay que activar nada. Los documentos antiguos de varias páginas no la tienen. Consulte [Sección 3 «Diseñar»](#simple-labels-strip).

**2 Lista:** la lista es una tabla con las columnas del fin (por ejemplo Nombre, Apellido, Calle, CP, Localidad) y la columna **Cantidad** (predeterminado 1; **hoja completa** llena todas las posiciones libres). Las celdas se editan directamente; bajo la última fila, la lista crece sola. La fila elegida es la etiqueta actual. Sobre la tabla hay una fila de herramientas con iconos (el nombre figura en la información sobre herramientas) y, a la derecha, el desplazamiento **‹ 4 de 7 ›**:

- **Importar …** (hoja con flecha; mientras la lista está vacía, con texto y en azul) carga una lista de Excel, Calc o un archivo CSV (con varias hojas, TANGENTA pregunta por la hoja). Después comprueba en el cuadro de diálogo [Importar lista](#simple-labels-import) si la primera fila son encabezados de columna y cómo se llaman las columnas. Si la lista ya tiene filas, pregunta: reemplazar o añadir.
- **Etiqueta nueva** (filas con un más, `Ctrl+Intro`) crea una etiqueta nueva tras la seleccionada. Las celdas copiadas de Excel o una lista de líneas se pegan con `Ctrl+V`; crean filas.
- **Eliminar fila** (filas con una cruz, o `Supr`) elimina las filas elegidas; con el ratón se eligen varias. **Deshacer** las recupera.
- **Columnas** (menú) añade columnas, les cambia el nombre (también con doble clic en el encabezado de columna) o las elimina; en el mismo menú está **Generar números …**. Al cambiar el nombre, los marcadores de la etiqueta se mueven con él; si elimina una columna que la etiqueta aún necesita, la lista lo indica bajo la tabla.
- Las filas cuyo texto no cabe en la etiqueta ni reducido figuran en naranja en la lista.

**Marcadores en la etiqueta:** las columnas aparecen visibles en la etiqueta como **{Nombre}**, **{Apellido}** y así sucesivamente, con un fondo discreto (solo en pantalla, no en la impresión). Su propio texto se escribe simplemente al lado, por ejemplo «Remitente: {Nombre} {Apellido}». Una banda de aviso tras la importación lo explica una vez. Más campos se colocan así:

- clic en el **encabezado de columna** de la lista, o
- **Insertar campo** (en **3 Diseñar**): coloca el campo en el cursor de texto; sin cursor, como línea nueva en la etiqueta.

Los campos vacíos no dejan una línea en blanco: una línea que solo consta de campos vacíos se omite. La etiqueta muestra los valores de la etiqueta elegida; cómo se llama un campo lo indica un aviso al situar el ratón sobre él. Si en lugar de los valores quiere ver los nombres, para rehacer la plantilla, elija en **3 Diseñar**, en **Vista**, la opción **Marcadores**; con **Datos** vuelve a ver los valores.

**4 Imprimir:** la sección muestra la hoja actual entera con los datos reales como papel (Hoja 1, Hoja 2 …). Un clic en una etiqueta de la hoja lleva a esa etiqueta: la etiqueta grande salta allí. El marco de la hoja muestra la etiqueta actual y un punto naranja, una etiqueta con valores propios. Un clic en una posición libre crea una etiqueta nueva; el aviso «Clic: editar etiqueta · posición libre: etiqueta nueva» lo dice. Encima hay una fila de herramientas: a la izquierda **Posiciones usadas** con el botón del lápiz detrás y a la derecha «Hoja 1 de 2» con **‹ ›** para desplazarse (también con la rueda del ratón sobre el papel). Un clic en el lápiz (o en **Posiciones usadas**) activa el marcado: el botón queda pulsado en azul, una barra de información azul y estrecha muestra «Haga clic en las posiciones que ya tienen etiqueta pegada.», el área alrededor de la hoja recibe un borde azul y un clic en una posición de la primera hoja la marca como **ya usada** (un segundo clic la libera de nuevo). **Listo** en la barra de información o un segundo clic en el lápiz lo termina; después figura allí, por ejemplo, «Posiciones usadas: 9». Así sigue imprimiendo una hoja empezada. Abajo a la derecha, **Prueba de impresión** imprime en papel normal con los bordes de todas las etiquetas e **Imprimir …** (azul) imprime las hojas; durante el marcado, ambos esperan.

### Sección 3 «Diseñar» {#simple-labels-strip}

La sección **3 Diseñar** está en la pestaña **Etiquetas** y, en las demás perspectivas, en la ventana acoplable **Etiquetas** ([Etiquetas](12-dateien.md#labels-dock)). Solo contiene lo que afecta al aspecto de la etiqueta: arriba una fila de herramientas y debajo tres filas con el rótulo a la izquierda y la opción a la derecha:

- **Insertar campo** (menú): coloca un campo de la lista en la etiqueta, por ejemplo {Nombre}.
- **Como las demás:** deshace todos los valores propios que la etiqueta actual recibió con **Solo esta**: color, fuente, tamaño y posición propios, objetos añadidos o eliminados, un diseño propio y un texto propio (en negrita en la lista). Después la etiqueta se ve exactamente como las demás. Los datos de la lista permanecen siempre como están (dirección, nombre, también un valor corregido allí), igual que la cantidad y el **Diseño** elegido. El botón solo está activo si la etiqueta tiene valores propios; **Deshacer** lo recupera todo en un paso.
- **Vista:** **Datos** muestra en la etiqueta los valores de la lista (predeterminado), **Marcadores** los campos como {Nombre}, con fondo discreto (solo en pantalla). En **Marcadores**, la herramienta de texto edita directamente la plantilla. La elección vale para el documento y se conserva al guardar.
- **Se aplica a:** **Todas** o **Solo esta**, véase abajo.
- **Diseño:** la selección para una hoja mixta, véase abajo.

El desplazamiento forma parte de la lista: **‹ 4 de 12 ›** está a la derecha, en la fila de herramientas justo sobre la tabla. También puede escribir el número para saltar directamente allí. `Re Pág` y `Av Pág` también recorren las etiquetas; hacer clic en una fila de la lista o en una etiqueta de la hoja lleva igualmente allí. Cuántas veces se imprime una etiqueta figura en la columna **Cantidad** de la tabla (**hoja completa** llena todas las posiciones libres). **Etiqueta nueva** sobre la tabla (`Ctrl+Intro`, también al escribir) crea una etiqueta nueva tras la actual y cambia a **Solo esta**: los campos de la lista (dirección, nombre) quedan vacíos, la primera celda queda abierta para escribir; los textos fijos del diseño se conservan. Lo mismo hace un clic en una posición libre de la hoja. Un documento sin lista (por ejemplo, Remitente) muestra la fila **Cantidad** y obtiene la lista con el enlace **Crear lista**. Tras `Ctrl+Intro` el foco permanece en la lista: sigue escribiendo en la fila siguiente. Mientras el foco esté en un campo o control del área de etiquetas, las letras sueltas no activan atajos de herramientas.

**La lista se rellena sola:** si con **Solo esta** escribe un texto propio en una etiqueta, la lista obtiene por sí sola una columna con el nombre del campo de texto (por ejemplo «Título») y el texto en la fila de esa etiqueta. A la inversa, una celda de la lista cambia la etiqueta de esa fila. En la lista, un valor propio de la etiqueta figura en **negrita** y un texto que hereda del diseño («como todas»), en **gris**. Varias filas de Excel, de un correo o de unas notas se pegan con `Ctrl+V` en la lista: cada línea se convierte en una etiqueta y, como con **Etiqueta nueva**, toma las demás columnas de la fila superior (por ejemplo el año de los lomos de carpeta). Un archivo CSV se carga como hasta ahora con **Importar …**.

**Valores de campo en la etiqueta:** la etiqueta muestra los valores en lugar de los marcadores. Si escribe en un valor, cambia el valor de esa etiqueta, por ejemplo una errata en una dirección; el marcador se conserva para todas las demás. Las letras y cifras al final de un valor pertenecen al valor. El texto que inserta al principio de un valor o que cierra con un espacio o un signo de puntuación pasa a ser texto fijo y no parte del valor. Si se sustituye una selección que abarca dos campos, ambos campos se conservan y el texto nuevo es texto fijo. Si borra un valor por completo (o una selección que lo abarca entero), quita el campo de la etiqueta: con **Todas**, del diseño; con **Solo esta**, de la plantilla de esa etiqueta. Los datos de la lista se conservan, en todas las filas; la línea de aviso lo dice («Campo {Calle} quitado de la etiqueta (para todas). Los datos de la lista se conservan.»). Lo mismo vale para un {marcador} borrado en la vista **Marcadores**. Vaciar una celda y eliminar una columna solo se hace en la lista (**Columnas › Eliminar columna**, también clic derecho en el encabezado de columna; si la columna tiene datos, TANGENTA pregunta).

**Escribir marcadores nuevos:** si en la vista **Datos** o **Marcadores** escribe simplemente {Calle} en un texto (texto de campo, texto vinculado o texto fijo), se convierte en un marcador; no importa si escribe en mayúsculas o minúsculas. Si la columna existe, **Datos** muestra enseguida los valores. Si no existe, TANGENTA crea la columna vacía en la lista cuando esta está vacía o se escribió a mano («Columna nueva «Calle» en la lista: introduzca allí los valores.», con el enlace **Deshacer**); si se ha equivocado y corrige el marcador, TANGENTA vuelve a quitar sola la columna vacía. Las columnas con datos o procedentes de una importación, TANGENTA nunca las quita sola. En una lista importada (CSV o Excel) no se crea ninguna columna nueva: el marcador queda como campo desconocido (color de advertencia en pantalla) en la etiqueta y se imprime vacío; la línea de aviso indica las columnas existentes. Ningún marcador se pierde en silencio.

**Se aplica a:** **Todas** o **Solo esta** indica a qué afecta un cambio:

| Usted cambia | **Todas** | **Solo esta** |
|---|---|---|
| Escribir texto | vale para todas las que no tienen texto propio en ese lugar | vale solo aquí |
| Color, fuente, tamaño, posición | todas las que no tienen color o fuente propios, etc. | solo aquí; la etiqueta recibe un punto en la hoja |
| Cambiar una imagen o un símbolo, añadir, mover o eliminar un objeto, mostrar y ocultar | todas | solo aquí (por ejemplo, una estrella solo en «Importante») |
| Campo de la lista ({Nombre}) | el marcador vale para todas | corregir el valor de esa fila |

Si con **Todas** algunas etiquetas tienen un valor propio, lo conservan y bajo la sección figura, por ejemplo, «Las etiquetas 4 y 7 conservan su propio color · **Cambiar también allí**». El enlace aplica el cambio también allí (un paso de deshacer). El aviso desaparece tras unos segundos o en el siguiente cambio. Con más de tres etiquetas el aviso solo indica el número («12 etiquetas conservan su propio color»). La etiqueta desde la que se cambia siempre sigue el cambio y pierde por ello su valor propio de esa propiedad, igual con fuente, tamaño, posición y texto. **Como las demás** deshace todo lo propio de una etiqueta; un clic derecho en un objeto con valores propios ofrece **Como en todas** solo para ese objeto.

**Valor predeterminado de «Se aplica a»:** depende del fin. Con **Rótulos**, **Lomos de carpeta**, **Frascos y regalos**, **Redondas y CD/DVD** y **Propias** está en **Solo esta**, porque allí cada etiqueta es distinta. Con **Remitente**, **Direcciones**, **Identificadores** e **Inventario** está en **Todas**, porque allí la diferencia viene de la lista. Su elección queda guardada en el documento.

**Deshacer:** un cambio de etiqueta y la modificación posterior son juntos un paso de deshacer; un cambio solo es el paso **Cambiar de etiqueta**.

**Diseños (hoja mixta):** todas las etiquetas de una hoja tienen el mismo tamaño, pero no siempre el mismo diseño: por ejemplo, un remitente y varias cajitas en la misma hoja. La selección **Diseño** abre el menú: elija un diseño (el menú salta a su primera etiqueta), cree uno nuevo con **+ Nuevo diseño (copia del actual)** o **+ Nuevo diseño (vacío)** (con una primera etiqueta detrás), cámbiele el nombre con **Cambiar nombre del diseño …** o elimínelo con **Eliminar diseño**. Solo se puede eliminar si ninguna etiqueta usa ya el diseño. **Todas** vale entonces para las etiquetas del diseño de la etiqueta actual. Imprimir, PDF y la vista previa de la hoja mezclan los diseños en el orden de la lista. Si cambia el tamaño de la etiqueta (**Cambiar tamaño …** o **Cambiar hoja …**), vale para todos los diseños a la vez, en un solo paso de deshacer.

### La lista y las hojas {#simple-labels-list}

La pestaña **Etiquetas** sigue el flujo de trabajo **1 Hoja, 2 Lista, 3 Diseñar, 4 Imprimir**; las secciones van una bajo otra y la pestaña se desplaza si falta espacio. Cada encabezado indica a la derecha un resumen discreto (tamaño y número por hoja, filas y archivo, etiquetas y hojas). Los comandos están como iconos planos en una fila de herramientas cada uno y las opciones, como filas con rótulo; solo **Prueba de impresión** e **Imprimir …** son botones con marco. Cada comando aparece exactamente una vez. En «Avanzado», la misma columna está en la ventana acoplable **Etiquetas** con barra de título (se puede cerrar y mover, también flotante) y allí las secciones se pliegan y despliegan; consulte [Etiquetas](12-dateien.md#labels-dock).

### Importar lista {#simple-labels-import}

Tras elegir el archivo, el cuadro de diálogo **Importar lista** muestra las primeras filas de la tabla antes de aceptar nada:

- **La primera fila contiene los encabezados de columna:** TANGENTA propone la marca; puede cambiarla. La vista previa muestra enseguida si la primera fila es un encabezado o ya una dirección. Lo que haya elegido para una columna (también **(no importar)**) se mantiene al cambiar la marca; TANGENTA solo reasigna las columnas que no ha tocado.
- **Campo:** sobre cada columna figura el nombre del campo. Procede del encabezado; sin encabezado, TANGENTA lo deduce del contenido (cuatro o cinco cifras dan **CP**, el texto siguiente **Localidad**, el texto con número de casa **Calle**, con @ **Correo electrónico**); si no, la columna se llama «Columna A», «Columna B» y así sucesivamente. Elija un nombre conocido (Nombre, Apellido, Empresa, Calle, CP, Localidad, País …) o escriba uno propio. **(no importar)** omite la columna.
- Los nombres pasan a ser las columnas de la lista y, con ello, los marcadores de la etiqueta, por ejemplo {CP}.
- Si el archivo tiene más columnas de las que caben en el cuadro de diálogo, desplace la vista previa en horizontal. El cuadro se abre lo bastante ancho para unas ocho columnas (nunca más ancho que la pantalla) y el ancho de las columnas sigue el contenido.
- Bajo la vista previa figuran el archivo, en CSV el separador detectado y la codificación, y el número de direcciones.

**Importar** acepta la lista y adapta la etiqueta a sus columnas: un bloque de dirección sin modificar se reconstruye a partir de las columnas de la lista (una línea por columna; Nombre y Apellido o CP y Localidad en una línea); en un texto editado por usted, los marcadores se ajustan a las columnas y los marcadores sin columna se quitan de la etiqueta; un aviso sobre la etiqueta indica qué se quitó o aún falta. Todo ello se puede deshacer en un solo paso. **Cancelar** lo deja todo como estaba. Quien al crear las etiquetas haya hecho clic en **Más tarde** carga la lista con **Importar …** en la pestaña **Etiquetas** (en «Avanzado», en la ventana acoplable) o en **Herramientas > Etiquetas > Importar lista …**.

### Mi dirección para etiquetas de remitente {#simple-labels-address}

En la primera etiqueta de remitente, TANGENTA pregunta una vez por nombre, calle, CP y localidad. Con **Recordar** valen para todas las etiquetas siguientes; puede cambiarlas en **Opciones > Global > Mi dirección**.

### Generar números {#simple-labels-numbers}

**Generar números …** crea números correlativos en la lista: prefijo (por ejemplo «INV-»), desde, hasta y dígitos.

### Los tres casos habituales {#simple-labels-cases}

**Una hoja de etiquetas de remitente:** fin **Remitente**, elegir la hoja, **Crear**. Su dirección ya está en la etiqueta: procede de **Opciones > Global > Mi dirección** y, si no, del beneficiario de la factura QR; si no hay nada guardado, TANGENTA pregunta una vez. La misma etiqueta está en todas las posiciones de la hoja; la **Cantidad** determina cuántas veces se imprime. **Imprimir** da la hoja.

**Etiquetas de destinatario a partir de una lista de direcciones:** fin **Direcciones**, elegir la hoja, **Crear**, después **Importar …** y elegir el archivo CSV o Excel. La etiqueta contiene las columnas como marcadores y muestra los valores de la etiqueta actual; si en la etiqueta ya hay una dirección de ejemplo de su lista, TANGENTA la convierte en marcadores. Con **‹ ›** sobre la lista recorre las etiquetas. Las filas que no necesita, las elimina. Si la hoja está empezada, active con el lápiz junto a **Posiciones usadas** el marcado y haga clic en las posiciones usadas de la hoja. **Imprimir …** da todas las hojas.

**Nombres para cajitas de archivo a partir de una lista escrita:** fin **Rótulos**, elegir la hoja, **Crear**. Escriba los nombres en la columna **Texto** de la lista, uno por fila. El texto de la etiqueta se hace más pequeño con nombres largos y se mantiene grande con los cortos. Para números correlativos (por ejemplo INV-001 a INV-120), con el fin **Inventario** está el botón **Generar números …**: prefijo, desde, hasta y dígitos.

**Diez lomos de carpeta, cada uno distinto:** fin **Lomos de carpeta**, elegir la hoja, **Crear**. **Se aplica a** ya está en **Solo esta**. Escriba en la etiqueta 1 «Facturas» y «2027»; para el año, elija **Todas** y valdrá para todas las carpetas. Con `Ctrl+Intro` crea la etiqueta siguiente y escribe «Justificantes» encima. Así hasta la etiqueta 10. En «Impuestos» elija rojo y escriba «2026» (solo esta etiqueta). **Imprimir …** da 2 hojas (7 y 3 etiquetas); el resto queda libre.

**Frascos de mermelada:** fin **Frascos y regalos**, elegir la hoja. Etiqueta 1: «Fresa» y la imagen de una fresa. `Ctrl+Intro`, «Albaricoque», cambiar la imagen, color de banda naranja (solo esta). Con **Todas** pone «Julio 2027» en la fecha; vale para todas las variedades. Ponga la **Cantidad** de cada variedad en 6 e imprima.

**Cajitas de archivo:** fin **Rótulos**, elegir la hoja. Copie los nombres de sus notas y péguelos en la lista: cada fila pasa a ser una etiqueta. En «Pilas» añada el símbolo del rayo (solo esa etiqueta). Si la hoja está empezada, haga clic en **4 Imprimir** en el lápiz junto a **Posiciones usadas**, haga clic en las posiciones usadas y termine con **Listo**. Después imprima.

**Descargar:** en un documento de etiquetas, **PDF para la imprenta** y **PDF para enviar** dan las hojas de etiquetas para imprimir, con todas las filas por la cantidad y sin las posiciones usadas. Las imágenes (PNG, JPG) y SVG siguen siendo un archivo por etiqueta.

> **Consejo:** imprima primero con **Prueba de impresión** en papel normal y colóquelo a contraluz sobre la hoja de etiquetas. Más información en «Avanzado»: [Etiquetas](12-dateien.md#labels).

## Descargar {#simple-download}

**Archivo > Descargar …** no pregunta por formatos de archivo, sino por la finalidad:

| Finalidad | Resultado |
|---|---|
| **PDF para la imprenta** | formato final con sangrado (valor de la barra contextual; si no, 3 mm), sangrado que falta reflejado, valor preestablecido Preimpresión (CMYK); cada página en una hoja propia con formato final (TrimBox) y sangrado (BleedBox) |
| **PDF para enviar** | PDF pequeño, fuentes incrustadas, texto con búsqueda, [enlaces](04-objekte.md#links) en los que se puede hacer clic |
| **Imagen PNG** | para pantalla y web, una imagen por página |
| **Imagen JPG** | para fotos y correo, archivos pequeños, una imagen por página |
| **SVG** | gráfico vectorial para la web, un archivo por página |

1. Elija **Archivo > Descargar …** y después la finalidad.
2. En **Páginas:**, elija **Todas** o **Solo** e introduzca las páginas, por ejemplo `1-3, 5`.
3. Haga clic en **Descargar** y elija la carpeta y el nombre del archivo. Para la imprenta, TANGENTA propone «Nombre – listo-para-imprimir.pdf».

Después, la barra de estado indica dónde está el archivo. Las imágenes de varias páginas llevan un número en el nombre, por ejemplo `Cartel-1.png`, `Cartel-2.png`. Los formatos de papel se generan como imagen a 150 ppp; los formatos de pantalla, exactamente con sus píxeles.

Antes de un **PDF para la imprenta**, TANGENTA comprueba las páginas elegidas (véase [Comprobar antes de imprimir](#simple-print-check)); esto incluye las reglas de un CI vinculado. Antes de un **PDF para enviar**, solo comprueba las reglas del CI, igual que con **Compartir como PDF**. CMYK requiere Ghostscript; si falta, el PDF se genera igualmente y la barra de estado indica lo que falta.

> **Atención:** Para la impresión, las fotos necesitan unos 300 ppp en el tamaño impreso. Cómo encontrar las fotos demasiado pequeñas y aumentar su resolución se muestra en [Aumentar la resolución de las imágenes para imprimir](18-ablaeufe.md#workflow-upscale).

Más información: [Preparar para la impresión](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exportar](12-dateien.md#dlg-export).

### Comprobar antes de imprimir {#simple-print-check}

Antes de generar un **PDF para la imprenta**, TANGENTA comprueba en las páginas elegidas los errores de impresión más frecuentes. Si no encuentra nada, descarga directamente. Si no, muestra la lista **Comprobar antes de imprimir**:

- Cada punto indica el problema, la página y qué hacer.
- **Ir a** muestra la página y selecciona el objeto. En ese caso no se descarga nada; corrija el objeto y después vuelva a hacer clic en **Descargar**.
- **Corregir** soluciona el problema con un clic, cuando es posible; después, TANGENTA vuelve a comprobar. Cada **Corregir** es un paso de deshacer.
- **Descargar de todos modos** genera el PDF tal como está; **Cancelar** no genera nada.

La lista también se abre sin descargar: **Comprobar antes de imprimir …** en el desplegable de **Archivo > Descargar …**, debajo de **PDF para la imprenta**, o **Archivo > Comprobar antes de imprimir …**. Allí, **Descargar PDF para la imprenta …** descarga después sin más comprobaciones.

| Qué se comprueba | Por qué | **Corregir** |
|---|---|---|
| texto, código QR, código de barras, tabla o gráfico dentro del [margen de seguridad](#simple-guides) (4 mm desde el corte) | la imprenta corta con una precisión de 1 mm aproximadamente; lo que queda tan cerca del borde parece torcido o se corta | lo desplaza a la zona segura, si cabe en ella |
| texto que sobresale del borde de la página | una parte se pierde al cortar | lo desplaza a la zona segura |
| formas e imágenes pequeñas muy cerca del borde | como con el texto | las desplaza hacia dentro |
| superficies, fotos y marcos que llegan al borde, pero no del todo al sangrado, o que terminan justo antes | tras el corte queda una franja blanca, o se nota el sangrado reflejado | los extiende hasta el borde del sangrado: las superficies se estiran; las fotos, los marcos y los grupos se amplían de forma proporcional |
| imágenes por debajo de 300 ppp en el tamaño impreso | se ven borrosas en la impresión | abre [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale) para esa imagen (si lo desea, para todas las imágenes) |
| marcos de foto vacíos («Arrastre una foto aquí») y celdas de imagen vacías de tablas | quedan vacíos en la impresión | quita el marco de foto vacío |
| texto de muestra de los diseños y de la pestaña **Texto**, por ejemplo «Título», «Aquí va su texto …» o «Lorem ipsum» | llegaría así a la impresión | elimina el texto de muestra |
| texto de menos de 6 pt | impreso apenas se lee | agranda las partes pequeñas a 6 pt |
| contraste bajo entre el texto y el fondo (menos de 3 : 1) | impreso, el texto se ve aún más pálido | pone el texto en negro o en blanco, según lo que se lea mejor |
| colores y fuentes que no pertenecen al CI vinculado | la imagen corporativa no es correcta | – (elegir un color corporativo o una fuente en la pestaña [Marca](#simple-marke)) |
| otros puntos de la comprobación previa del PDF: fuentes que faltan, factura QR no válida, líneas muy finas, colores RGB … | véase [PDF](12-dateien.md#dlg-pdf) | – |

Los puntos rojos son errores; los naranjas, advertencias. Los puntos con una **i** azul son notas y no impiden la descarga. Por ejemplo, en una superficie de un solo color que llega exactamente hasta el borde, TANGENTA completa el sangrado al descargar, reflejado; no se nota.

> **Consejo:** Marque arriba en la lista la casilla **Mostrar el margen de seguridad en la página**. Así verá ya mientras diseña la línea dentro de la cual deben quedar el texto y lo importante.

## Margen de seguridad, líneas guía y columnas {#simple-guides}

En el menú **Ver** de «Sencillo» hay tres ayudas para alinear con precisión. Solo aparecen en pantalla, nunca en la impresión, en el PDF ni en las imágenes.

| Comando | Efecto |
|---|---|
| **Mostrar margen de seguridad** | una línea discontinua naranja 4 mm hacia dentro del borde de la página. El texto, los logotipos y todo lo importante deben quedar dentro de esta línea; lo que la sobrepase puede quedar cortado al recortar. Un segundo clic la oculta |
| **Líneas guía** | muestra y oculta las líneas guía |
| **Columnas y márgenes …** | coloca líneas guía para un margen en todo el contorno y columnas de igual anchura; véase [Columnas y márgenes](#simple-columns) |

La línea discontinua roja fuera de la página es el sangrado: hasta ahí deben sobrepasar el borde las fotos y superficies a sangre. Se ajusta en la [barra contextual](#simple-context), en **Sangrado:**.

### Columnas y márgenes {#simple-columns}

1. Elija **Ver > Columnas y márgenes …**.
2. Ajuste **Margen:**, **Columnas:** y **Separación entre columnas:**. La vista previa de la derecha muestra la página con las columnas.
3. Con **En todas las páginas**, las líneas se colocan en cada página; si no, solo en la actual.
4. Haga clic en **Colocar líneas guía**.

Las líneas aparecen en el color de los valores preestablecidos (verde). Si vuelve a hacer clic en **Colocar líneas guía**, se sustituyen; **Quitar columnas y márgenes** las elimina, y las líneas guía que haya trazado usted se mantienen. Ambas acciones son un paso de deshacer. Las [líneas guía](11-seiten-ebenen.md#guides) de «Avanzado» ofrecen más posibilidades (cuadrícula, líneas sueltas, colores).

## Sugerencias la primera vez {#simple-hinweise}

La primera vez que trabaja en «Sencillo», TANGENTA muestra tres breves sugerencias con una flecha:

1. **Todo para insertar** señala la barra lateral.
2. **Editar** señala la barra contextual.
3. **¿Listo?** señala la barra de menús y nombra **Archivo > Descargar …**.

**Siguiente** pasa a la siguiente sugerencia, **Listo** cierra la última y **Omitir** las cierra todas. Las sugerencias solo aparecen cuando hay un documento abierto, nunca sobre la página de inicio y nunca junto con la pregunta por la perspectiva. No bloquean nada: puede seguir trabajando al lado.

TANGENTA muestra las sugerencias solo una vez. **Ayuda > Volver a mostrar las sugerencias** (solo en «Sencillo») las muestra de nuevo.
