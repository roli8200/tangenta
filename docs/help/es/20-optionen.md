# Opciones en detalle

Este capítulo describe cada página del cuadro de diálogo Opciones: todos los campos, lo que hacen y qué valores vienen predeterminados. Encontrará un breve resumen del cuadro de diálogo en [El cuadro de diálogo Opciones](13-anpassen.md#dlg-options).

- Abra **Herramientas > Opciones …** (`Ctrl+J`). Algunos puntos del programa abren las opciones directamente en la página correspondiente, por ejemplo **Ver > Ajustar a > Configuración …**.
- En «Sencillo» se abren las opciones con el engranaje del extremo derecho de la barra superior o con **Ventana > Opciones …** (consulte [La barra superior](21-einfach.md#simple-topbar)).
- Arriba a la izquierda está el campo **Buscar opciones** (`Ctrl+F` coloca el cursor en él). Escriba una o varias palabras, por ejemplo «cuadrícula» o «Cambiar tamaño»: el árbol muestra solo las páginas en las que aparecen todas las palabras (en títulos, rótulos, listas de selección e información sobre herramientas). No importa si escribe en mayúsculas o minúsculas, ni tampoco las diéresis o tildes. Bajo el campo figura el número de páginas o «Sin resultados». Los campos coincidentes de la página se resaltan en color. `Intro` salta a la siguiente página con resultados, y `Esc` vacía primero el campo y solo cierra la ventana cuando el campo ya está vacío.
- A la izquierda está el árbol con las áreas **Espacio de trabajo**, **Documento** y **Global**; a la derecha, la página seleccionada. Una entrada sin página propia (por ejemplo **Texto** o **Caja de herramientas**) muestra su primera subpágina.
- `F1`, el botón «?» arriba a la derecha y **Ayuda** abajo abren la ayuda en la sección de la página que se está mostrando.
- Los cambios solo se aplican con **OK**; **Cancelar** los descarta. Son excepciones los botones que ejecutan algo por sí mismos, como **Añadir marco de página** o los botones de las barras de herramientas propias.
- Los campos atenuados corresponden a funciones que TANGENTA aún no tiene; su información sobre herramientas dice «Disponible en una versión posterior de TANGENTA». En las tablas figuran con «(aún sin función)», igual que los pocos campos utilizables que todavía no hacen nada.
- La columna «Predeterminado» indica el valor tras una instalación nueva o en un documento nuevo.

## Espacio de trabajo

Estos ajustes se aplican a su trabajo con TANGENTA, independientemente del documento. Se guardan para su usuario.

### General {#opt-ws-general}

Aquí se establece cómo se inicia TANGENTA, cuántos pasos puede deshacer y qué aspecto tiene la interfaz.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Inicio** (grupo) | | |
| **Al iniciar TANGENTA:** | **Pantalla de bienvenida** y **Nada**: página de inicio sin documento (Nuevo, Abrir, archivos abiertos recientemente); **Nuevo documento**: un documento vacío; **Nuevo documento desde plantilla**: el cuadro de diálogo de plantillas; **Abrir documento**: el cuadro de diálogo para abrir; **Abrir el último documento editado**: el último archivo utilizado, si todavía existe | Nuevo documento |
| **Mostrar el cuadro de diálogo 'Nuevo documento'** | **Archivo > Nuevo** muestra el cuadro de diálogo «Crear un documento nuevo» con formato y número de páginas, y lo mismo al iniciar con «Nuevo documento»; desactivado, se crea de inmediato un documento A4 con una página | desactivado |
| **Buscar nuevas versiones al iniciar** | tras el inicio consulta a GitHub (`api.github.com`) la versión más reciente y avisa de una versión más nueva; solo se envía la versión del programa | la elección hecha en el instalador; sin ella, desactivada hasta que responda a la pregunta única tras el primer inicio |
| **Perspectiva** (grupo) | | |
| **Perspectiva al iniciar:** | **Sencillo**, **Avanzado** o **La última usada**: en qué perspectiva se inicia TANGENTA. Si un usuario todavía no ha usado ninguna, con «La última usada» se aplica el valor predeterminado del equipo y, si no lo hay, «Avanzado». | La última usada |
| **Preguntar por la perspectiva al crear y abrir** | al crear, abrir y usar plantillas, pregunta si desea trabajar en «Sencillo» o en «Avanzado»; vuelve a activar la pregunta después de haber elegido «No volver a preguntar» | activado (el departamento de TI puede establecerlo para todos los usuarios) |
| **Niveles de deshacer** (grupo) | | |
| **Normal:** | cuántos pasos puede retroceder **Edición > Deshacer** (1–99999) | 150 |
| **Efectos de mapa de bits:** | (aún sin función) | 2 |
| **Interfaz de usuario** (grupo) | | |
| **Idioma (Language):** | **Como el sistema**, Deutsch, English, Français, Italiano, Español, Português o 简体中文; la misma elección que en **Ver > Idioma**. El idioma se aplica a partir del próximo inicio. | Como el sistema |
| **Esquema de colores:** | **Como el sistema**, **Claro** u **Oscuro**; cambia de inmediato con **OK**, sin reiniciar | Claro |
| **Centrar los cuadros de diálogo al mostrarlos** | activado: los cuadros de diálogo se abren centrados sobre la ventana principal; desactivado: cada cuadro de diálogo se abre donde lo movió por última vez | activado |
| **Mostrar títulos en ventanas acoplables flotantes** | (aún sin función) | activado |
| **Ejecutar automáticamente los menús emergentes de un solo elemento** | (aún sin función) | desactivado |
| **Activar sonidos** | (aún sin función) | activado |

Más información: [El primer inicio](01-erste-schritte.md#first-start), [Crear un documento nuevo](01-erste-schritte.md#dlg-new-document), [Dos formas de trabajar: Sencillo y Avanzado](21-einfach.md#simple-perspectives), [Esquema de colores: claro u oscuro](13-anpassen.md#color-scheme).

### Visualización {#opt-ws-display}

Ajustes de la representación en pantalla y de la rueda del ratón.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Prueba de colores de forma predeterminada** | (aún sin función) | desactivado |
| **Otros controles** (grupo) | | |
| **Actualización interrumpible** | (aún sin función) | activado |
| **Actualización manual** | (aún sin función) | desactivado |
| **Usar imagen fuera de pantalla** | (aún sin función) | activado |
| **Desplazamiento automático** | (aún sin función) | activado |
| **Mostrar información sobre herramientas** | muestra la información sobre herramientas (tooltips) cuando el ratón está sobre un botón o un campo; desactivado, no aparece ninguna | activado |
| **Mostrar seguimiento de nodos** | (aún sin función) | desactivado |
| **Mostrar los rellenos PostScript en la vista mejorada** | (aún sin función) | activado |
| **Mapas de bits suavizados en vista mejorada** | (aún sin función) | activado |
| **Ocultar el cuadro delimitador en las herramientas de curva** | (aún sin función) | desactivado |
| **Resaltar el contorno de los objetos seleccionados** | (aún sin función) | desactivado |
| **Vista previa a pantalla completa** (grupo) | | |
| **Vista borrador** / **Vista mejorada** | (aún sin función) | Vista mejorada |
| **Mostrar borde de página** | dibuja en pantalla un marco alrededor de la página; es el mismo ajuste que en **Documento > Tamaño de página** y pertenece al documento | activado |
| **Pasos de degradado en la vista previa:** | (aún sin función) | 256 |
| **Acción predeterminada de la rueda del ratón:** | **Zoom**: la rueda del ratón amplía o reduce alrededor de la posición del ratón; **Desplazar**: la rueda desplaza la vista en vertical. Con `Ctrl`, la rueda desplaza siempre en horizontal; con `Shift`, en vertical. | Zoom |

Más información: [La interfaz](02-oberflaeche.md) y [Zoom/Desplazamiento](#opt-tool-zoom).

### Edición {#opt-ws-edit}

Ajustes generales para editar objetos.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **General** (grupo) | | |
| **Restringir ángulo:** | paso en el que encaja el ángulo cuando gira o inclina con la herramienta Selección manteniendo pulsada la tecla de restricción (en el modo clásico `Ctrl`, véase [Herramienta Selección](#opt-tool-pick)); también al arrastrar rellenos y efectos interactivos con `Ctrl` (1–90 grados) | 15.0 grados |
| **Precisión de dibujo:** | (aún sin función; la barra de estado muestra las coordenadas con 3 decimales) | 3 decimales |
| **Tamaño mín. de faceta de extrusión:** | (aún sin función) | 1.00 mm |
| **Tamaño de nodo:** | **Pequeño**, **Media** o **Grande** (aún sin función) | Pequeño |
| **Guardar tamaño de faceta con el documento** | (aún sin función) | desactivado |
| **Doble clic para editar mapas de bits** | activado: un doble clic en una imagen abre el [Editor de ajuste de imagen](08-bitmaps.md#dlg-image-adjust); desactivado: el doble clic solo selecciona | activado |
| **Mostrar la dirección de la curva al editar** | (aún sin función) | activado |
| **Marco de SuperClip** (grupo) | | |
| **Centrar automáticamente el contenido nuevo de marcos SuperClip:** | qué ocurre con los objetos que coloca en un marco SuperClip: **Si el contenido queda completamente fuera del marco** – solo entonces se desplaza al centro del marco; **Siempre** – siempre al centro; **Nunca** – el contenido conserva su posición | Si el contenido queda completamente fuera del marco |

Más información: SuperClip en el capítulo [Efectos](07-effekte.md).

### Ajustar a objetos {#opt-ws-snap}

Cómo encajan los puntos en otros objetos y en la página al dibujar, mover y escalar. **Ver > Ajustar a > Configuración …** abre esta página directamente.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Activar Ajustar a objetos (Alt+Z)** | activa o desactiva el ajuste a objetos, como **Ver > Ajustar a > Objetos** (`Alt+Z`) | activado |
| **Radio de ajuste:** | área de captura en píxeles de pantalla (1–50): así de cerca debe llegar un punto para que encaje | 10 píxeles |
| **Mostrar las marcas de posición de ajuste** | muestra un pequeño cuadrado en el punto de ajuste | activado |
| **Sugerencia en pantalla** | escribe junto al punto de ajuste a qué se ajusta el punto | activado |
| **Ajustar a página** | ajuste a la página, como **Ver > Ajustar a > Página** | desactivado |
| Lista de modos de ajuste | las marcas de verificación determinan a qué se ajustan los puntos. Se pueden activar y desactivar **Nodo**, **Borde** y **Centro**. **Intersección**, **Punto medio**, **Cuadrante**, **Tangente** y **Perpendicular** están atenuados (aún sin función). **Línea de base del texto** está atenuada, pero funciona: si mueve un texto, el principio y el final de sus líneas de base encajan. | todos activados |
| **Seleccionar todo** / **Deseleccionar todo** | pone o quita todas las marcas de verificación de la lista | |

Más información: [Ajuste](04-objekte.md#snapping).

### Guías dinámicas {#opt-ws-dynamic-guides}

Las guías dinámicas son líneas guía temporales que, al dibujar y mover, surgen con ángulos fijos a partir de los nodos y los centros de otros objetos.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Activar Guías dinámicas (Alt+Mayús+D)** | activa o desactiva las guías, como **Ver > Ajustar a > Guías dinámicas** | desactivado |
| **Ajustar a marcas de graduación** | a lo largo de una guía dinámica, el punto encaja en pasos de **Espaciado de marcas de graduación:** | activado |
| **Sugerencia de ángulo en pantalla** | la indicación en el punto de ajuste muestra el ángulo de la guía | activado |
| **Espaciado de marcas de graduación:** | distancia de paso a lo largo de la guía (0.1–100 mm) | 2.5 mm |
| **Sugerencia de distancia en pantalla** | la indicación muestra la distancia al punto de partida en mm | activado |
| Lista de ángulos | las marcas de verificación determinan con qué ángulos surgen las guías: 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **Extender a lo largo del segmento** | (aún sin función) | activado |

Más información: [Ajuste](04-objekte.md#snapping), [Líneas guía](11-seiten-ebenen.md#guides).

### Guías de alineación {#opt-ws-alignment-guides}

Las guías de alineación aparecen al mover en cuanto los bordes o los centros del objeto arrastrado quedan alineados con los de otros objetos.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Guías de alineación activadas (Alt+Mayús+A)** | activa o desactiva las guías, como **Ver > Ajustar a > Guías de alineación** | desactivado |
| **Color:** | color de las líneas; un clic abre la selección de color | Magenta (#ff00ff) |
| **Mostrar guías de alineación para:** | **Cuadro delimitador de un grupo**: un grupo cuenta como un todo; **Objetos individuales de un grupo**: cada objeto de un grupo genera sus propias líneas | Cuadro delimitador de un grupo |
| **Alineación de borde con centro** | también los centros de los objetos generan líneas, no solo sus bordes | activado |
| **Usar los márgenes como guías de alineación** | líneas adicionales a la distancia **Margen:** por fuera de los bordes de los objetos | desactivado |
| **Margen:** | distancia de estas líneas de margen a los bordes de los objetos (0–100 mm) | 5.0 mm |
| **Mostrar para:** | **Solo márgenes**: solo las líneas de margen; **Márgenes y objeto**: las líneas de margen y los bordes del objeto | Márgenes y objeto |
| **Mostrar distancias iguales** | al mover y al cambiar el tamaño, muestra las distancias iguales a los vecinos con su medida y ajusta el objeto a ellas; al mover, también al centro de la página. Se aplica con independencia de **Guías de alineación activadas**, en ambas perspectivas. | activado |

Más información: [Ajuste](04-objekte.md#snapping).

### Advertencias {#opt-ws-warnings}

Prevista para activar y desactivar mensajes de advertencia concretos. La lista está atenuada.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Mostrar advertencias para:** (lista con marcas de verificación) | Entradas: Aplicar transparencia a un color directo, Relleno de patrón no en modo RGB, Mapas de bits duotono, Aplicación de efectos de lente, Distorsión demasiado compleja, Máscara suave, Efectos en texto con gráficos, Pegado e importación de texto, Importación de páginas enfrentadas, El formato de archivo de destino solo admite páginas simples, Modificación de líneas guía existentes (aún sin función) | todas activadas |

### Scripts {#opt-ws-scripts}

La página lleva el título «Scripts (JavaScript)» y establece dónde están sus scripts y cuánto tiempo puede ejecutarse un script.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Carpeta de scripts:** | carpeta con sus scripts. Vacío = carpeta `Skripte` en la carpeta de datos del programa; la ruta exacta aparece debajo del campo. | vacío |
| **Cancelar script tras:** | límite de tiempo para una ejecución de un script (1–3600 segundos) | 30 segundos |

Los scripts son JavaScript (ECMAScript 7) y trabajan con el documento a través del objeto `tg`. Cada ejecución es un paso de deshacer; si se produce un error, el documento no cambia. Los scripts no tienen acceso a archivos ni a la red. Más información: [Ventana acoplable Scripts](14-skripte.md#docker-script).

### Guardar {#opt-ws-save}

Copia de seguridad automática y copia de seguridad al guardar.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Copia de seguridad automática** (grupo) | | |
| **Hacer copia de seguridad automáticamente** | guarda periódicamente los documentos modificados como `AutoBackup_of_<nombre>.vek` | activado |
| **cada (minutos):** | intervalo entre las copias: 1, 2, 5, 10, 15, 20, 30, 45 o 60 minutos | 20 |
| **Carpeta predeterminada:** | dónde se guardan las copias: **Carpeta temporal del usuario** o **Carpeta específica** (la del campo **Carpeta:**); si esa carpeta no existe, TANGENTA usa la carpeta temporal | Carpeta temporal del usuario |
| **Carpeta:** | carpeta para **Carpeta específica** | vacío |
| **Examinar …** | elige la carpeta y pone **Carpeta predeterminada:** en **Carpeta específica** | |
| **Guardar texto en una versión anterior** (grupo) | | |
| **Conservar la apariencia del texto** / **Mantener el texto editable** | (aún sin función) | Conservar la apariencia del texto |
| **Preguntar antes de guardar** | (aún sin función) | activado |
| **Crear copia de seguridad al guardar** | antes de sobrescribir, coloca la versión anterior como `Backup_of_<nombre de archivo>` en la misma carpeta | activado |

Más información: sección «Copias de seguridad» del capítulo [Primeros pasos](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Ajustes para la vectorización de imágenes.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Calco rápido:** | tipo de imagen para **Mapas de bits > Calco rápido** (sin cuadro de diálogo): **Último utilizado** toma el tipo de imagen elegido por última vez en el cuadro de diálogo SuperTrace (al principio, Logotipo); de forma fija se pueden elegir **Dibujo lineal**, **Logotipo**, **Logotipo detallado**, **Imágenes prediseñadas**, **Imagen de baja calidad** e **Imagen de alta calidad** | Último utilizado |
| **Rendimiento (mejor rendimiento … mayor calidad):** | control deslizante 0–100: antes de vectorizar, TANGENTA reduce la imagen de modo que su lado más largo mida como máximo entre 400 (control del todo a la izquierda) y 1600 píxeles (del todo a la derecha). A la izquierda es más rápido; a la derecha, más preciso. Se aplica al Calco rápido y al cuadro de diálogo SuperTrace. | 50 |
| **Fusión de colores:** | qué color produce **Fusionar** en la pestaña **Colores** del cuadro de diálogo SuperTrace: **Fusión de colores promedio** (media de los colores, ponderada por el número de píxeles) o **Fusionar con el primer color seleccionado** | Fusión de colores promedio |

Más información: [SuperTrace y Calco rápido](08-bitmaps.md#dlg-trace), [Vectorizar un logotipo o un boceto](18-ablaeufe.md#workflow-trace).

### Complementos {#opt-ws-plugins}

Prevista para carpetas con extensiones. Toda la página está atenuada.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Carpeta de complementos:** (lista) | (aún sin función) | vacío |
| **Añadir …** / **Quitar** | (aún sin función) | |

### Texto > Marcos de texto de párrafo {#opt-text-frames}

Cómo aparecen en pantalla los marcos de texto de párrafo.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Mostrar vínculos entre marcos de texto** | en los marcos de texto de párrafo vinculados, muestra la conexión de un marco a otro | activado |
| **Mostrar marcos de texto** | muestra con línea discontinua el marco del texto de párrafo, solo en pantalla; en rojo si el texto no cabe en el (último) marco | activado |
| **Ampliar y reducir los marcos de texto de párrafo para encajar el texto** | (aún sin función) | desactivado |
| **Al editar, aplicar el formato de marco de texto a:** | **todos los marcos vinculados**, **solo los marcos seleccionados** o **marcos seleccionados y siguientes** (aún sin función) | marcos seleccionados y siguientes |
| **Hacer compatibles con la web todos los marcos de texto de párrafo nuevos** | (aún sin función) | desactivado |

Más información: texto de párrafo en el capítulo [Texto](06-text.md).

### Texto > Fuentes {#opt-text-fonts}

Qué fuentes muestra la lista de fuentes y cómo.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Contenido de la lista de fuentes** (grupo) | | |
| **Mostrar fuentes TrueType** | la lista contiene las fuentes de contorno escalables (TrueType y OpenType) | activado |
| **Mostrar símbolos TrueType** | la lista contiene también las fuentes de símbolos | activado |
| **Mostrar fuentes Type 1** | (aún sin función) | activado |
| **Mostrar símbolos Type 1** | (aún sin función) | activado |
| **Mostrar solo las fuentes del documento** | la lista muestra solo las fuentes que ya aparecen en los textos y las tablas del documento | desactivado |
| **Menú desplegable con muestra de fuente junto a la lista de fuentes** | (aún sin función) | desactivado |
| **Menú desplegable con los estilos de fuente disponibles** | (aún sin función) | activado |
| **Usar la propia fuente para mostrar el nombre de la fuente** | la lista muestra cada nombre de fuente en su propia fuente | activado |
| **Número de fuentes usadas recientemente:** | este número de fuentes usadas por última vez aparece arriba del todo en la lista (0–20) | 5 |
| **Correspondencia de fuentes:** | **No usar el catálogo de fuentes** o **Usar el catálogo de fuentes al abrir** (aún sin función) | Usar el catálogo de fuentes al abrir |
| **Correspondencia de fuentes PANOSE …** | (aún sin función) | |

> **Consejo:** Si el documento está vinculado a un CI que no permite fuentes ajenas al CI, la lista muestra solo las fuentes del CI, independientemente de estos ajustes (véase [Bloqueos y reglas](17-ci-projekte.md#ci-rules)).

### Texto > Revisión ortográfica {#opt-text-spelling}

Cómo muestra TANGENTA los errores ortográficos y qué sugiere.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Revisar la ortografía automáticamente** | al editar, subraya en rojo las palabras desconocidas | activado |
| **Visibilidad de errores:** | **Mostrar errores en todos los marcos de texto**: también en los demás textos; **Mostrar errores solo en el marco de texto seleccionado**: solo en el texto que está editando | Mostrar errores solo en el marco de texto seleccionado |
| **Mostrar (sugerencias ortográficas):** | número máximo de sugerencias en el menú contextual y en el cuadro de diálogo Revisión ortográfica (1–50) | 10 |
| **Añadir correcciones a Corrección rápida** | si elige una sugerencia en el menú contextual, la corrección se añade como entrada `incorrecto=correcto` al **Texto de reemplazo:** de Corrección rápida | desactivado |
| **Mostrar errores ignorados** | las palabras que ha pasado por alto con **Ignorar todo** siguen subrayadas en gris | activado |

El diccionario se rige por el idioma de [Texto > Corrección rápida](#opt-text-quickcorrect). Un clic derecho en una palabra subrayada en rojo muestra sugerencias; **Texto > Revisión ortográfica …** (`Ctrl+F12`) revisa todo el documento. Más información: [Revisar la ortografía](06-text.md#dlg-spell).

### Texto > Corrección rápida {#opt-text-quickcorrect}

Corrección rápida mejora el texto mientras escribe.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Poner en mayúscula la primera letra de las oraciones** | pone en mayúscula la primera letra después del final de una oración | desactivado |
| **Corregir dos mayúsculas iniciales consecutivas** | «TAngenta» se convierte en «Tangenta» | activado |
| **Escribir en mayúscula los nombres de los días** | los días de la semana empiezan con mayúscula | activado |
| **Crear hipervínculos automáticamente** | al escribir, convierte en [enlaces](04-objekte.md#links) las direcciones web (`www.…`, `https://…`) y las direcciones de correo electrónico en cuanto les sigue un espacio o el final del párrafo | activado |
| **Idioma:** | **Alemán (Suiza)**, **Alemán (Alemania)**, **Inglés** o **Francés**; determina también el diccionario de la revisión ortográfica | Alemán (Suiza) |
| **Cambiar las comillas rectas por comillas tipográficas** | al escribir, sustituye las comillas rectas por los caracteres de los cuatro campos de abajo | activado |
| **Usar comillas rectas después de números** | deja rectas las comillas que siguen directamente a una cifra (signos de pulgada y de minuto) | activado |
| **Simples: apertura** | carácter de la comilla simple de apertura | ‹ |
| **Simples: cierre** | carácter de la comilla simple de cierre | › |
| **Dobles: apertura** | carácter de la comilla doble de apertura | « |
| **Dobles: cierre** | carácter de la comilla doble de cierre | » |
| **Reemplazar texto al escribir** | al escribir, sustituye abreviaturas según la lista **Texto de reemplazo:** | activado |
| **Texto de reemplazo:** | entradas de la forma `antiguo=nuevo`, separadas por punto y coma o por una línea nueva, p. ej. `pej=p. ej.;atte=Atentamente` | vacío |

Más información: Corrección rápida en el capítulo [Texto](06-text.md).

### Caja de herramientas > Cota {#opt-tool-dimension}

Valores predeterminados para la cifra de cota de las cotas nuevas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Estilo:** | **Decimal** o **Fraccionario** | Decimal |
| **Precisión:** | decimales de la cifra de cota: `0`, `0.0`, `0.00` o `0.000` | 0.00 |
| **Unidades:** | unidad de la cifra de cota: mm, cm, m, in, pt, px, pc, km o ft | mm |
| **Prefijo:** | texto delante de la cifra de cota | vacío |
| **Sufijo:** | texto detrás de la cifra de cota | vacío |

La fuente y el contorno de la cota proceden de los valores predeterminados para texto artístico y para contornos. La escala de dibujo de **Documento > Reglas** se aplica también a la cifra de cota. Más información: [Cota](03-werkzeuge.md#tool-dimension), [Reglas](11-seiten-ebenen.md#rulers).

### Caja de herramientas > Reconocimiento de formas {#opt-tool-shape-recognition}

Ajuste para el Dibujo inteligente (`Shift+S`).

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Retardo:** | control deslizante 0.10–10.00 segundos: durante este tiempo puede seguir dibujando tras soltar el botón antes de que se reconozca la forma | 1.00 segundo |

Más información: Dibujo inteligente en [Dibujar curvas](03-werkzeuge.md#tool-curve).

### Caja de herramientas > Mano alzada/Bézier {#opt-tool-freehand}

Cómo se convierte un trazo a mano alzada en una curva. Los valores en píxeles son píxeles de pantalla.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Suavizado a mano alzada:** | control deslizante 0–100: cuánto se suaviza el trazo; más suavizado produce menos nodos | 50 |
| **Umbral de esquina:** | a partir de qué quiebro se conserva una esquina (1–10 píxeles); los valores más pequeños producen más esquinas | 5 píxeles |
| **Umbral de línea recta:** | cuánto puede apartarse la curva del trazo dibujado (1–10 píxeles) | 5 píxeles |
| **Unión automática:** | si un trazo termina así de cerca de su principio o, al continuar una curva, de su otro extremo, la curva se cierra (0–20 píxeles) | 5 píxeles |

Más información: [Dibujar curvas](03-werkzeuge.md#tool-curve).

### Caja de herramientas > Herramienta Selección {#opt-tool-pick}

Comportamiento de la herramienta Selección.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Cursor en cruz** | muestra en la posición del ratón un cursor en cruz punteado sobre toda el área de dibujo | desactivado |
| **Tratar todos los objetos como rellenos** | un clic en el interior selecciona también los objetos sin relleno | activado |
| **Desplazamiento y transformación** (grupo) | | |
| **Redibujar objetos complejos** | al arrastrar, tras el **Retardo:** aparece el propio objeto en la nueva posición; antes, y sin esta opción, solo un contorno azul | activado |
| **Retardo:** | tiempo de espera para ello (0–10 segundos) | 0.5 segundos |
| **Teclas Ctrl y Mayús** (grupo) | | |
| **Clásico: Ctrl = restringir, Mayús = cambiar desde el centro** | `Ctrl` restringe (mover solo en horizontal o en vertical, ángulo en pasos de [Restringir ángulo](#opt-ws-edit)), `Shift` cambia desde el centro; `Ctrl`+clic selecciona un objeto dentro de un grupo | seleccionado |
| **Estándar de Windows: Ctrl = duplicar/conservar el original, Mayús = restringir** | `Ctrl` al soltar deja una copia y mantiene el original en su sitio, `Shift` restringe, `Alt` cambia desde el centro | |

Más información: [Selección](03-werkzeuge.md#tool-pick).

### Caja de herramientas > Herramienta Elipse {#opt-tool-ellipse}

Valores predeterminados para las elipses nuevas. La barra de propiedades ajusta los mismos valores con la herramienta Elipse.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Elipse** / **Sector** / **Arco** | tipo de la elipse nueva: elipse cerrada, sector circular o arco abierto | Elipse |
| **Ángulo inicial:** | principio del sector y del arco (−360 a 360 grados) | 0.0 grados |
| **Ángulo final:** | final del sector y del arco (−360 a 360 grados) | 270.0 grados |
| **Sentido antihorario** / **Sentido horario** | dirección del ángulo inicial al ángulo final | Sentido antihorario |

Más información: [Elipse](03-werkzeuge.md#tool-ellipse).

### Caja de herramientas > Herramienta Borrador {#opt-tool-eraser}

Valores predeterminados para la herramienta Borrador.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Grosor:** | anchura de la punta del borrador (0.01–100 mm) | 1.00 mm |
| **Reducir automáticamente los nodos de los objetos resultantes** | los bordes de los objetos borrados reciben menos nodos; desactivado, siguen el trazo con más exactitud | activado |

Más información: [Recortar, Cuchillo, Borrador](03-werkzeuge.md#tool-crop).

### Caja de herramientas > Herramienta Rectángulo {#opt-tool-rectangle}

Valores predeterminados para los rectángulos nuevos.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Tipo de esquina:** | **Redondeada**, **Festoneada** o **Biselada** | Redondeada |
| **Esquinas del rectángulo:** | radio de esquina para las cuatro esquinas (0–1000 mm) | 0.0 mm |
| **Escalar esquinas** | si cambia el tamaño de un rectángulo, las esquinas crecen o se reducen con él; desactivado, conservan su radio. Se aplica a todos los rectángulos. | activado |

Más información: [Rectángulo](03-werkzeuge.md#tool-rectangle).

### Caja de herramientas > Herramienta Tabla {#opt-tool-table}

Valores predeterminados para las tablas nuevas y para la tecla Tab en las tablas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Filas:** | filas de una tabla nueva (1–99) | 3 |
| **Columnas:** | columnas de una tabla nueva (1–99) | 4 |
| **Al editar una tabla, la tecla Tab permite:** | **Insertar un carácter de tabulación en el texto** o **Pasar a la celda siguiente** | Pasar a la celda siguiente |
| **Orden de tabulación:** | **De izquierda a derecha, de arriba abajo** o **De derecha a izquierda, de arriba abajo** | De izquierda a derecha, de arriba abajo |

Más información: [Tabla](03-werkzeuge.md#tool-table).

### Caja de herramientas > Herramienta Conector {#opt-tool-connector}

Valores predeterminados para las líneas de conexión.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Usar los puntos de anclaje geométricos como puntos de ajuste** | los extremos de una línea de conexión encajan no solo en las esquinas, los puntos medios de los lados y el centro de un objeto, sino también en sus nodos | activado |
| **Distancia de las líneas a los objetos:** | distancia de la línea a los objetos conectados en las conexiones nuevas (0–100 mm); se puede cambiar por separado en la barra de propiedades | 8.0 mm |

Más información: [Conector](03-werkzeuge.md#tool-connector).

### Caja de herramientas > Relleno de malla {#opt-tool-mesh}

Valor predeterminado para la malla que se crea al hacer clic en un objeto con la herramienta Relleno de malla.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Número de columnas:** | columnas de la malla (1–50) | 2 |
| **Número de filas:** | filas de la malla (1–50) | 2 |

Más información: [Relleno de malla](03-werkzeuge.md#tool-mesh).

### Caja de herramientas > Cuchillo {#opt-tool-knife}

Qué ocurre con las partes que corta el cuchillo.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Mantener como un objeto** | las dos partes siguen siendo un solo objeto (una curva); desactivado, se crean dos objetos | desactivado |
| **Cerrar objeto automáticamente** | las partes se convierten en superficies cerradas; desactivado, quedan como curvas abiertas sin borde de corte | activado |

Más información: [Recortar, Cuchillo, Borrador](03-werkzeuge.md#tool-crop).

### Caja de herramientas > Papel milimetrado {#opt-tool-graph-paper}

Valor predeterminado para la herramienta Papel milimetrado; crea un grupo de rectángulos del mismo tamaño.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Número de celdas (anchura):** | celdas una al lado de otra (1–99) | 4 |
| **Número de celdas (altura):** | celdas una debajo de otra (1–99) | 3 |

Más información: [Polígono, Estrella, Espiral, Papel milimetrado](03-werkzeuge.md#tool-polygon).

### Caja de herramientas > Espiral {#opt-tool-spiral}

Valores predeterminados para las espirales nuevas; la barra de propiedades ajusta los mismos valores.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Simétrica** / **Logarítmica** | **Simétrica**: vueltas igual de anchas; **Logarítmica**: las vueltas se ensanchan hacia fuera | Simétrica |
| **Número de revoluciones:** | vueltas de la espiral (1–100) | 4 |
| **Expansión:** | control deslizante 1–100, solo para espirales logarítmicas: cuanto más alto, más deprisa se ensanchan las vueltas | 100 |

Más información: [Polígono, Estrella, Espiral, Papel milimetrado](03-werkzeuge.md#tool-polygon).

### Caja de herramientas > Cota angular {#opt-tool-angular-dimension}

Valores predeterminados para la cifra de cota de las cotas angulares nuevas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Precisión:** | decimales: `0`, `0.0`, `0.00` o `0.000` | 0.00 |
| **Unidades:** | **°** (grados), **Radianes** o **Gradianes** | ° |
| **Prefijo:** | texto delante de la cifra de cota | vacío |
| **Sufijo:** | texto detrás de la cifra de cota | vacío |

La fuente y el contorno proceden, como en la [Cota](#opt-tool-dimension), de los valores predeterminados para texto artístico y contornos. Más información: [Cota](03-werkzeuge.md#tool-dimension).

### Caja de herramientas > Zoom/Desplazamiento {#opt-tool-zoom}

Botón derecho del ratón, nivel de zoom 100 % y rueda del ratón.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Botón derecho del ratón para la herramienta Zoom:** | clic derecho con la herramienta Zoom: **Alejar** (la mitad de ampliación) o **Menú contextual** | Alejar |
| **Botón derecho del ratón para la herramienta 'Desplazamiento':** | lo mismo para la herramienta Desplazamiento: **Alejar** o **Menú contextual** | Alejar |
| **Zoom relativo a 1:1** | 100 % muestra la página a tamaño real, calculado a partir de la densidad de píxeles de la pantalla; desactivado, 100 % corresponde a una resolución de 96 ppp | activado |
| **Centrar el ratón al hacer zoom con la rueda del ratón** | tras cada paso de zoom con la rueda del ratón, el punto que está bajo el ratón pasa al centro de la ventana | desactivado |
| **Calibrar reglas …** | abre un cuadro de diálogo con una regla de 0 a 10 cm. Coloque una regla real contra la pantalla y ajuste el tamaño (10–400 %) hasta que coincidan los centímetros. Tras **OK** en ambos cuadros de diálogo, el valor se aplica a todos los documentos. | 100 % |

Más información: [Calibrar las reglas](11-seiten-ebenen.md#rulers), [Zoom y Desplazamiento](03-werkzeuge.md#tool-zoom).

### Personalización > Paleta de colores {#opt-palette}

Prevista para la presentación de la paleta de colores. Toda la página está atenuada.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Actualizar automáticamente la paleta del documento** | (aún sin función) | activado |
| **Número máximo de filas de la paleta cuando está acoplada:** | (aún sin función) | 1 |
| **Bordes anchos** | (aún sin función) | desactivado |
| **Muestras grandes** | (aún sin función) | desactivado |
| **Mostrar la casilla 'Sin color'** | (aún sin función) | activado |
| **Botón derecho del ratón:** | **Menú contextual** o **Establecer color de contorno** (aún sin función) | Establecer color de contorno |

### Personalización > Aplicación {#opt-application}

Prevista para una interfaz transparente. Toda la página está atenuada.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Hacer transparente la interfaz de usuario** | (aún sin función) | desactivado |
| **Barras de comandos** | (aún sin función) | desactivado |
| **Ventanas acoplables** | (aún sin función) | desactivado |
| **Interfaz de usuario con información de color** | (aún sin función) | desactivado |
| **Nivel de transparencia:** | (aún sin función) | 0 % |

**Otras páginas del espacio de trabajo** se describen en detalle en otros capítulos:

- **Personalización > Barras de comandos**: [Barras de herramientas propias](13-anpassen.md#dlg-customize-toolbars)
- **Personalización > Comandos**: [Cambiar los atajos de teclado](13-anpassen.md#dlg-shortcuts)

## Documento

Estos ajustes pertenecen al documento actual y se guardan con él; otro documento tiene sus propios valores.

### General {#opt-doc-general}

Configuración básica, modo de vista y distancia de duplicado del documento.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Configuración básica** (grupo) | | |
| **Rellenar curvas abiertas** | también las curvas abiertas muestran su relleno; desactivado, TANGENTA rellena solo las partes cerradas de una curva | desactivado |
| **Convertir automáticamente todos los mapas de bits para los efectos de mapa de bits** | (aún sin función) | activado |
| **Modo de vista:** | **Borrador**, **Mejorada**, **Estructura alámbrica simple**, **Estructura alámbrica**, **Normal** o **Píxeles**, como los modos de vista del menú **Ver**; la impresión y la exportación se hacen siempre con la máxima calidad | Mejorada |
| **Distancia de duplicado** (grupo) | | |
| **Horizontal:** / **Vertical:** | desplazamiento de los duplicados y los clones respecto al original (−1000 a 1000 mm); el mismo valor que en la barra de propiedades cuando no hay nada seleccionado | 5.00 mm / 5.00 mm |
| **Colores** (grupo) | | |
| **Modo de color predeterminado:** | **RGB** o **CMYK** (aún sin función) | RGB |

TANGENTA trabaja en RGB; las imágenes en color se procesan internamente con 16 bits por canal. Encontrará más información sobre los modos de vista en el capítulo [La interfaz](02-oberflaeche.md).

### Tamaño de página {#opt-doc-page-size}

Tamaño, orientación, resolución y sangrado de las páginas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Tamaño y orientación** (grupo) | | |
| **Tamaño:** | **Personalizado**, **A3**, **A4**, **A5**, **A6**, **Letter** o **Legal**; un formato establece la anchura y la altura y conserva la orientación vertical u horizontal | formato de la página actual |
| **Anchura:** / **Altura:** | medidas de la página (1–10000 mm); si no corresponden a ningún formato, **Tamaño:** pasa a **Personalizado** | medidas de la página actual |
| **Vertical** / **Horizontal** | intercambia la anchura y la altura si es necesario | |
| **Aplicar el tamaño solo a la página actual** | el nuevo tamaño se aplica solo a la página actual; sin la marca de verificación, a todas las páginas | desactivado |
| **Mostrar borde de página** | dibuja en pantalla un marco alrededor de la página | activado |
| **Añadir marco de página** | crea de inmediato (no solo con **OK**) un rectángulo exactamente del tamaño de la página actual y situado sobre ella | |
| **Resolución** (grupo) | | |
| **Resolución de representación:** | resolución para la exportación de mapas de bits y para imágenes RAW sin resolución propia (72–2400 DPI); también es el valor predeterminado de **Convertir en mapa de bits** | 300 DPI |
| **Sangrado** (grupo) | | |
| **Sangrado:** | anchura del sangrado alrededor de la página (0–100 mm); se aplica a la visualización de abajo y al valor preestablecido de líneas guía **Área de sangrado** | 0.0 mm |
| **Mostrar área de sangrado** | muestra el sangrado en pantalla como una línea roja discontinua alrededor de la página | desactivado |

Más información: [Páginas](11-seiten-ebenen.md#pages), [PDF listo para la imprenta](18-ablaeufe.md#workflow-print-pdf).

### Diseño {#opt-doc-layout}

Cómo se colocan las páginas en los pliegos, cómo aparecen las páginas enfrentadas y cómo ordena las páginas la vista de varias páginas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Diseño:** | **Página completa** (una página por hoja), **Libro** y **Folleto** (2 páginas una al lado de otra), **Tarjeta de mesa** (2 una debajo de otra), **Plegado lateral** y **Plegado superior** (4 cada uno), **Plegado paralelo** (3 una al lado de otra). Debajo aparecen la anchura y la altura de una página y cuántas páginas caben en una hoja; al lado, una vista previa del pliego. Con **OK**, cada página adopta el tamaño de un campo del pliego; al imprimir, TANGENTA distribuye las páginas en los pliegos. | Página completa |
| **Páginas enfrentadas** | muestra junto a la página actual su página compañera, solo en pantalla; un clic en la segunda página la convierte en la página actual | desactivado |
| **Libro: imprimir en ambas páginas los objetos que cruzan el lomo** | los objetos que sobrepasan el lomo aparecen también en la página vecina, en el PDF y en la impresión | desactivado |
| **Comenzar en:** | reparto de las páginas enfrentadas: **Página derecha** – la página 1 queda sola a la derecha, luego siguen 2 y 3, 4 y 5 …; **Página izquierda** – 1 y 2, 3 y 4 … | Página derecha |
| **Vista de varias páginas** (grupo) | | |
| **Mostrar todas las páginas a la vez** | activa la vista de varias páginas, como **Ver > Vista de varias páginas** | desactivado |
| **Disposición:** | **Cuadrícula**, **Horizontal** o **Vertical** | Cuadrícula |
| **Columnas:** | páginas por fila en la cuadrícula (1–50) | 4 |
| **Espaciado entre páginas:** | espacio entre las páginas (0–1000 mm) | 40.0 mm |

Más información: vista de varias páginas en el capítulo [Páginas, capas y líneas guía](11-seiten-ebenen.md), [Vista de libro](11-seiten-ebenen.md#book-view), [Imprimir](12-dateien.md#dlg-print), [Cuadernillo con grapado a caballete](18-ablaeufe.md#workflow-booklet).

### Fondo {#opt-doc-background}

Un color o una imagen como fondo de todas las páginas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Sin fondo** / **Sólido** / **Mapa de bits** | tipo de fondo: ninguno (la página queda blanca), un color o una imagen | Sin fondo |
| **Color:** | color para **Sólido**; un clic abre la selección de color | Blanco (#ffffff) |
| **Mapa de bits:** | muestra el archivo de imagen elegido; «(incrustado)» si la imagen está dentro del documento | vacío |
| **Examinar …** | elige una imagen (PNG, JPEG, TIFF, BMP, WebP) y cambia a **Mapa de bits** | |
| **Origen:** | **Vinculado**: el documento recuerda la ruta del archivo de imagen; **Incrustado**: con **OK**, la imagen pasa al documento y se guarda con él | Incrustado |
| **Tamaño personalizado (si no, tamaño predeterminado, en mosaico)** | la imagen se coloca en mosaico con el tamaño **H:** × **V:**; sin la marca de verificación, con su tamaño estándar (según la resolución del archivo de imagen; sin indicación, 96 ppp) | desactivado |
| **H:** / **V:** | anchura y altura de un mosaico (0–10000 mm) | 0.0 mm |
| **Mantener relación de aspecto** | con **Tamaño personalizado**: **V:** sigue a **H:** en la relación de aspecto del archivo de imagen (V es entonces solo indicativo), la imagen no se deforma | activado |
| **Imprimir y exportar el fondo** | el fondo aparece también en la impresión y en la exportación; desactivado, solo en pantalla | activado |

### Líneas guía {#opt-doc-guides}

La página **Líneas guía** activa y desactiva las líneas guía y establece sus colores. Las subpáginas contienen las listas de las líneas guía individuales.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Mostrar líneas guía** | como **Ver > Líneas guía** | activado |
| **Ajustar a líneas guía** | como **Ver > Ajustar a > Líneas guía** | desactivado |
| **Color predeterminado de las líneas guía:** | color de las líneas guía | Azul (#0000ff) |
| **Color predeterminado para las líneas guía preestablecidas:** | color de las líneas guía de [Valores preestablecidos](#opt-doc-guides-presets) | Verde (#008000) |

Más información: [Líneas guía](11-seiten-ebenen.md#guides).

### Líneas guía > Horizontal {#opt-doc-guides-horizontal}

Crear, mover y eliminar líneas guía horizontales con valores numéricos. Los cambios en la lista se aplican con **OK**.

| Campo | Efecto | Predeterminado |
|---|---|---|
| Campo de posición | posición de la línea guía en mm, medida desde el borde superior de la página | |
| **Solo esta página** | la línea guía se aplica solo a la página actual; si no, a todas las páginas; en ese caso, la lista muestra «(solo esta página)» | desactivado |
| Lista | todas las líneas guía horizontales; un clic en una entrada pasa sus valores a los campos | |
| **Añadir** | crea una línea guía con los valores introducidos | |
| **Mover** | asigna los valores introducidos a la línea guía seleccionada | |
| **Eliminar** | elimina la línea guía seleccionada | |
| **Eliminar todo** | elimina todas las líneas guía horizontales | |
| **Mostrar líneas guía** / **Ajustar a líneas guía** | como en la página [Líneas guía](#opt-doc-guides) | activado / desactivado |

### Líneas guía > Vertical {#opt-doc-guides-vertical}

Crear, mover y eliminar líneas guía verticales con valores numéricos. Los cambios en la lista se aplican con **OK**.

| Campo | Efecto | Predeterminado |
|---|---|---|
| Campo de posición | posición de la línea guía en mm, medida desde el borde izquierdo de la página | |
| **Solo esta página** | la línea guía se aplica solo a la página actual; si no, a todas las páginas; en ese caso, la lista muestra «(solo esta página)» | desactivado |
| Lista | todas las líneas guía verticales; un clic en una entrada pasa sus valores a los campos | |
| **Añadir** | crea una línea guía con los valores introducidos | |
| **Mover** | asigna los valores introducidos a la línea guía seleccionada | |
| **Eliminar** | elimina la línea guía seleccionada | |
| **Eliminar todo** | elimina todas las líneas guía verticales | |
| **Mostrar líneas guía** / **Ajustar a líneas guía** | como en la página [Líneas guía](#opt-doc-guides) | activado / desactivado |

### Líneas guía > Líneas guía (inclinadas) {#opt-doc-guides-slanted}

La subpágina **Líneas guía** contiene las líneas guía inclinadas. Los cambios en la lista se aplican con **OK**.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **X:** / **Y:** | un punto por el que pasa la línea guía, en mm desde el borde izquierdo o superior de la página, respectivamente | |
| **Ángulo:** | ángulo de la línea guía (−360 a 360 grados, en sentido antihorario) | |
| **Solo esta página** | la línea guía se aplica solo a la página actual; si no, a todas las páginas | desactivado |
| Lista | todas las líneas guía inclinadas como «(x, y) ángulo°»; un clic en una entrada pasa sus valores a los campos | |
| **Añadir**, **Mover**, **Eliminar**, **Eliminar todo** | como en [Horizontal](#opt-doc-guides-horizontal); **Eliminar todo** elimina todas las líneas guía inclinadas | |

Una línea guía horizontal o vertical aparece en la lista **Horizontal** o **Vertical**, respectivamente.

### Líneas guía > Valores preestablecidos {#opt-doc-guides-presets}

Conjuntos predefinidos de líneas guía para márgenes, columnas y cuadrículas.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Valores preestablecidos estándar** / **Valores preestablecidos del usuario** | si se aplican los conjuntos de la lista o los valores del grupo **Personalizado** | Valores preestablecidos estándar |
| Lista con marcas de verificación | **Márgenes de un centímetro**: a 10 mm hacia dentro de los bordes de la página; **Área de sangrado**: a la distancia del sangrado, por fuera de la página (sin sangrado, 3.175 mm); **Bordes de página**: sobre los bordes de la página; **Área imprimible**: 4.233 mm hacia dentro de los bordes de la página; **Boletín de tres columnas**: margen de 12.7 mm y tres columnas con 6.35 mm de separación; **Cuadrícula básica**: cada 25.4 mm en ambas direcciones; **Origen de la cuadrícula (esquina superior izquierda)**: una línea guía vertical y una horizontal que pasan por la esquina superior izquierda de la página. Con **Valores preestablecidos del usuario** solo cuenta la marca **Cuadrícula básica**. | todas desactivadas |
| **Personalizado** (grupo) | se aplica con **Valores preestablecidos del usuario** | |
| **Márgenes:** | líneas guía a esta distancia hacia dentro de los bordes de la página (0 = ninguna) | 12.70 mm |
| **Columnas:** | divide el área entre los márgenes en este número de columnas (1–50) | 3 |
| **Medianil:** | distancia entre las columnas | 5.00 mm |
| **Cuadrícula horizontal (con 'Cuadrícula básica'):** | solo si **Cuadrícula básica** está marcada: distancia entre las líneas verticales de la cuadrícula | 25.40 mm |
| **Cuadrícula vertical:** | también solo con **Cuadrícula básica**: distancia entre las líneas horizontales de la cuadrícula | 25.40 mm |
| **Aplicar valor preestablecido** | inserta en las listas las líneas guía del valor preestablecido elegido con los valores de esta página; se crean con **OK**, **Cancelar** las descarta | |

### Guardar {#opt-doc-save}

Prevista para optimizar el archivo guardado. Todos los campos están atenuados.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Guardar intercambio de presentación (CMX)** | (aún sin función) | desactivado |
| **Optimización de archivos:** | | |
| **Usar compresión de mapas de bits** | (aún sin función) | activado |
| **Usar compresión de objetos gráficos** | (aún sin función) | activado |
| **Patrones de relleno:** | **Guardar los patrones de relleno con el archivo** o **Regenerar los patrones de relleno al abrir el archivo** (aún sin función) | Guardar los patrones de relleno con el archivo |
| **Mezclas y extrusiones:** | **Guardar con el archivo** o **Reconstruir al abrir el archivo** (aún sin función) | Reconstruir al abrir el archivo |

Los archivos de TANGENTA (`.vek`) son archivos ZIP; las imágenes se guardan en ellos sin cambios.

### Exportación HTML {#opt-doc-html}

Prevista para **Archivo > Publicar en la web: HTML …**. Todos los campos están atenuados.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Tolerancia de posición:** | (aún sin función) | 0 |
| **Espacio en blanco en la imagen:** | (aún sin función) | 100 |
| **Posicionar espacio en blanco:** | (aún sin función) | 4 |
| **Mapa de imagen: cliente** | (aún sin función) | activado |
| **Mapa de imagen: servidor** | (aún sin función) | desactivado |
| **NCSA** / **CERN** | (aún sin función) | NCSA |

**Otras páginas del área Documento** se describen en detalle en otros capítulos:

- **Etiqueta**: [Etiquetas](12-dateien.md#labels)
- **Cuadrícula**: [Cuadrícula](11-seiten-ebenen.md#grid)
- **Reglas**: [Reglas](11-seiten-ebenen.md#rulers)

## Global

Ajustes para todo el programa. Se guardan para su usuario.

### Imprimir {#opt-print}

Valores predeterminados para **Archivo > Imprimir …** y **Archivo > Vista previa de impresión …**.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Estilo de impresión predeterminado:** | por ahora, una sola entrada: **Predeterminado de TANGENTA** | Predeterminado de TANGENTA |
| **Imprimir solo la página actual de forma predeterminada** | el cuadro de diálogo de impresión selecciona desde el principio la página actual y la vista previa de impresión muestra solo la página actual | desactivado |

Las etiquetas (**Documento > Etiqueta**) y los diseños como **Libro** se distribuyen en los pliegos al imprimir. Más información: [Imprimir](12-dateien.md#dlg-print), [Imprimir en su propia impresora](18-ablaeufe.md#workflow-print).

### Imprimir > Compatibilidad del controlador {#opt-print-driver}

Cómo llega el pliego al papel de la impresora.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Todo el texto como gráficos** | (aún sin función) | desactivado |
| **Usar recorte por software para los rellenos** | (aún sin función) | desactivado |
| **Enviar mapas de bits en bloques de 64 KB** | (aún sin función) | desactivado |
| **Enviar curvas Bézier y líneas al controlador** | (aún sin función) | desactivado |
| **Enviar bandas al controlador** | (aún sin función) | desactivado |
| **La impresora puede ajustar los tamaños de página del documento** | TANGENTA ajusta el papel de la impresora al tamaño del pliego; desactivado, centra el pliego en el papel configurado y lo reduce si es necesario | desactivado |

El texto siempre se imprime como curvas; los demás interruptores afectan a controladores de impresora antiguos de Windows y no tienen efecto en TANGENTA.

### Efectos de mapa de bits {#opt-bitmap-effects}

Valores predeterminados para los cuadros de diálogo con vista previa de **Efectos > Ajustar** y **Efectos > Corrección**.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Modo de vista previa al abrir:** | con qué empieza la vista previa: **Pantalla completa** y **Solo resultado** muestran el resultado, **Antes/después** el original a la izquierda y el resultado a la derecha, **Último utilizado** la vista que eligió por última vez en uno de estos cuadros de diálogo | Último utilizado |
| **Mostrar los últimos valores usados en los campos de entrada** | los controles de un cuadro de diálogo empiezan con los valores que aplicó allí por última vez con **OK** | desactivado |

En cada cuadro de diálogo se puede cambiar la vista previa debajo de la imagen. Más información: sección «Cuadros de diálogo con vista previa» del capítulo [Mapas de bits](08-bitmaps.md).

### Filtros {#opt-filters}

Resumen de los formatos que TANGENTA puede importar.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Restablecer** | (aún sin función) | |

TANGENTA puede importar todos los formatos de imagen de Qt (PNG, JPEG, TIFF de 16 bits, WebP, GIF, BMP …) y datos RAW de cámara (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). Más información: [Formatos de archivo](12-dateien.md#formats).

### Filtros > Asociar {#opt-associate}

Qué tipos de archivo están asociados con TANGENTA en Windows.

| Campo | Efecto | Predeterminado |
|---|---|---|
| Lista con marcas de verificación: **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (datos sin procesar de Nikon)**, **PNG** | Si cambia las marcas de verificación, TANGENTA vuelve a registrar los tipos de archivo con **OK**. Después, los archivos VEK se abren en TANGENTA con un doble clic; los demás tipos aparecen en el Explorador en «Abrir con», sin reemplazar el programa predeterminado actual. | solo VEK |

En macOS y Linux la lista está atenuada: allí el paquete de la aplicación o el archivo de escritorio (`tangenta.desktop`), respectivamente, asocia los tipos de archivo; en macOS, el Finder elige otros programas en **Obtener información > Abrir con**.

### Color {#opt-color}

Prevista para colores planos. Todos los campos están atenuados.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Paleta de colores planos predeterminada:** | (aún sin función) | Ninguna (solo RGB) |
| **Colores PANTONE:** | (aún sin función) | Ninguno |
| **Mostrar el cuadro de diálogo 'Seleccionar paleta de colores'** | (aún sin función) | activado |

### Búsqueda de imágenes {#opt-image-search}

Claves de API para los archivos de imágenes de la búsqueda de imágenes. Wikimedia Commons, Openverse e Icons8 (PNG pequeños) funcionan sin clave. Un campo vacío significa que no se consulta ese archivo. Las claves se quedan en local, en los ajustes de su usuario, y permanecen ocultas también mientras escribe; la información sobre herramientas de cada campo indica de dónde se obtiene la clave.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Icons8:** | clave de developers.icons8.com; con ella se obtienen iconos en SVG en lugar de solo PNG pequeños | vacío |
| **Magnific / Flaticon:** | clave de magnific.com/developers/dashboard; Flaticon usa la misma clave. Magnific factura la interfaz por separado de la suscripción. | vacío |
| **Pixabay:** | clave de la cuenta de Pixabay, en «Documentación → API» | vacío |
| **Unsplash:** | «Access Key» de una aplicación de unsplash.com/oauth/applications | vacío |
| **Pexels:** | clave de pexels.com/api | vacío |
| **Adobe Stock:** | clave de Adobe Developer Console; solo vistas previas con marca de agua | vacío |
| **Getty Images:** | clave de developers.gettyimages.com; solo vistas previas con marca de agua | vacío |
| **iStock:** | clave propia, interfaz como la de Getty; solo vistas previas con marca de agua | vacío |
| **Probar** (junto a cada campo) | comprueba la clave del campo, aunque todavía no esté guardada, con una pequeña búsqueda de prueba, sin descargar nada; el resultado aparece debajo con ✔ o ✘ | |

Más información: [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

Con qué calcula el trazador de rayos los objetos 3D.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Calcular con:** | **Automático** usa el método más rápido que funcione en este equipo; de forma fija se pueden elegir **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal** y **CPU**. La CPU funciona siempre y calcula la misma imagen, solo que más despacio. | Automático |
| **Comprobar tarjetas gráficas** | muestra debajo qué métodos de cálculo encuentra TANGENTA en este equipo | |

Más información: [3D real](07-effekte.md#docker-3d).

### Búsqueda web {#opt-web-search}

Con qué busca el Asistente de IA en la web.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Servicio de búsqueda:** | **SearXNG (servidor propio)**, un metabuscador libre en un servidor propio, o **Brave Search API**, un servicio con clave propia | SearXNG (servidor propio) |
| **Dirección de SearXNG:** | dirección de su servidor SearXNG; en su `settings.yml` debe figurar la entrada `json` en `search > formats` | `http://127.0.0.1:8888` |
| **Clave de SearXNG (si se requiere):** | solo es necesaria si su servidor la exige; oculta | vacío |
| **Clave de Brave:** | clave de api-dashboard.search.brave.com (con cuota gratuita); oculta | vacío |
| **Probar** | comprueba el servicio de búsqueda elegido con los valores del cuadro de diálogo, aunque todavía no estén guardados; el resultado aparece debajo con ✔ o ✘ | |

Más información: [Asistente de IA](09-ki.md#docker-ai).

**Otras páginas del área Global** se describen en detalle en otros capítulos:

- **Plantillas**: [Carpetas de plantillas](12-dateien.md#template-folders)
- **Factura QR**: [Factura QR](13-anpassen.md#dlg-options-qrbill)
- **IA**: [Cuentas de IA](09-ki.md#dlg-ai-accounts)
- **MCP**: [Interfaz MCP para programas externos](09-ki.md#dlg-mcp)
