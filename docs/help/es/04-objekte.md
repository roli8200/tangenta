# Edición de objetos

Este capítulo muestra cómo seleccionar, mover, escalar, girar y ordenar objetos, cómo alinearlos, agruparlos y combinarlos en formas nuevas, y cómo editar curvas nodo a nodo.

## Seleccionar

La mayoría de los comandos actúan sobre la selección. Se selecciona con la herramienta [Selección](03-werkzeuge.md#tool-pick).

| Acción | Efecto |
|---|---|
| hacer clic en un objeto | lo selecciona |
| `Shift`+clic | añade un objeto a la selección o lo quita de ella |
| arrastrar en una zona vacía | marco de selección: selecciona los objetos que quedan completamente dentro |
| `Shift`+arrastrar en una zona vacía | añade a la selección con el marco |
| `Ctrl+A` | **Edición > Seleccionar todo > Seleccionar todo** |
| `Esc` o clic en una zona vacía | anula la selección |

En **Edición > Seleccionar todo** también están **Texto** (todos los objetos de texto) y **Nodos** (todos los nodos de la curva que se está editando con Forma). **Edición > Buscar y reemplazar > Buscar objetos …** selecciona objetos por sus propiedades.

La barra de estado muestra qué está seleccionado. Los objetos bloqueados muestran pequeños candados en lugar de tiradores.

### Buscar objetos {#dlg-find-objects}

**Edición > Buscar y reemplazar > Buscar objetos …** selecciona todos los objetos de la página que coinciden con los datos indicados:

| Campo | Efecto |
|---|---|
| **Tipo:** | **Todos los tipos**, **Rectángulos**, **Elipses**, **Polígonos y estrellas**, **Curvas**, **Texto**, **Imágenes**, **Grupos**, **Tablas** o **Clones y símbolos** |
| **El nombre contiene:** | solo los objetos cuyo nombre (Administrador de objetos) contiene este texto; no se distingue entre mayúsculas y minúsculas |
| **Mismo relleno que el objeto seleccionado** | solo los objetos con exactamente el mismo relleno que el objeto seleccionado en primer lugar |
| **Mismo contorno que el objeto seleccionado** | lo mismo para el color y el grosor del contorno |

**Seleccionar** sustituye la selección por los objetos encontrados; la barra de estado indica cuántos objetos se han encontrado. Para las dos condiciones «Mismo …», seleccione antes un objeto de muestra.

## Transformar

<!-- Imagen: selección en modo de escala y en modo de rotación/inclinación -->

### Mover

- Arrastre el objeto. `Ctrl` restringe el movimiento a horizontal o vertical.
- Mientras arrastra, el original permanece en su sitio y la nueva posición aparece como contorno azul. Solo al soltar se crea un paso de deshacer.
- Al mover, la selección se ajusta a nodos, centros, bordes, líneas guía y a la página (véase [Ajuste](#snapping)).
- Escriba valores exactos en **Posición x (centro)** y **Posición y (centro)** en la barra de propiedades.

### Desplazar con las teclas de flecha

| Tecla | Efecto |
|---|---|
| tecla de flecha | desplaza según la distancia de desplazamiento de la página (predeterminado 0,1 mm) |
| `Shift`+tecla de flecha | superdesplazamiento: un múltiplo de la distancia |
| `Ctrl`+tecla de flecha | microdesplazamiento: una fracción de la distancia |

La distancia se ajusta en la barra de propiedades cuando no hay nada seleccionado: **Distancia de desplazamiento (teclas de flecha)**. Los factores del superdesplazamiento y del microdesplazamiento (predeterminado ×2 y ÷2) se ajustan en **Herramientas > Opciones …**, página **Reglas**, en **Superdesplazamiento (Shift)** y **Microdesplazamiento (Ctrl)**. Las teclas de flecha solo funcionan cuando el área de dibujo tiene el foco.

### Escalar y estirar

- Arrastre un **tirador de esquina**: escala proporcionalmente.
- Arrastre un **tirador lateral**: solo más ancho/estrecho o más alto/bajo.
- `Shift`: desde el centro. `Ctrl`: en pasos del 100 %.
- Valores exactos: **Anchura**, **Altura**, **Escala horizontal**, **Escala vertical** en la barra de propiedades. Con **Bloquear relación de aspecto**, ambas direcciones cambian a la vez. Una escala en porcentaje se refiere al tamaño actual; después, el campo vuelve al 100 %.

### Girar e inclinar

1. Haga clic por segunda vez en el objeto seleccionado. Los tiradores se convierten en flechas dobles y en el centro aparece el centro de rotación ⊙.
2. Arrastre un **tirador de esquina** para girar (`Ctrl`: pasos de 15°) o un **tirador lateral** para inclinar.
3. Antes puede arrastrar el centro de rotación ⊙ a otra posición.

Otro clic vuelve al modo de escala. También puede escribir el ángulo directamente en **Ángulo de rotación (en sentido contrario a las agujas del reloj)**. Para girar, reflejar, escalar e inclinar libremente alrededor de cualquier punto, use la herramienta [Transformación libre](03-werkzeuge.md#tool-transform).

### Reflejar

- Botones **Reflejar horizontalmente** y **Reflejar verticalmente** en la barra de propiedades o en el menú **Organizar**.
- O arrastre un tirador con `Ctrl` más allá del lado opuesto (−100 %).

**Organizar > Borrar transformaciones** vuelve a quitar la rotación, la inclinación y el reflejo.

### Copiar al arrastrar

| Acción | Efecto |
|---|---|
| clic derecho al arrastrar (mover, escalar, girar, inclinar) | el original se queda y al soltar se crea una copia en la nueva posición (un paso de deshacer) |
| `Space` al arrastrar | estampa de inmediato una copia en la posición actual y usted sigue arrastrando |
| arrastrar con el botón derecho del ratón | al soltar, un menú pregunta: **Mover aquí**, **Copiar aquí**, **Copiar relleno aquí**, **Copiar contorno aquí**, **Copiar todas las propiedades aquí**, **SuperClip dentro** |

### Duplicar {#dlg-duplicate}

| Comando | Tecla | Efecto |
|---|---|---|
| **Edición > Duplicar** | `Ctrl+D` | copia desplazada según la distancia de duplicado |
| **Edición > Duplicar en el sitio** | `+` del teclado numérico | copia sin desplazamiento |
| **Edición > Duplicar por pasos …** | `Ctrl+Shift+D` | número de copias con desplazamiento horizontal y vertical |
| **Edición > Repetir** | `Ctrl+R` | repite el último comando sobre la selección actual |

La distancia de duplicado se ajusta en la barra de propiedades cuando no hay nada seleccionado (**Distancia de duplicado horizontal**, **Distancia de duplicado vertical**).

En el cuadro de diálogo **Duplicar por pasos**, introduzca **Número de copias:**, **Desplazamiento horizontal:** y **Desplazamiento vertical:**; cada copia queda desplazada esa distancia respecto a la anterior. Para cuadrículas de muchas copias (baldosas, patrones) también son adecuados los [clones en mosaico](07-effekte.md#dlg-tiled-clones), y para tarjetas de visita en una hoja de impresión, la [imposición](12-dateien.md#dlg-imposition).

[Vídeo: La herramienta Selección – escalar, reflejar, girar, inclinar, duplicar](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Ventana acoplable Transformaciones {#docker-transform}

La ventana acoplable **Transformaciones** transforma la selección con valores exactos. Ábrala con **Organizar > Transformaciones** o directamente con un atajo:

| Página | Tecla | Campos |
|---|---|---|
| Posición | `Alt+F7` | H, V en mm; **Posición relativa** desplaza según estos valores en lugar de llevar a esta posición |
| Rotar | `Alt+F8` | ángulo en grados (en sentido contrario a las agujas del reloj) |
| Escalar y reflejar | `Alt+F9` | H, V en %; **Reflejar horizontalmente**, **Reflejar verticalmente**, **Proporcional** |
| Tamaño | `Alt+F10` | An, Al en mm; **Proporcional** |
| Inclinación | – | H, V en grados |

<!-- Imagen: ventana acoplable Transformaciones, página Rotar con punto de referencia -->

1. Elija la página en la parte superior e introduzca los valores.
2. En la cuadrícula de 3×3, elija el **Punto de referencia** en el cuadro delimitador de la selección (por ejemplo, la esquina alrededor de la que se gira).
3. Introduzca un número en **Copias** si desea que se creen copias. Cada copia se transforma respecto a la anterior; así se crean, por ejemplo, filas o rosetas.
4. Haga clic en **Aplicar**.

## Orden

Cambie el orden de apilamiento en **Organizar > Orden** o en el menú contextual:

| Comando | Tecla |
|---|---|
| Al frente de la página | `Ctrl+Home` |
| Al fondo de la página | `Ctrl+End` |
| Al frente de la capa | `Shift+Page Up` |
| Al fondo de la capa | `Shift+Page Down` |
| Avanzar uno | `Ctrl+Page Up` |
| Retroceder uno | `Ctrl+Page Down` |
| Delante de … / Detrás de … | después, haga clic en el objeto delante o detrás del cual se colocará la selección (`Esc` cancela) |
| Invertir orden | – |

**Al frente de la capa** y **Al fondo de la capa** también están disponibles como botones en la barra de propiedades. El capítulo [Páginas y capas](11-seiten-ebenen.md) describe las capas y las páginas.

## Alinear y distribuir {#docker-align}

### Alineación rápida

Para los casos más habituales hay comandos en **Organizar > Alinear y distribuir** con una sola tecla:

| Comando | Tecla |
|---|---|
| Alinear a la izquierda / Alinear a la derecha | `L` / `R` |
| Alinear arriba / Alinear abajo | `T` / `B` |
| Centrar horizontalmente / Centrar verticalmente | `E` / `C` |
| Centrar en la página | `P` |
| Centrar horizontalmente en la página / Centrar verticalmente en la página | – |

La referencia es el **último objeto seleccionado** (en el orden en que hizo clic). Si seleccionó con un marco, es el objeto de arriba a la izquierda. Un solo objeto se alinea con la página.

### Diálogo Alinear y distribuir {#dlg-align}

**Organizar > Alinear y distribuir > Alinear y distribuir …** (`Ctrl+Shift+A`, también como botón en la barra de propiedades cuando hay varios objetos seleccionados) abre una ventana con dos pestañas. Permanece abierta; **Aplicar** actúa siempre sobre la selección actual.

![Diálogo Alinear y distribuir, pestaña Alinear](img/dlg-align.png)

- Pestaña **Alinear**: **Izquierda**, **Centro** o **Derecha** y **Arriba**, **Medio** o **Abajo**. En **Alinear objetos con:** elija la referencia: **Objetos activos**, **Borde de página**, **Centro de página**, **Cuadrícula** o **Punto especificado** (con x e y en mm). **Para texto:** está en **Cuadro delimitador**: el texto se alinea por su cuadro delimitador.
- Pestaña **Distribuir**: en horizontal **Izquierda**, **Centro**, **Espaciado**, **Derecha**; en vertical **Arriba**, **Medio**, **Espaciado**, **Abajo**. **Espaciado** crea huecos iguales entre los objetos. En **Distribuir en** elija **Extensión de la selección** (entre los objetos más exteriores) o **Extensión de la página** (por toda la página).

## Agrupar y combinar

| Comando (menú Organizar) | Tecla | Efecto |
|---|---|---|
| Agrupar | `Ctrl+G` | reúne la selección en un grupo; los objetos siguen siendo independientes |
| Desagrupar | `Ctrl+U` | disuelve el grupo seleccionado |
| Desagrupar todo | – | disuelve también los grupos anidados |
| Combinar | `Ctrl+L` | convierte varios objetos en una curva con varios subtrayectos |
| Separar | `Ctrl+K` | divide una curva en sus subtrayectos |

`Ctrl+K` también separa la mezcla, la silueta, la extrusión y la sombra de bloque del objeto de origen. El texto artístico se divide en líneas, una sola línea en palabras y una sola palabra en caracteres; el texto sigue siendo texto y permanece en su sitio.

## Bloquear

- **Organizar > Bloquear objeto**: el objeto se puede seleccionar, pero ya no se puede mover ni modificar. Muestra pequeños candados en lugar de tiradores.
- **Organizar > Desbloquear objeto** quita el bloqueo de la selección; **Desbloquear todos los objetos**, el de todos los objetos.

El menú contextual muestra siempre la entrada adecuada de las dos.

## Enlaces y texto alternativo {#links}

Un **enlace** hace que en el PDF se pueda hacer clic en un objeto o en un fragmento de texto: lleva a una página web, a una dirección de correo electrónico, a un número de teléfono o a otra página del documento. Así, una invitación lleva directamente a la inscripción y una oferta, a la tienda. Un **texto alternativo** describe en una frase una imagen o un gráfico para las personas que no ven lo que muestra; los lectores de pantalla lo leen en voz alta.

| Dónde | Enlace | Texto alternativo |
|---|---|---|
| Menú | **Edición > Enlace …** | **Edición > Texto alternativo …** |
| Menú contextual (clic con el botón derecho en el objeto) | **Enlace …** | **Texto alternativo …** |
| Al escribir (clic con el botón derecho en el texto) | **Enlace …** para el fragmento seleccionado | – |
| Teclado | `Ctrl+H` («H» de hipervínculo), en ambas perspectivas; al escribir, para el fragmento seleccionado | – |
| Ventana acoplable [Propiedades de objeto](05-fuellung-kontur.md#docker-properties) | campo **Enlace:** | campo **Texto alternativo:** |

Si pasa el ratón por encima de un objeto con enlace, la información sobre herramientas muestra la dirección. Al escribir, los fragmentos de texto con enlace aparecen subrayados con una fina línea azul de puntos; esta línea solo se ve en pantalla, no en la impresión.

### Insertar enlace {#dlg-link}

1. Seleccione el objeto o, al escribir, marque el texto. Sin selección, TANGENTA toma el enlace que hay bajo el cursor o la palabra en la posición del cursor.
2. Elija **Enlace …** (o `Ctrl+H`).
3. Elija el tipo, introduzca la dirección y haga clic en **OK**.

| Tipo | Entrada | Se guarda como |
|---|---|---|
| **Sitio web** | `www.ejemplo.com` o una dirección completa | `https://www.ejemplo.com` (si falta `https://`, TANGENTA lo añade) |
| **Correo electrónico** | `nombre@ejemplo.com` | `mailto:nombre@ejemplo.com` |
| **Teléfono** | `+41 71 123 45 67` (se permiten espacios, `-`, `/` y paréntesis) | `tel:+41711234567` |
| **Página del documento** | la página de la lista | salto a esa página |

Debajo del campo se indica lo que se guardará o, en rojo, por qué la entrada no es válida; **OK** solo funciona con una dirección válida. Si escribe una dirección de correo electrónico o un número de teléfono en **Sitio web**, TANGENTA reconoce por sí mismo el tipo correcto. TANGENTA nunca acepta otros tipos de direcciones (como `javascript:` o `file:`).

Con texto, **Subrayar el texto enlazado** está preseleccionado para que en el PDF se vea dónde se puede hacer clic. Si sigue escribiendo al final de un enlace, el texto nuevo ya no forma parte de él.

**Quitar enlace** aparece cuando ya existe un enlace; con texto, desaparece también su subrayado. Cada cambio es un paso de **Deshacer**.

Con la opción de [Corrección rápida](20-optionen.md#opt-text-quickcorrect) **Crear hipervínculos automáticamente**, las direcciones web (`www.…`, `https://…`) y las direcciones de correo electrónico se convierten en enlaces ya al escribir, en cuanto les sigue un espacio o el final del párrafo.

### Texto alternativo {#dlg-alt-text}

1. Seleccione la imagen o el gráfico.
2. Elija **Texto alternativo …**.
3. Describa en una frase lo que se ve y haga clic en **OK**.

A la izquierda del cuadro de diálogo ve una vista previa de la selección. El contador de debajo recomienda unos 150 caracteres como máximo; los saltos de línea se convierten en espacios. La decoración pura (líneas, fondos) no necesita texto alternativo. Un texto alternativo en un grupo o en un marco de imagen se aplica también a la imagen que contiene.

### Qué llega a la salida {#links-output}

| Salida | Enlaces | Texto alternativo |
|---|---|---|
| **Compartir como PDF**, **PDF para enviar** | zonas en las que se puede hacer clic sobre el objeto o, línea por línea, sobre el fragmento de texto, también giradas y en cada página; se pueden desactivar con **Incluir hipervínculos** | como descripción del enlace, si el objeto tiene un enlace |
| **Archivo > Exportar …** como PDF | se puede hacer clic en ellos (también sin Ghostscript) | como arriba |
| **SVG** y **HTML** | `<a>` sobre el objeto; en HTML, los enlaces a páginas saltan a la sección de esa página | `<title>` y `aria-label` con el rol «imagen» |
| **PDF/X** y **PDF para la imprenta** | se omiten (la norma prohíbe las zonas en las que se puede hacer clic en el formato final) | – |

> **Límite:** TANGENTA todavía no genera un PDF accesible completamente etiquetado (PDF/UA), con orden de lectura y texto alternativo en cada imagen; Qt y Ghostscript no escriben ninguna estructura para el contenido de la página. Por eso, en el PDF el texto alternativo solo figura en los objetos con enlace. Para páginas web y SVG está completo.

La [comprobación previa](12-dateien.md#dlg-pdf) avisa, si lo desea, de las imágenes sin texto alternativo: pestaña **Documento**, **Avisar de imágenes sin texto alternativo**.

## Dar forma: soldar, recortar, intersectar

Con los comandos de modelado se combinan varios objetos en contornos nuevos. Están disponibles en **Organizar > Dar forma**, como botones en la barra de propiedades (en cuanto hay al menos dos objetos seleccionados) y en la ventana acoplable **Dar forma**.

<!-- Imagen: resultado de Soldar, Recortar e Intersección con dos círculos -->

| Comando | Resultado |
|---|---|
| Soldar | todos los objetos se funden en un solo contorno |
| Recortar | el destino pierde lo que cubren los demás objetos; los demás se conservan |
| Intersección | objeto nuevo a partir del área común; los originales se conservan |
| Simplificar | cada objeto pierde lo que cubren los objetos situados encima |
| Delante menos detrás | el objeto más adelantado menos todos los demás; los demás desaparecen |
| Detrás menos delante | el objeto más atrasado menos todos los demás; los demás desaparecen |
| Límite | contorno nuevo alrededor de todo, sin huecos y sin relleno, encima de los objetos; los originales se conservan |

Desde el menú y la barra de propiedades, el **destino** de Soldar, Recortar e Intersección es el último objeto seleccionado. El resultado adopta el estilo del destino. Las líneas abiertas se conservan como segmentos de línea en la medida en que quedan dentro del área del otro objeto.

**Con imágenes:** cuando interviene una imagen, el resultado no es una curva sino un SuperClip con máscara; la imagen y la
forma se conservan. Una imagen recortada corta con su motivo, no con el rectángulo de la imagen: Recortar quita el motivo del
destino, Intersección conserva solo la parte del destino que queda dentro del motivo. Soldar y Simplificar no funcionan con imágenes. Véase
[Imágenes como máscara](07-effekte.md).

**Con margen:** a la derecha de los botones Recortar e Intersección de la barra de propiedades, la casilla **Espaciado** activa
un margen; el control deslizante (hasta 20 mm) y el campo (hasta 1000 mm) lo ajustan. Al **recortar**, el objeto que corta actúa
como si fuera más grande en el valor del margen: queda espacio alrededor de la herramienta, y la herramienta en sí no cambia (p. ej., texto sobre un
área con 2 mm de espacio alrededor de las letras). La **intersección** se reduce en el valor del margen y así mantiene la distancia
con ambos originales. Las esquinas del margen son redondeadas, como con la herramienta Silueta. El margen también se aplica desde el
menú; con imágenes, el marco del SuperClip se hace más grande o más pequeño en consecuencia (si la herramienta en sí es una imagen, corta
sin margen).

[Vídeo: Diseñar una carta de menú completa – patrones, soldar, fotos y tipografía](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Ventana acoplable Dar forma {#docker-shaping}

**Organizar > Dar forma > Dar forma …** abre la ventana acoplable **Dar forma**. Muestra una vista previa de la operación elegida y le permite decidir qué queda de los originales.

1. Seleccione los objetos de origen.
2. Elija la operación en la ventana acoplable.
3. Active o desactive **Conservar objeto de origen** y **Conservar objeto de destino**. Predeterminado: Recortar conserva el origen, Intersección conserva ambos.
4. Haga clic en **Soldar con**, **Recortar** o **Intersectar con** y luego en el objeto de destino. Para las demás operaciones, haga clic en **Aplicar**; se aplican a la selección.

**Líneas abiertas gruesas como áreas (desde 0,5 mm de contorno)** (activado): las líneas abiertas con un contorno grueso se sueldan, recortan e intersectan con su anchura visible. Así puede, por ejemplo, cortar un rótulo en franjas con trazos gruesos. Las líneas más finas, o con la opción desactivada: solo la línea en sí, como antes.

## Convertir en curvas

- **Organizar > Convertir en curvas** (`Ctrl+Q`) convierte un rectángulo, una elipse, un polígono, un texto y otras formas básicas en una curva cuyos nodos puede editar libremente. Los trazos de medios artísticos se dividen en el proceso. Las propiedades de la forma básica (por ejemplo, el radio de esquina) ya no se pueden cambiar después.
- **Organizar > Convertir contorno en objeto** (`Ctrl+Shift+Q`) convierte el contorno en un área rellena, por ejemplo para plóteres de corte.
- **Organizar > Unir curvas** une los extremos próximos entre sí de las curvas abiertas seleccionadas. Si el final coincide con su propio inicio, la curva se cierra.

## Editar nodos con Forma

Las curvas se editan con la herramienta [Forma](03-werkzeuge.md#tool-shape) (`F10`). Seleccione la curva y cambie a Forma, o haga clic en la curva con Forma.

<!-- Imagen: curva con nodos seleccionados, puntos de control y menú de nodos -->

### Seleccionar y mover nodos

- Un clic en un nodo lo selecciona, `Shift`+clic lo añade a la selección, un marco en una zona vacía selecciona varios. **Edición > Seleccionar todo > Nodos** (`Ctrl+Shift+Alt+A`) los selecciona todos.
- Arrastrar mueve los nodos seleccionados; `Ctrl` restringe a horizontal o vertical.
- Un clic en un segmento selecciona su nodo final. Arrastrar un segmento de curva lo curva.
- Los nodos seleccionados muestran los puntos de control de los segmentos de curva contiguos; arrástrelos para cambiar la curvatura.

### Añadir y eliminar nodos

- Un doble clic en la línea añade allí un nodo.
- Un doble clic en un nodo lo elimina; `Del` elimina todos los nodos seleccionados.
- **Añadir nodo** en la barra de propiedades añade un nodo nuevo en el centro del segmento anterior a cada nodo seleccionado.

### Comandos de nodo

Los comandos están en la barra de propiedades y en el menú de nodos (clic derecho en un nodo):

| Comando | Efecto |
|---|---|
| Añadir nodo / Eliminar nodo | véase más arriba |
| Convertir en línea | el segmento se vuelve recto |
| Convertir en curva | el segmento recibe puntos de control y se puede curvar |
| Nodo asimétrico | los puntos de control son independientes: se crea una esquina |
| Nodo suave | los puntos de control están en una línea, pero pueden tener longitudes distintas |
| Nodo simétrico | los puntos de control están en una línea y tienen la misma longitud |
| Cerrar/abrir curva | une el inicio y el final, o abre la curva |
| Invertir dirección | invierte la dirección del trayecto (importante, por ejemplo, para las puntas de flecha) |

Los tipos de nodo solo existen para nodos con segmentos a ambos lados. Para unir curvas separadas, use **Organizar > Unir curvas**; para separar subtrayectos, use **Separar** (`Ctrl+K`).

### Transformar varios nodos

Cuando hay varios nodos seleccionados, **Estirar y escalar nodos** o **Rotar o inclinar nodos** coloca un marco a su alrededor, y los transforma como si fueran objetos (`Shift`: desde el centro, `Ctrl`: pasos de 15° al girar). **Reflejar nodos horizontalmente** y **Reflejar nodos verticalmente** reflejan los nodos seleccionados.

[Vídeo: Cenefa ornamental a partir de un cuadrado – girar nodos con la herramienta Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Formas básicas sin conversión

- **Rectángulo:** arrastrar un nodo de esquina redondea las esquinas, también en rectángulos girados o inclinados. Si **Esquinas iguales** está desactivado, solo esa esquina.
- **Elipse:** arrastrar el nodo hacia dentro crea un sector; hacia fuera, un arco (`Ctrl`: pasos de 15°).
- **Polígono y estrella:** un nodo arrastra consigo todos los nodos correspondientes. Arrastrar las esquinas crea una estrella; arrastrar los puntos medios de los lados crea un polígono de lados curvos. `Ctrl` restringe a la dirección radial.

## Ventana acoplable Esquinas {#docker-corners}

La ventana acoplable **Esquinas** (**Ventana > Ventanas acoplables > Esquinas**) edita las esquinas agudas de curvas y formas básicas.

1. Seleccione los objetos. Si solo deben cambiar determinadas esquinas, seleccione esos nodos con Forma.
2. Elija **Redondear**, **Festonear** o **Biselar**.
3. Introduzca el **Radio** (al biselar, la **Distancia**) en mm.
4. Haga clic en **Aplicar**.

La nota de la ventana acoplable indica sobre qué actúa: todas las esquinas agudas de la selección o solo los nodos seleccionados. Las formas básicas se convierten en curvas en el proceso; la posición, el estilo y los efectos se conservan. El radio está en mm, también en objetos escalados.

[Vídeo: Patrón de cubos a partir de hexágonos – redondear esquinas y Relleno inteligente](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Ajuste {#snapping}

Al dibujar, mover y escalar, los puntos se ajustan a otros objetos, a las líneas guía, a la cuadrícula y a la página. Una indicación junto al punto de ajuste muestra a qué se ha ajustado.

- **Escalado proporcional** (arrastrar una esquina): la esquina arrastrada se ajusta y se mantiene la relación de aspecto. Si se ajusta a una línea guía vertical u horizontal, esa línea determina el nuevo tamaño.
- **Herramienta Forma:** los nodos y los puntos de control también se ajustan mientras los arrastra, incluso cuando cambia la forma de una imagen.
- El alcance del ajuste se indica en píxeles de pantalla (**Radio de ajuste**, véase más abajo). Por eso, con el zoom alejado abarca más milímetros de la página y, con el zoom acercado, menos.

El ajuste se activa y desactiva en **Ver > Ajustar a**:

| Entrada | Tecla |
|---|---|
| Líneas guía | – |
| Objetos | `Alt+Z` |
| Página | – |
| Cuadrícula | `Ctrl+Y` |
| Guías dinámicas | `Alt+Shift+D` |
| Guías de alineación | `Alt+Shift+A` |
| Cuadrícula de línea base | – |

**Ver > Ajustar a > Configuración …** abre la página **Ajustar a objetos** de las opciones. Allí se ajusta:

- **Radio de ajuste** en píxeles: lo cerca que debe llegar el ratón.
- **Mostrar las marcas de posición de ajuste** y **Sugerencia en pantalla**.
- Los tipos de ajuste: **Nodo**, **Intersección**, **Punto medio**, **Cuadrante**, **Tangente**, **Perpendicular**, **Borde**, **Centro**, **Línea de base del texto**.

Las **Guías dinámicas** muestran líneas temporales a través de los puntos de ajuste mientras dibuja (con una sugerencia en pantalla de ángulo y distancia). Las **Guías de alineación** muestran cuándo los bordes o los centros del objeto arrastrado se alinean con otros objetos. Sus ajustes están en las páginas de opciones del mismo nombre. El capítulo [Páginas y capas](11-seiten-ebenen.md#guides) describe las líneas guía, la cuadrícula y la cuadrícula de línea base.

### Distancias iguales y centro de la página {#equal-spacing}

Si mueve un objeto junto a otros, se ajusta en cuanto su distancia al vecino es igual que la distancia del otro lado o que la distancia entre los vecinos más próximos. Unos segmentos violetas con la medida en mm muestran las distancias iguales, en horizontal en una fila y en vertical en una columna. Al mover, el objeto también se ajusta al centro horizontal y al centro vertical de la página; una línea discontinua lo indica. Al cambiar el tamaño, TANGENTA también muestra las distancias iguales y se ajusta a ellas.

Así distribuye tres o más objetos de forma uniforme sin medir. Esto funciona en ambas perspectivas. Se desactiva en **Herramientas > Opciones > Espacio de trabajo > Guías de alineación** con **Mostrar distancias iguales** (véase [Guías de alineación](20-optionen.md#opt-ws-alignment-guides)).

## Gráficos {#charts}

Un gráfico muestra números como columnas, barras, líneas, áreas, sectores circulares, anillo o indicador de progreso. Es un objeto propio: los números se guardan en el documento y el gráfico se vuelve a dibujar con cada cambio. Es un gráfico vectorial y se mantiene nítido a cualquier tamaño; el texto usa la fuente predeterminada del documento.

> **Procedimiento:** paso a paso en [Gráfico a partir de una tabla de Excel o Calc](18-ablaeufe.md#workflow-chart).

| Tipo | Para qué | Particularidades |
|---|---|---|
| **Gráfico de columnas** | comparar valores, por ejemplo la facturación por trimestre | también apilado |
| **Gráfico de barras** | como las columnas, pero en horizontal; adecuado para nombres largos | también apilado |
| **Gráfico de líneas** | evolución a lo largo del tiempo | suavizado, con puntos |
| **Gráfico de áreas** | evolución con el área rellena | también apilado, suavizado |
| **Gráfico circular** | partes de un todo | solo la primera serie |
| **Gráfico de anillos** | como el circular, con un agujero en el centro | solo la primera serie |
| **Indicador de progreso** | un valor respecto a un máximo, como anillo o barra, con un número grande | solo el primer valor |

Todos los tipos salvo el indicador de progreso existen también **en 3D**: columnas y barras se presentan como prismas, cilindros, conos o pirámides delante de un suelo y una pared trasera con las líneas de la cuadrícula, el gráfico circular y el anillo están inclinados y tienen una pared lateral, líneas y áreas se disponen como cintas una detrás de otra. Los cuerpos se sombrean en tonos graduados del color de la serie (luz desde arriba a la izquierda); ejes, valores y leyenda permanecen planos. También en 3D todo sigue siendo gráfico vectorial.

### Insertar

- **Insertar > Gráfico > Gráfico …** abre el cuadro de diálogo [Datos del gráfico](#dlg-chart): elija el tipo, escriba o pegue los números y haga clic en **Insertar**.
- **Insertar > Gráfico > Gráfico de columnas** (y los demás tipos) inserta el gráfico directamente con datos de ejemplo en el centro de la página visible.
- En «Sencillo»: pestaña **Elementos**, sección **Gráficos**, con plantillas como «Columnas 100 %», «Medio anillo» e «Indicador» (véase [Gráficos en «Sencillo»](21-einfach.md#simple-elemente-charts)).

Un gráfico nuevo toma los colores del documento: los colores corporativos si hay un paquete de CI vinculado; si no, los colores propios de la paleta del documento y, si tampoco los hay, los colores predeterminados. Insertar es un paso de deshacer.

### Modificar

- Un **doble clic** en el gráfico o **Editar datos del gráfico …** en el menú contextual (clic con el botón derecho) abre el cuadro de diálogo [Datos del gráfico](#dlg-chart) con todos los ajustes.
- Para un gráfico seleccionado, la **barra de propiedades** muestra la posición y el tamaño, el **Tipo de gráfico**, según el tipo **Apilado** (y entonces también **100 % (proporciones)**), **Suavizado**, **Mostrar puntos** y **Semicírculo** (circular, anillo; en el progreso, **Semicírculo (indicador)**), la **Leyenda** (ninguna, arriba, a la derecha, abajo), **Mostrar valores**, **3D** (activado, con además **Forma del cuerpo**, **Profundidad en porcentaje** e **Inclinación**), en circular y anillo **Separar piezas en porcentaje**, **Editar datos del gráfico …** y los colores (un clic en la muestra de color muestra el color de cada serie para cambiarlo).
- En «Sencillo», la barra contextual muestra **Tipo**, **Editar datos …**, **Colores**, **Leyenda**, Mostrar valores y Apilado y **3D** (un menú: **Representación 3D** activada y desactivada, forma del cuerpo, inclinación **Plana de frente**, **Ligeramente desde arriba** o **Muy inclinada desde arriba**, en circular y anillo **Separar piezas**; véase [La barra contextual](21-einfach.md#simple-context)).
- Mueva, escale y gire el gráfico como cualquier otro objeto. El tamaño de fuente de las etiquetas se ajusta en el cuadro de diálogo.

Cada cambio de los datos o de los ajustes es un paso de deshacer.

### Convertir en formas y textos

**Organizar > Convertir en curvas** (`Ctrl+Q`) convierte el gráfico en un grupo normal de formas y textos; en «Sencillo», **Más … > Convertir en formas y textos**. Después puede diseñar cada columna y cada etiqueta por separado, pero ya no puede cambiar los números. Es un paso de deshacer.

### Salida y límites

- En pantalla, al imprimir, en el PDF, en las imágenes y en SVG y EPS, el gráfico aparece como gráfico vectorial; en el PDF, las etiquetas siguen siendo texto real en el que se puede buscar.
- Los formatos sin gráficos propios (por ejemplo CDR, AI y DXF) lo reciben como grupo de curvas y textos.
- Un gráfico tiene como máximo 100 categorías y 12 series.
- Las versiones anteriores de TANGENTA (hasta la 0.95) no conocen los gráficos y no pueden abrir documentos que los contengan. Si alguien tiene que abrir el documento con una versión anterior, convierta antes los gráficos en formas y textos.

## Datos del gráfico {#dlg-chart}

Al insertar, el cuadro de diálogo se llama **Insertar gráfico**; al modificar, **Editar datos del gráfico**. Arriba se elige el tipo; a la izquierda están los datos; a la derecha, la vista previa y, debajo, las pestañas **Apariencia** y **Colores y fuente**. La vista previa muestra cada cambio al instante. **Insertar** u **Aceptar** lo aplica todo en un paso de deshacer; **Cancelar** lo descarta.

### Tipo

Los botones de arriba muestran los siete tipos con una pequeña imagen en los colores elegidos: **Gráfico de columnas**, **Gráfico de barras**, **Gráfico de líneas**, **Gráfico de áreas**, **Gráfico circular**, **Gráfico de anillos** e **Indicador de progreso**. Un clic cambia el tipo; los datos se mantienen.

### Datos

La tabla está organizada como en una hoja de cálculo:

- La **primera fila** contiene los nombres de las series, por ejemplo «2025» y «2026».
- La **primera columna** contiene las categorías, por ejemplo de «T1» a «T4» o los meses.
- En las demás celdas están los números. Escríbalos como de costumbre, en español con coma (`12,5`).

Debajo de la tabla se indica cuántas categorías y series hay. Las celdas sin un número válido aparecen en rojo y quedan vacías en el gráfico.

| Botón | Efecto |
|---|---|
| **Añadir categoría (fila)** | fila nueva al final |
| **Quitar las filas seleccionadas** | elimina las categorías seleccionadas |
| **Añadir serie (columna)** | columna nueva al final |
| **Quitar las series seleccionadas** | elimina las series seleccionadas |
| **Tomar la tabla del portapapeles (Excel, LibreOffice Calc)** | sustituye los datos por la tabla copiada |
| **Importar tabla (CSV, Excel, Calc) …** | lee un archivo: `.csv`, `.tsv`, `.txt`, `.xlsx` u `.ods` |

**Pegar desde Excel o Calc:** en la hoja de cálculo, seleccione las celdas junto con los encabezados, cópielas (`Ctrl+C`), haga clic en la tabla del cuadro de diálogo y pulse `Ctrl+V`. TANGENTA reconoce por sí mismo si la primera fila contiene nombres y la primera columna categorías. Si al importar el archivo no contiene ninguna tabla o ningún número, el cuadro de diálogo lo indica.

Si la primera columna solo contiene años como «2020» a «2026», bajo un encabezado como «Año» o una esquina vacía, también cuentan como categorías. `Ctrl+V` pega a partir de la celda elegida, como en una hoja de cálculo; **Tomar la tabla del portapapeles**, en cambio, sustituye todos los datos.

### Apariencia

| Campo | Efecto | Se aplica a |
|---|---|---|
| **Título:** | encabezado sobre el gráfico; vacío = sin título | todos |
| **Leyenda:** | **Ninguna**, **Arriba**, **A la derecha** o **Abajo** | todos excepto el progreso |
| **Mostrar valores** | escribe el número en cada columna, cada punto o cada sector | todos excepto el progreso |
| **Líneas de cuadrícula** | líneas auxiliares en los valores del eje, detrás de las columnas y las líneas | columnas, barras, líneas, áreas |
| **Apilado** | series unas sobre otras en lugar de una junto a otra | columnas, barras, áreas |
| **Suavizado** | curvas redondeadas en lugar de esquinas | líneas, áreas |
| **Mostrar puntos** | puntos en los valores | líneas |
| **Unidad:** | signo tras los números, por ejemplo %, CHF, € o kg; vacío = ninguno | todos |
| **Decimales:** | **Automático** o de 0 a 4 | todos |
| **Ángulo inicial:** | dónde empieza el primer sector (de 0 a 359 grados) | circular, anillo |
| **Tamaño del agujero:** | tamaño del agujero en porcentaje | anillo, progreso como anillo |
| **Máximo:** | el valor que corresponde al anillo o a la barra completos (100 = porcentaje) | progreso |
| **Estilo:** | **Anillo** o **Barra** | progreso |
| **3D:** | activar o desactivar la **Representación 3D**; **Profundidad** en porcentaje (50 % = columnas tan profundas como anchas, circular y anillo con un cuarto del radio de grosor) e **Inclinación** en grados (de 10 a 80: cuánto se mira desde arriba) | todos excepto el progreso |
| **Forma del cuerpo:** | **Prisma**, **Cilindro**, **Cono** o **Pirámide**; apilados, conos y pirámides forman un único cuerpo por categoría con la punta en la suma | columnas, barras en 3D |
| **Separar:** | desplaza los sectores hacia fuera ese porcentaje del radio, **Todos los sectores** o solo uno (también en plano) | circular, anillo |

### Colores y fuente

| Campo | Efecto |
|---|---|
| **Gama de colores:** | **Colores corporativos (CI «…»)** si hay un paquete de CI vinculado, **Colores del documento**, **Predeterminado**, **Tonos azules**, **Tonos cálidos**, **Tonos verdes**, **Escala de grises** o **Colores personalizados**. La gama «Predeterminado» está elegida de modo que los colores contiguos se distingan también con alteraciones de la visión de los colores. |
| **Por serie:** o **Por categoría:** | un botón de color por serie; en el circular y el anillo, por categoría; un color propio cambia la gama a **Colores personalizados** |
| **Texto:** | color de las etiquetas |
| **Fondo:** | activar o desactivar el **Área detrás del gráfico** y elegir su color |
| **Tamaño de fuente:** | tamaño de las etiquetas en puntos |
| **Esquinas de las columnas:** | esquinas redondeadas en mm (columnas, barras) |
| **Grosor de línea:** | grosor de la línea en mm (líneas, áreas) |
