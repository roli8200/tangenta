# Herramientas

Este capítulo describe todas las herramientas de la **Caja de herramientas** del borde izquierdo de la ventana: qué hacen, cómo se manejan con el ratón y las teclas modificadoras y qué ajustes ofrece para ellas la barra de propiedades.

[Vídeo: Fundamentos de TANGENTA para principiantes – todas las herramientas importantes en un curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## La caja de herramientas

<!-- Imagen: caja de herramientas con un menú desplegable abierto -->

- Un botón con un pequeño triángulo es un **menú desplegable**: haga clic en el triángulo o mantenga pulsado el botón del ratón para ver las demás herramientas del grupo. El botón muestra entonces la última herramienta elegida.
- La mayoría de las herramientas tienen un atajo de teclado (véase la tabla). Puede asignar más atajos en **Herramientas > Opciones …**, en los comandos del grupo «Caja de herramientas».
- En el área de dibujo, `Space` cambia entre **Selección** y la última herramienta de dibujo utilizada (Rectángulo, Elipse, Polígono, Estrella, Estrella compleja, Espiral, Papel milimetrado, Mano alzada, Línea de 2 puntos, Bézier, Medios artísticos).
- La **barra de propiedades** de la parte superior se adapta a la herramienta activa y a la selección. La mayoría de los ajustes se aplican a los objetos nuevos y, si hay algo seleccionado, también a la selección.
- Abajo del todo en la caja de herramientas, el botón **Búsqueda de imágenes** abre la búsqueda de fotos e iconos gratuitos (véase [Búsqueda de imágenes](10-bildersuche.md)). No es una herramienta.

| Herramienta | Tecla |
|---|---|
| Selección | `Space` (alternar) |
| Forma | `F10` |
| Borrador | `X` |
| Zoom / Desplazamiento | `Z` / `H` |
| Mano alzada | `F5` |
| Medios artísticos | `I` |
| Dibujo inteligente | `Shift+S` |
| Rectángulo / Elipse | `F6` / `F7` |
| Polígono / Papel milimetrado / Espiral | `Y` / `D` / `A` |
| Texto | `F8` |
| Relleno interactivo / Relleno de malla | `G` / `M` |

## Selección {#tool-pick}

Con la herramienta **Selección** se seleccionan, mueven, escalan, giran e inclinan objetos.

- **Haga clic** en un objeto para seleccionarlo; `Shift`+clic lo añade a la selección o lo quita de ella.
- `Ctrl`+clic selecciona un solo objeto dentro de un grupo sin desagruparlo (no con la asignación de teclas «Estándar de Windows», en la que `Ctrl` duplica al arrastrar).
- **Arrastrar en una zona vacía** traza un marco de selección. Solo se seleccionan los objetos que quedan completamente dentro del marco. Con `Shift`, se añaden a la selección existente.
- **Arrastrar un objeto** mueve la selección. Mientras arrastra, el original permanece en su sitio y la nueva posición aparece como contorno azul.
- Los **tiradores de esquina** escalan proporcionalmente; los **tiradores laterales**, solo en una dirección.
- Un **segundo clic** en la selección cambia al modo de rotación e inclinación: los tiradores de esquina giran alrededor del centro de rotación ⊙ (desplazable) y los tiradores laterales inclinan.
- `Esc` anula la selección. Un doble clic en un texto lo abre con la herramienta Texto.

| Modificador | Efecto |
|---|---|
| `Ctrl` al mover | solo en horizontal o en vertical |
| `Shift` al escalar | desde el centro |
| `Ctrl` al escalar | en pasos del 100 % (arrastrado más allá del lado opuesto: reflejo) |
| `Ctrl` al girar | en pasos de 15° |
| clic derecho al arrastrar | el original se queda y al soltar se crea una copia |
| `Space` al arrastrar | estampa una copia de inmediato y sigue arrastrando |

Haga clic en un objeto con el **botón derecho del ratón** para abrir el menú contextual. Si en cambio arrastra con el botón derecho pulsado, al soltar aparece un menú: **Mover aquí**, **Copiar aquí**, **Copiar relleno aquí**, **Copiar contorno aquí**, **Copiar todas las propiedades aquí**, **SuperClip dentro** o **Cancelar**.

Sin nada seleccionado, la barra de propiedades muestra la página (tamaño de papel, orientación, unidades, distancia de desplazamiento y de duplicado); con una selección, muestra posición, tamaño, escala, ángulo de rotación, reflejo y los campos del tipo de objeto. Todo lo demás sobre seleccionar y transformar está en el capítulo [Objetos](04-objekte.md).

> **Consejo:** En **Herramientas > Opciones …**, página **Espacio de trabajo > Caja de herramientas > Herramienta Selección**, puede cambiar el comportamiento de `Ctrl` y `Shift`: «Clásico» (`Ctrl` = restringir, `Shift` = desde el centro) o «Estándar de Windows» (`Ctrl` = duplicar el original, `Shift` = restringir, `Alt` = desde el centro). Allí encontrará también el cursor en cruz y «Tratar todos los objetos como rellenos».

[Vídeo: La herramienta Selección – escalar, reflejar, girar, inclinar, duplicar](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Forma y herramientas de modelado {#tool-shape}

### Forma

La herramienta **Forma** (`F10`) edita los nodos de una curva. Seleccione una curva y cambie a Forma, o haga clic directamente en un objeto con Forma.

<!-- Imagen: herramienta Forma con nodos y puntos de control -->

- Haga clic en un nodo y arrástrelo para moverlo; `Shift` lo añade a la selección, un marco en una zona vacía selecciona varios nodos. `Ctrl` restringe a horizontal/vertical.
- Los nodos seleccionados muestran sus puntos de control; arrástrelos para dar forma a la curva.
- Arrastrar un segmento lo curva; un segmento recto se convierte en curva. Esto también funciona con el contorno de una imagen: haga doble clic en el borde para añadir un nodo y arrastre el borde para recortar la imagen siguiendo una onda o un arco.
- Un doble clic en la línea añade un nodo; un doble clic en un nodo lo elimina. `Del` elimina los nodos seleccionados.
- Un clic derecho en un nodo abre el menú de nodos.
- **Edición > Seleccionar todo > Nodos** (`Ctrl+Shift+Alt+A`) selecciona todos los nodos de la curva.

La barra de propiedades muestra los comandos de nodo: **Añadir nodo**, **Eliminar nodo**, **Convertir en línea**, **Convertir en curva**, **Nodo asimétrico**, **Nodo suave**, **Nodo simétrico**, **Cerrar/abrir curva**, **Invertir dirección**, además de **Estirar y escalar nodos**, **Rotar o inclinar nodos**, **Reflejar nodos horizontalmente** y **Reflejar nodos verticalmente**, así como la indicación «… de … nodos seleccionados».

Forma edita las formas básicas directamente, sin convertirlas en curvas:

- **Rectángulo:** arrastrar un nodo de esquina redondea las esquinas (todas, o solo una si «Esquinas iguales» está desactivado).
- **Elipse:** arrastrar el nodo hacia dentro crea un sector; hacia fuera, un arco (`Ctrl`: pasos de 15°).
- **Polígono y estrella:** arrastrar un nodo mueve con él todos los nodos correspondientes.

En una imagen, Forma edita el marco de la imagen; así se recorta la imagen. Encontrará los detalles en el capítulo [Objetos](04-objekte.md), apartado «Editar nodos con Forma».

[Vídeo: Cenefa ornamental a partir de un cuadrado – girar nodos con la herramienta Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Embadurnar, Remolino, Atraer, Repeler, Difuminar, Agreste

Estas herramientas del menú desplegable Forma deforman los objetos seleccionados con una punta redonda mientras arrastra o mantiene pulsado el botón del ratón. Sin selección, actúan sobre el objeto que está bajo el ratón. Las formas básicas y el texto se convierten en curvas en el proceso.

| Herramienta | Efecto |
|---|---|
| Embadurnar | el contorno sigue el movimiento del ratón y se atenúa suavemente |
| Difuminar | como Embadurnar, pero con una punta dura: saca protuberancias |
| Remolino | retuerce el contorno bajo la punta mientras mantiene pulsado el botón |
| Atraer | atrae el contorno hacia el centro de la punta |
| Repeler | aleja el contorno del centro de la punta |
| Agreste | vuelve dentado el borde bajo la punta |

En la barra de propiedades, ajuste **Tamaño de la punta (radio)** en mm e **Intensidad** en %. Cada trazo es un paso de deshacer.

## Transformación libre {#tool-transform}

**Transformación libre** también está en el menú desplegable Forma. Seleccione primero los objetos. Un clic fija el centro de rotación y al arrastrar se transforma la selección alrededor de ese punto. Elija el modo en la barra de propiedades:

- **Rotación libre**
- **Reflejo libre**: respecto a la línea que pasa por el centro de rotación en la dirección de arrastre
- **Escala libre**
- **Inclinación libre**

## Recortar, Cuchillo, Borrador {#tool-crop}

### Recortar

1. Seleccione los objetos que desea recortar (sin selección, se aplica a todo lo que hay en la página).
2. Arrastre un rectángulo con **Recortar**. Muévalo o modifíquelo con los tiradores; la zona exterior se oscurece.
3. Haga doble clic dentro del rectángulo o pulse `Enter`. Todo lo que queda completamente fuera desaparece.

`Esc` quita el rectángulo. La barra de propiedades muestra la posición y el tamaño del marco de recorte y el botón **Borrar marco de recorte**.

### Cuchillo

**Cuchillo** divide objetos a lo largo de una línea: clic, clic corta en recto; arrastrar corta libremente. Cada objeto que atraviesa la línea (con una selección, solo los seleccionados) se divide en dos partes. En **Herramientas > Opciones …**, página **Cuchillo**, se define si las partes se conservan con **Mantener como un objeto** y si la herramienta debe **Cerrar objeto automáticamente**.

### Borrador

**Borrador** (`X`) elimina de los objetos seleccionados todo lo que queda bajo la punta a lo largo del recorrido del ratón (sin selección, de todos los objetos que toca). Las áreas siguen siendo un solo objeto. En la barra de propiedades: **Grosor del borrador**, **Punta redonda**, **Punta cuadrada**. Las opciones (página **Herramienta Borrador**) ofrecen además **Reducir automáticamente los nodos de los objetos resultantes**.

### Eliminar segmento virtual

Un clic en un segmento de línea lo elimina hasta las intersecciones más cercanas con otros objetos o consigo mismo. Un marco arrastrado elimina todos los segmentos que quedan completamente dentro de él. La herramienta funciona con líneas y áreas formadas por nodos, no con grupos, imágenes ni texto.

[Vídeo: Logotipo de molinillo a partir de un círculo y píldoras – Eliminar segmento virtual y Relleno inteligente](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom y Desplazamiento {#tool-zoom}

- **Zoom** (`Z`): un clic acerca, `Shift`+clic o clic derecho aleja, un rectángulo arrastrado amplía esa zona.
- **Desplazamiento** (`H`): arrastrar mueve la vista.

Independientemente de la herramienta, la rueda del ratón hace zoom y el botón central desplaza la vista. En **Herramientas > Opciones …**, página **Zoom/Desplazamiento**, se define si el botón derecho del ratón aleja o muestra un menú contextual (**Acercar**, **Alejar**, **Ajustar a la página**, **Zoom 100 %**). Encontrará más información sobre la vista en el capítulo [La interfaz](02-oberflaeche.md).

## Dibujar curvas {#tool-curve}

El menú desplegable con **Mano alzada** contiene todas las herramientas para líneas y curvas. Las curvas terminadas se editan con [Forma](#tool-shape).

### Mano alzada

**Mano alzada** (`F5`):

- Clic, clic dibuja una línea recta del primer al segundo punto.
- Arrastrar dibuja una línea libre que sigue al ratón.
- Un doble clic al final de una línea inicia de inmediato el siguiente segmento.
- Un clic en un extremo de la curva seleccionada la continúa; si la continuación termina en el otro extremo, la curva se cierra.
- `Ctrl` ajusta la dirección en pasos de 15°, `Esc` cancela.

El suavizado y los umbrales se ajustan en **Herramientas > Opciones …**, página **Mano alzada/Bézier**: **Suavizado a mano alzada**, **Umbral de esquina**, **Umbral de línea recta**, **Unión automática**.

[Vídeo: Líneas a mano alzada suaves con un solo ajuste – Suavizado a mano alzada](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### Línea de 2 puntos

Arrastrar dibuja un segmento de línea recta. `Ctrl` ajusta en pasos de 15°. Como con Mano alzada, un clic en un extremo de la curva seleccionada la continúa.

### LiveSketch {#tool-livesketch}

Dibuje como con un lápiz, en varios trazos. Un trazo dibujado en unos cuatro segundos cerca de la última línea la mejora: dibujar encima promedia la línea entre el trazo antiguo y el nuevo, y seguir dibujando desde un extremo la prolonga. Tras una pausa, o lejos de la última línea, comienza una curva nueva. Cada mejora es un paso de deshacer propio.

### Bézier

**Bézier** coloca los nodos uno a uno:

- Un clic coloca un nodo asimétrico; el segmento hasta él es recto.
- Hacer clic y arrastrar coloca un nodo simétrico; el segmento se convierte en curva.
- Un clic en el primer nodo cierra la curva.
- Doble clic, `Enter` o cambiar de herramienta termina la curva, `Esc` la descarta. `Space` termina la curva y cambia a Selección.
- Si el primer clic empieza en un extremo de la curva seleccionada, la curva se continúa.

[Vídeo: Diseño de logotipos: gota de loto con la herramienta Bézier y rellenos degradados](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Pluma

**Pluma** funciona como Bézier, pero muestra la línea que se está creando mientras dibuja, con el color y el grosor del contorno predeterminado.

### Dibujo inteligente

**Dibujo inteligente** (`Shift+S`) reconoce formas: dibuje libremente. Tras un breve retardo, el trazo se convierte en una forma básica reconocida (línea, rectángulo, elipse, triángulo, cuadrilátero) o en una curva suavizada. Mientras transcurre el retardo, puede seguir dibujando. El retardo se ajusta en **Herramientas > Opciones …**, página **Reconocimiento de formas**.

### B-spline

Los clics colocan puntos de control; la curva pasa suavemente junto a ellos. Doble clic o `Enter` termina, un clic en el primer punto cierra, `Esc` descarta.

[Vídeo: Diseñar un folleto de viajes – cinta con B-splines, Relleno inteligente, foto en SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polilínea

Los clics colocan segmentos rectos; arrastrar dibuja libremente entre ellos. Doble clic o `Enter` termina, un clic en el inicio cierra, `Esc` descarta.

### Curva de 3 puntos

1. Arrastre una línea desde el inicio hasta el final de la curva (`Ctrl`: pasos de 15°).
2. Mueva el ratón para definir la curvatura y haga clic.

## Medios artísticos {#tool-artistic}

**Medios artísticos** (`I`, en el menú desplegable Mano alzada) dibuja un trazo suavizado de grosor variable. La curva sigue siendo editable con Forma y el trazo la sigue. Los ajustes se aplican a los trazos nuevos y a los trazos de medios seleccionados.

<!-- Imagen: barra de propiedades de Medios artísticos con selección de pincel -->

Elija el tipo en la barra de propiedades:

| Tipo | Efecto |
|---|---|
| Valor preestablecido | trazo con un perfil de grosor; forma en **Forma del trazo** |
| Pincel | un motivo se estira a lo largo del trayecto (**Pincelada**, **Repetir el motivo en lugar de estirarlo**) |
| Pulverizador | se pulverizan objetos a lo largo del trayecto (**Lista de pulverización**, **Variación de tamaño**, **Separación de los toques**, **Objetos por toque**, **Girar aleatoriamente (si no, a lo largo del trayecto)**, **Desplazamiento transversal al trayecto**, **Orden de los objetos**) |
| Caligráfico | plumilla fija con **Ángulo de plumilla** |
| Presión | grosor según la presión del lápiz gráfico; con el ratón, el grosor se cambia mientras dibuja con las teclas de flecha arriba/abajo |

Todos los tipos tienen **Suavizado a mano alzada** y **Grosor de trazo** (en el pulverizador, **Tamaño de los objetos**).

`Ctrl+K` (**Separar**) divide un trazo de pincel o de pulverizador en las partes de color y el trayecto.

### Ventana acoplable Medios artísticos {#docker-artistic}

**Ventana > Ventanas acoplables > Medios artísticos** muestra la biblioteca de trazos con miniaturas.

| Parte | Efecto |
|---|---|
| Selección de arriba | **Usados recientemente**, **Valores preestablecidos**, **Pinceles**, **Listas de pulverización** o **Trazos personalizados** |
| Lista | un clic aplica el trazo a los objetos seleccionados; la barra de estado lo nombra |
| **Aplicar** | como un clic en el trazo marcado |
| **Eliminar** | elimina un trazo personalizado de la biblioteca |
| **Guardar los objetos seleccionados como:** | **Pincelada** (los objetos se estiran a lo largo del trayecto) o **Lista de pulverización** (los objetos se pulverizan a lo largo del trayecto), con **Nombre** y **Guardar**; para ello, los objetos necesitan un relleno o un contorno |

Después, los trazos personalizados aparecen en **Trazos personalizados** y en la barra de propiedades de la herramienta.

## Rectángulo {#tool-rectangle}

- **Rectángulo** (`F6`): arrastre el rectángulo. `Ctrl` crea un cuadrado, `Shift` dibuja desde el centro. Los puntos inicial y final se ajustan. Después, la herramienta Selección vuelve a estar activa y el rectángulo nuevo queda seleccionado.
- **Rectángulo de 3 puntos**: arrastre primero un lado de base (`Ctrl`: pasos de 15°), luego defina la altura con el ratón y haga clic. Así también se crean rectángulos girados.

Para un rectángulo seleccionado, la barra de propiedades muestra **Tipo de esquina** (Esquina redondeada, Esquina festoneada o Esquina biselada), los cuatro radios de esquina y **Esquinas iguales**. Los valores predeterminados para rectángulos nuevos se ajustan en **Herramientas > Opciones …**, página **Herramienta Rectángulo** (tipo de esquina, esquinas del rectángulo, escalar esquinas).

## Elipse {#tool-ellipse}

- **Elipse** (`F7`): arrastre como con el rectángulo; `Ctrl` crea un círculo, `Shift` dibuja desde el centro.
- **Elipse de 3 puntos**: arrastre primero un eje que pase por el centro, luego defina la mitad del otro eje y haga clic.

Sin nada seleccionado, defina en la barra de propiedades el tipo de las elipses nuevas: **Elipse**, **Sector** o **Arco**, además de **Ángulo inicial**, **Ángulo final** y **Cambiar dirección (en el sentido de las agujas del reloj)**. Los mismos campos aparecen para una elipse seleccionada.

## Polígono, Estrella, Espiral, Papel milimetrado {#tool-polygon}

Todas las herramientas de este menú desplegable se arrastran como un rectángulo (`Ctrl` = misma anchura y altura, `Shift` = desde el centro). Como con Rectángulo y Elipse, después vuelve a estar activa la herramienta Selección; `Space` le devuelve a la herramienta de dibujo. Sin selección, los ajustes de la barra de propiedades se aplican a los objetos nuevos.

| Herramienta | Qué se crea | Barra de propiedades |
|---|---|---|
| Polígono (`Y`) | polígono regular | Puntas o lados del polígono |
| Estrella | puntas y entrantes alternos | Puntas de la estrella, Nitidez de las puntas |
| Estrella compleja | polígono estrellado: cada esquina se une con otra más alejada | Puntas de la estrella, Nitidez de las puntas |
| Papel milimetrado (`D`) | grupo de celdas (rectángulos) | Columnas, Filas |
| Espiral (`A`) | espiral que llena el rectángulo arrastrado | Revoluciones de espiral, Espiral simétrica, Espiral logarítmica, Expansión de espiral (logarítmica) |

Los polígonos y las estrellas siguen siendo polígonos incluso después de escalarlos. Con [Forma](#tool-shape) puede obtener de un polígono una estrella o un polígono de lados curvos.

## Formas perfectas {#tool-shapes}

Cinco herramientas crean formas prediseñadas que puede ajustar después:

| Herramienta | Formas |
|---|---|
| Formas básicas | Paralelogramo, Trapecio, Triángulo, Triángulo rectángulo, Rombo, Hexágono, Octágono, Cruz, Anillo, Cilindro, Cubo, Corazón, Rayo, Marco |
| Formas de flecha | flechas hacia la derecha, la izquierda, arriba, abajo, flechas dobles, flecha cuádruple |
| Formas de diagrama de flujo | Proceso, Proceso alternativo, Decisión, Datos, Proceso predefinido, Documento, Terminador, Preparación, Entrada manual, Conector, Base de datos, Conector fuera de página |
| Formas de cintas y estrellas | Cinta, Cinta ondulada, estrellas de 5 y 8 puntas, Explosión, Sello |
| Formas de globo | Globo rectangular, redondeado y ovalado, Bocadillo de pensamiento |

1. Elija la herramienta y la forma en la barra de propiedades.
2. Arrastre la forma.
3. Arrastre el tirador rojo para modificarla (sangría, grosor, punta del globo, etc.).

Si elige otra forma de la lista mientras hay una forma seleccionada, la forma se sustituye.

## Texto {#tool-text}

La herramienta **Texto** (`F8`):

- **Hacer clic** coloca texto artístico; la línea base de la primera línea queda en el punto del clic.
- **Arrastrar** traza un marco para texto de párrafo.
- **Hacer clic en un texto existente** lo edita en esa posición.

`Esc`, un clic fuera o cambiar de herramienta termina la edición; solo entonces se crea un paso de deshacer. La barra de propiedades muestra fuente, tamaño de fuente, negrita, cursiva, subrayado y alineación. Todo lo demás, incluido el enlace de marcos, está en el capítulo [Texto](06-text.md).

## Tabla {#tool-table}

- Arrastre una tabla con **Tabla**. Las filas y columnas proceden de **Herramientas > Opciones …**, página **Herramienta Tabla**.
- Un clic en una celda inicia la edición; escriba el texto. Con la herramienta Selección basta un doble clic en la celda. El cursor se sitúa al final del contenido y lo que escribe se añade.
- `Ctrl+A` selecciona todo el contenido de la celda; lo siguiente que escriba lo sustituye, `Backspace` o `Del` vacía la celda y una tecla de flecha anula la selección.
- Según la opción, `Tab` salta a la celda siguiente o inserta un carácter de tabulación; `Shift+Tab` salta hacia atrás. Las teclas de flecha cambian de celda si la celda está vacía.
- `Shift`+clic o arrastrar sobre varias celdas selecciona un rango.
- Un color de la paleta (clic izquierdo) colorea el fondo de la celda actual.
- `Esc` o un clic fuera termina la edición.
- **Estilo de tabla**, en la barra de propiedades, diseña toda la tabla a partir de un color de énfasis: estilo (Líneas, Bandas, Redondeada, Marco, Cuadrícula, Solo línea de encabezado, Sencilla), fila de título, de encabezado y de totales, primera columna y **Color de énfasis …**. Las filas nuevas adoptan el estilo; los colores propios de las celdas tienen prioridad (véase [Tablas en «Sencillo»](21-einfach.md#simple-elemente-tables)).

### Pegar desde Excel o Calc {#table-paste}

Copie celdas en Excel o LibreOffice Calc y péguelas en TANGENTA con `Ctrl+V`:

- **Nada seleccionado:** TANGENTA reconoce las celdas como tabla (no como imagen) y abre **Importar tabla**; allí elige el área visible.
- **Una tabla seleccionada:** solo se sustituyen los valores, a partir de la primera celda. La fuente, los colores, los bordes y los anchos de columna se mantienen; las filas o columnas que faltan se añaden con el formato de la última. Así actualiza con cifras nuevas una tabla bien diseñada.
- **Tabla en edición:** los valores empiezan en la celda actual; después, el rango pegado queda seleccionado.
- Una sola celda sin tabla seleccionada se convierte en texto. **Edición > Pegado especial …** ofrece además **Tabla (Excel, Calc)** o **Imagen** para elegir.

### Crear tabla nueva {#dlg-new-table}

**Tabla > Crear tabla nueva …** crea una tabla en el centro de la página actual, sin tener que arrastrarla.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Filas:** | número de filas (1 a 200) | como en **Herramientas > Opciones … > Espacio de trabajo > Caja de herramientas > Herramienta Tabla** |
| **Columnas:** | número de columnas (1 a 200) | igual |
| **Altura:** | altura de toda la tabla en mm; las filas se la reparten por igual | 60 mm |
| **Anchura:** | anchura de toda la tabla en mm; las columnas se la reparten por igual | 120 mm |

En los campos se puede calcular (`297/2`). **OK** crea la tabla en un solo paso de deshacer.

### Importar tabla {#dlg-table-import}

El cuadro de diálogo **Importar tabla** aparece cuando pega celdas de Excel o Calc (`Ctrl+V`, sin nada seleccionado), cuando elige un archivo de hoja de cálculo con **Tabla > Importar tabla (CSV, Excel, Calc) …** o cuando lo abre con **Archivo > Importar …**. Arriba se indica qué se va a insertar («Insertar … como tabla.»).

| Campo | Efecto |
|---|---|
| **Hoja:** | solo en archivos con varias hojas: qué hoja |
| **Importar: una copia de los datos, independiente del archivo** | (predeterminado) los valores pasan una sola vez al documento |
| **Vincular: si el archivo cambia, TANGENTA aplica los cambios automáticamente** | la tabla sigue vinculada al archivo. Esta opción solo existe al importar un archivo, no desde el portapapeles |
| **Área visible** | qué parte de la tabla se ve en la página; consulte [Definir la sección visible](#dlg-table-window) |

**Insertar** crea la tabla.

### Definir la sección visible {#dlg-table-window}

Una tabla grande no tiene por qué verse entera en la página: la sección determina qué filas y columnas son visibles. La define al importar (zona **Área visible**) o más tarde, para una tabla seleccionada, con **Tabla > Sección > Definir la sección visible …** (también en el menú contextual de la tabla). Ambos muestran lo mismo:

- **Vista previa** como en una hoja de cálculo, con letras de columna y números de fila. Marque con el ratón el área que debe verse. El área es un marco con tiradores: arrastrar las esquinas y los bordes la cambia, arrastrar dentro la mueve y arrastrar fuera marca una nueva. Un clic en las letras de columna o en los números de fila selecciona columnas o filas completas.
- **Visible desde** … **hasta** …: la misma área como direcciones de celda, por ejemplo `A1` hasta `P34`.
- **Mostrar todo**: toda la tabla.
- **Filas de encabezado fijas:** y **Columnas fijas a la izquierda:** permanecen en su sitio al desplazarse (en la vista previa, con fondo azul), por ejemplo la fila de títulos.
- Debajo, un resumen, por ejemplo «Visible: Filas 1–20 de 300, más la fila de encabezado 1; las 6 columnas.». Si no se ve todo, desplácese en la página con la rueda del ratón, `Shift`+rueda o las barras de desplazamiento de la tabla.

**Aplicar** (o **Insertar** al importar) establece la sección.

En el menú **Tabla** encontrará **Crear tabla nueva …**, **Convertir texto en tabla …**, insertar, seleccionar y eliminar filas y columnas, **Distribuir filas uniformemente**, **Distribuir columnas uniformemente** y **Combinar celdas** (`Ctrl+M`).

## Cota {#tool-dimension}

Tres herramientas en el menú desplegable: **Cota paralela**, **Cota horizontal o vertical** y **Cota angular**.

1. Haga clic en el primer y en el segundo punto (en la cota angular, en el vértice y en los dos lados). Los puntos se ajustan.
2. Defina con el ratón la posición de la línea de cota y haga clic. En la cota horizontal o vertical, la dirección en que arrastra decide entre horizontal y vertical.

`Esc` cancela. El estilo, la precisión, las unidades, el prefijo y el sufijo del texto de cota se ajustan en **Herramientas > Opciones …**, páginas **Cota** y **Cota angular**. La fuente corresponde a la predeterminada para texto artístico.

## Conector {#tool-connector}

**Conector de línea recta**, **Conector en ángulo recto** y **Conector en ángulo recto redondeado** unen dos objetos, por ejemplo en diagramas de flujo.

- Arrastre del primer al segundo objeto. Los extremos se ajustan a las esquinas, a los puntos medios de los lados y al centro. Fuera de los objetos, un extremo queda libre.
- Si después mueve los objetos, el conector los sigue.
- **Organizar > Romper conector** (también en el menú contextual) separa el conector de los objetos.

En **Herramientas > Opciones …**, página **Herramienta Conector**, active **Usar los puntos de anclaje geométricos como puntos de ajuste** (entonces los extremos también se ajustan a los nodos) y defina la **Distancia de las líneas a los objetos**.

## Cuentagotas {#tool-eyedropper}

### Cuentagotas de color

1. Haga clic en un punto del dibujo. El color se toma tal como se dibuja (incluidos el fondo y la transparencia).
2. Después haga clic dentro de un objeto para aplicar su relleno, o en su borde (o con `Shift`) para aplicar el color de contorno.
3. `Ctrl`+clic o `Esc` toma un color nuevo.

En la barra de propiedades: **Seleccionar del escritorio** (tomar un color de cualquier lugar de la pantalla) y **Añadir a la paleta**.

### Cuentagotas de atributos

Un clic en un objeto toma sus atributos; después, cada clic los aplica al objeto pulsado (`Ctrl` = volver a tomar, `Esc`). En la barra de propiedades, elija qué se aplica: **Propiedades (relleno, contorno, texto)**, **Transformaciones (tamaño, rotación)**, **Efectos (transparencia, desenfoque)**.

## Contorno y Relleno {#tool-outline}

Los dos botones **Contorno** y **Relleno** no son herramientas, sino menús desplegables con comandos para la selección. Los mismos comandos están en **Organizar > Contorno** y **Organizar > Relleno**.

| Contorno | Relleno |
|---|---|
| Pluma de contorno … (`F12`) | Relleno uniforme … (`Shift+F11`) |
| Color de contorno … (`Shift+F12`) | Relleno degradado … (`F11`) |
| Sin contorno | Relleno de patrón … |
| Línea finísima, 0.25 mm, 0.5 mm, 1 mm, 2 mm | Relleno de textura … |
| | Sin relleno |

A menudo es más fácil con la paleta de colores: el clic izquierdo define el relleno y el clic derecho el contorno. Más información en el capítulo [Relleno y contorno](05-fuellung-kontur.md).

## Relleno interactivo {#tool-fill}

**Relleno interactivo** (`G`) está en el último menú desplegable de la caja de herramientas y crea rellenos degradados directamente sobre el objeto.

<!-- Imagen: Relleno interactivo con línea de degradado y ventana de nodo -->

- Arrastre sobre un objeto: se crea un relleno degradado del punto inicial al punto final. Después puede mover los puntos extremos. `Ctrl` ajusta el ángulo en pasos de 15°.
- Haga clic en un nodo: junto al nodo aparece una pequeña ventana con color, cuentagotas, transparencia y posición. Un clic en un color de la paleta colorea el nodo seleccionado.
- Un doble clic en la línea de degradado añade un nodo; un clic derecho en un nodo intermedio lo quita.
- Arrastre un color de la paleta sobre un nodo o sobre la línea para colorearlo o para añadir un nodo.

En la barra de propiedades: **Tipo de relleno** (Sin relleno, Uniforme, Lineal, Radial, Cónico), **Color inicial**, **Color final**, **Ángulo del degradado**, **Relleno de borde** y **Editar relleno degradado … (F11)**.

## Relleno de malla {#tool-mesh}

**Relleno de malla** (`M`) colorea un objeto mediante una cuadrícula de nodos.

1. Seleccione un objeto y haga clic dentro de él con la herramienta. Se crea una malla con las columnas y filas de las opciones (página **Relleno de malla**).
2. Haga clic en los nodos (`Shift` añade, un marco selecciona varios) y arrástrelos.
3. Haga clic en un color de la paleta: colorea los nodos seleccionados (sin selección, todos).

`Ctrl+A` selecciona todos los nodos, `Del` elimina la malla, `Esc` anula la selección de nodos. En la barra de propiedades: **Número de columnas de la malla**, **Número de filas de la malla** (los colores se conservan) y **Borrar relleno de malla**.

## Relleno inteligente {#tool-smartfill}

**Relleno inteligente** convierte un área cerrada en un objeto independiente. Haga clic dentro de un área delimitada por cualquier tipo de líneas: formas cerradas, líneas y curvas abiertas, incluso dentro de grupos. TANGENTA crea un nuevo objeto de curva cerrada exactamente con esa forma, encima. Los originales se conservan.

En la barra de propiedades:

- **Relleno:** Predeterminado, Especificar (con color de relleno) o Ninguno.
- **Contorno:** Predeterminado, Especificar (con grosor y color de contorno) o Ninguno.
- **Hueco:** los huecos de hasta este ancho cuentan como cerrados.
- **Dentro de los contornos** (botón): la nueva área termina en el borde interior visible de las líneas gruesas en lugar de en su línea central, práctico para logotipos hechos con trazos gruesos.

[Vídeo: Letra T como cinta plegada – Relleno inteligente y relleno degradado](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vídeo: Monograma de anillos en cuatro colores: Relleno inteligente con líneas guía abiertas](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Herramientas de efectos interactivos {#tool-effects}

Las herramientas de efectos están en el mismo menú desplegable que Relleno interactivo. Actúan sobre el objeto en el que empieza a arrastrar. El capítulo [Efectos](07-effekte.md) describe los efectos en sí.

### Mezcla

Arrastre de un objeto a otro. Entre ambos se crean pasos intermedios que mezclan uniformemente forma, relleno y contorno. Si cambia el inicio o el final, los pasos lo siguen. En la barra de propiedades: **Pasos de mezcla**, **Dirección de mezcla (rotación)**, **Nuevo trayecto: unir la mezcla a un trayecto**, **Invertir el orden (final debajo)**; para una mezcla en un trayecto, además **Separar del trayecto**, **Mezcla a lo largo de todo el trayecto** y **Girar todos los objetos (según el trayecto)**.

[Vídeo: Muelle helicoidal a partir de dos círculos: mezcla a lo largo de un trayecto](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Silueta

Arrastre desde el borde del objeto hacia fuera o hacia dentro. En la barra de propiedades: **Hacia el centro**, **Silueta interior**, **Silueta exterior**, **Pasos de silueta**, **Desplazamiento de silueta**, **Color de relleno de la silueta**, **Color de contorno de la silueta** y **Borrar silueta**.

### Distorsión

Arrastre alejándose del objeto; la longitud del arrastre determina la intensidad. Elija el tipo en la barra de propiedades:

- **Empujar y tirar**: arrastrado hacia fuera, el contorno se abomba hacia fuera; arrastrado hacia dentro, hacia dentro.
- **Cremallera**: con **Frecuencia de cremallera** y las opciones **Aleatorio**, **Suave** (ondas en lugar de zigzags) y **Local** (la amplitud disminuye del centro hacia fuera).
- **Remolino**

[Vídeo: Rótulo 3D acanalado a partir de líneas – Perspectiva, Distorsión, Mezcla](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Sombra

Arrastre alejándose del objeto: se crea una sombra plana con ese desplazamiento. Si empieza en el borde inferior o superior, se crea una sombra en perspectiva. Las sombras existentes muestran un tirador inicial y otro final; puede mover el tirador final. En la barra de propiedades: **Valores preestablecidos** (por ejemplo, Plana abajo a la derecha, Resplandor (centro), Perspectiva arriba, Borde interior, Resplandor interior), **Tipo de sombra** (Sombra o Sombra interior), ángulo, estiramiento, desvanecimiento, desplazamiento, **Opacidad de sombra**, **Difuminado de sombra**, **Color de sombra**, **Modo de fusión de la sombra** y **Borrar sombra**.

### Sombra de bloque

Arrastre desde el objeto en una dirección: se crea una sombra sólida y plana. Puede mover el tirador final para cambiar la dirección y la profundidad. En la barra de propiedades: **Profundidad de la sombra de bloque**, **Dirección de la sombra de bloque**, **Color de la sombra de bloque**, **Expandir sombra de bloque**, **Simplificar: omitir la parte bajo el objeto**, **Eliminar huecos**, **Incluir el contorno del objeto**, **Separar sombra de bloque (Ctrl+K)** y **Borrar sombra de bloque**.

### Envoltura

Ocho tiradores (esquinas y puntos medios de los lados) deforman la envoltura del objeto. El objeto en sí se conserva; el texto sigue siendo texto. En la barra de propiedades: **Valores preestablecidos** (Arco hacia arriba, Abombamiento, Bandera, Perspectiva, Círculo, Corazón, Onda …), los modos **Modo línea recta**, **Modo arco simple**, **Modo arco doble**, **Modo sin restricciones**, el **Modo de asignación** (Libre, Horizontal, Original, Masilla, Vertical), así como **Añadir envoltura nueva**, **Crear envoltura a partir de objeto** y **Borrar envoltura**.

[Vídeo: Dar forma a un texto: envoltura a partir de objeto, degradado dorado y doble contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Extrusión

Arrastre desde el objeto en dirección al punto de fuga. En una extrusión existente, mueva el punto de fuga (cruz). En la barra de propiedades: **Tipo de extrusión** (Pequeño detrás (punto de fuga) o Paralelo detrás), **Profundidad de extrusión**, **Color de extrusión**, **Iluminación (sombreado de los lados)**, **Rotar extrusión** (arrastre la esfera, con `Shift` alrededor del eje de visión, o introduzca los ángulos X, Y, Z), **Restablecer rotación** y **Borrar extrusión**.

### Transparencia y Desenfoque

**Transparencia** y **Desenfoque** funcionan del mismo modo: arrastre sobre un objeto para crear un degradado lineal (de opaco a transparente o de nítido a desenfocado). Después puede mover los puntos extremos; `Ctrl` ajusta el ángulo en pasos de 15°. Un clic en un punto extremo de la transparencia muestra una ventana con su valor.

En la barra de propiedades, elija el tipo (Ninguno, Uniforme, Lineal, Radial, Cónico y, en la transparencia, también Patrón), los valores **Inicio** y **Final** y, en la transparencia, el **Modo de fusión**.

> **Consejo:** **Efectos > Añadir perspectiva** inicia otra herramienta interactiva: cuatro tiradores de esquina distorsionan el objeto en perspectiva. Para ello el objeto se convierte en curvas; `Esc` termina.
