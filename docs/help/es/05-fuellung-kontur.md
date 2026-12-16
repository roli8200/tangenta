# Relleno y contorno

Cada objeto tiene un relleno (el área) y un contorno (la línea del borde). Este capítulo muestra cómo elegir colores, crear rellenos degradados, patrones y rellenos de malla, y cómo ajustar contornos con grosor, estilo de línea, esquinas y puntas de flecha.

## Visión general

Puede acceder al relleno y al contorno de varias maneras:

- **Paleta de colores** en el borde derecho de la ventana: el clic izquierdo rellena, el clic derecho colorea el contorno.
- **Organizar > Relleno** y **Organizar > Contorno** con todos los tipos de relleno y comandos de contorno. Los mismos comandos están en los menús desplegables **Relleno** y **Contorno** de la caja de herramientas.
- **Barra de propiedades**: grosor de contorno, estilo de línea y puntas de flecha del objeto seleccionado.
- **Ventana acoplable Propiedades de objeto** (`Alt+Enter`): relleno, contorno, transparencia y modo de fusión de un vistazo.

| Comando | Atajo |
|---|---|
| Relleno uniforme … | `Shift+F11` |
| Relleno degradado … | `F11` |
| Pluma de contorno … | `F12` |
| Color de contorno … | `Shift+F12` |
| Relleno interactivo (herramienta) | `G` |
| Relleno de malla (herramienta) | `M` |
| Propiedades de objeto | `Alt+Enter` |

> **Consejo:** Si no hay nada seleccionado al elegir un color, este se convierte en el predeterminado para los objetos que dibuje después.

## Paleta de colores

La paleta de colores muestra los colores estándar como muestras de color. La muestra **Ninguno** (tachada) quita el relleno o el contorno.

- **Clic izquierdo** en una muestra de color: relleno de los objetos seleccionados.
- **Clic derecho** en una muestra de color: color de contorno de los objetos seleccionados.
- **Arrastrar un color**: si arrastra una muestra de color con el botón izquierdo del ratón sobre un objeto, ese objeto recibe el color como relleno, aunque no esté seleccionado. Con la herramienta **Relleno interactivo**, un color arrastrado colorea un nodo del relleno degradado o añade un nodo nuevo en la línea de degradado.
- El botón de la parte superior de la paleta (**Desplegar paleta de colores**) muestra todos los colores en columnas, uno junto a otro.
- Si no caben todos los colores en la barra, desplácese con las flechas o con la rueda del ratón.
- Al pasar el ratón por encima de una muestra de color, la información sobre herramientas muestra el nombre, los valores RGB y el valor hexadecimal del color.

Los colores propios se añaden con el **Cuentagotas de color** (véase «Tomar colores con el cuentagotas» más abajo).

<!-- Imagen: paleta de colores, desplegada a la derecha, con información sobre herramientas sobre una muestra de color -->

## Paleta del documento

La **paleta del documento** es la barra de colores de la parte inferior, encima de la barra de estado (**Ventana > Paleta del documento**). Pertenece al documento y se guarda con él.

- Delante están **+** (color nuevo) y el campo **Ninguno**, seguidos de sus **colores propios**. Tras una línea fina aparecen automáticamente todos los demás colores usados en el documento (rellenos, colores de degradado, contornos, colores de texto).
- El **clic izquierdo** colorea el relleno de la selección; el **clic derecho**, el contorno. Una muestra se puede arrastrar al área de dibujo igual que en la paleta de colores.
- **Color nuevo**: haga clic en **+** para abrir el diálogo de color.
- **Tomar colores de la paleta de colores**: arrastre una muestra de la paleta de colores de la derecha (o del diálogo de color) a la paleta del documento.
- **Menú**: haga clic con el botón derecho en un lugar vacío o mantenga pulsado el botón derecho sobre una muestra. Ofrece **Nuevo color …**, **Añadir colores de la selección**, para los colores propios **Editar color …** y **Quitar de la paleta**, y para los colores usados **Conservar el color en la paleta**.

Los cambios en la paleta del documento se pueden deshacer.

## Elegir un color {#dlg-color}

El diálogo de color aparece siempre que se ajusta un único color: con **Organizar > Relleno > Relleno uniforme …** (`Shift+F11`), **Organizar > Contorno > Color de contorno …** (`Shift+F12`) y con cada campo de color de otros diálogos.

El diálogo tiene dos pestañas:

- **Modelos**: en **Modelo:**, elija entre RGB y HSB. En el campo grande ajusta la saturación y el brillo; en la franja vertical de al lado, el tono.
- **Paletas**: la **Paleta RGB predeterminada** como cuadrícula. Con el control deslizante **Tinta:** aclara el color elegido (100 = color pleno).

En el lado derecho del diálogo:

- **Cuentagotas** (icono arriba a la izquierda): haga clic en él y luego en cualquier lugar de la pantalla para tomar un color, incluso fuera de TANGENTA.
- **Vista previa**: el color anterior arriba, el color nuevo abajo.
- **Hex**: el valor del color como número hexadecimal, por ejemplo `1F5FAE`. Puede escribirlo directamente.
- Tres campos numéricos con los valores del modelo elegido (R, G, B o H, S, B).
- **Nombre:** elija un color con nombre de la paleta estándar.

Confirme con **Aceptar**.

## Relleno uniforme

Un relleno uniforme es un solo color.

1. Seleccione el objeto.
2. Haga clic en un color de la paleta, o elija **Organizar > Relleno > Relleno uniforme …** (`Shift+F11`) y ajuste el color en el [diálogo de color](#dlg-color).

**Organizar > Relleno > Sin relleno** hace transparente el interior del objeto; solo queda visible el contorno.

## Relleno degradado {#dlg-gradient}

Un relleno degradado pasa de un color a otro, a través de tantos colores intermedios como desee. Abra el diálogo con **Organizar > Relleno > Relleno degradado …** (`F11`). Si el objeto todavía no tiene un relleno degradado, el diálogo empieza con un relleno lineal del color de relleno anterior a blanco.

Ajustes del diálogo **Relleno degradado**:

| Campo | Efecto |
|---|---|
| **Tipo:** | **Lineal** (recto), **Radial** (circular desde el centro) o **Cónico** (alrededor del punto central) |
| **Desplazamiento del centro** – **Horizontal:** / **Vertical:** | desplaza el centro de los rellenos radiales y cónicos, en porcentaje del tamaño del objeto |
| **Ángulo:** | dirección del relleno en grados |
| **Relleno de borde:** | parte al inicio y al final que muestra el color final sin cambios (de 0 a 49 %) |

En **Mezcla de colores**, elija:

- **Dos colores**: **De:** y **A:** definen el color inicial y el final; el control deslizante **Punto medio:** mueve el punto en el que ambos colores se mezclan a partes iguales.
- **Personalizado**: en la barra de color añade tantos puntos de color como desee. Un clic selecciona un punto de color, arrastrar lo mueve, un doble clic añade uno nuevo, `Del` elimina el seleccionado. Para el punto seleccionado, ajuste **Posición:** (en %) y **Color:**.

La vista previa muestra el relleno con las proporciones del objeto.

![Diálogo Relleno degradado con un relleno personalizado de tres puntos de color](img/dlg-gradient.png)

### Editar el relleno directamente en el objeto

Con la herramienta **Relleno interactivo** (`G`) crea rellenos degradados directamente en el área de dibujo; véase también [Herramientas](03-werkzeuge.md#tool-fill).

1. Seleccione el objeto y pulse `G`.
2. Arrastre sobre el objeto: se crea un relleno lineal del color de relleno anterior a blanco a lo largo de la línea arrastrada.
3. Arrastre los puntos extremos para cambiar la dirección y la longitud.

Más acciones:

- **Hacer clic en un nodo**: junto al nodo aparece una pequeña ventana con el color, el cuentagotas, la transparencia del nodo y, en los nodos intermedios, su posición.
- **Doble clic en la línea de degradado**: añade allí un nodo con el color de ese punto.
- **Clic derecho en un nodo intermedio** o pulsar `Del`: lo quita.
- **Hacer clic en un color de la paleta** con un nodo seleccionado: colorea el nodo.
- **Arrastrar un color de la paleta sobre un nodo o la línea**: colorea el nodo o añade un nodo nuevo con ese color.
- Con dos colores, mueva el punto medio con el control deslizante del centro de la línea.

En la barra de propiedades ajusta **Tipo de relleno** (Sin relleno, Uniforme, Lineal, Radial, Cónico), **Color inicial**, **Color final**, **Ángulo del degradado** y **Relleno de borde**. **Relleno degradado …** abre el diálogo.

[Vídeo: Letra T como cinta plegada – Relleno inteligente y relleno degradado](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vídeo: Infografía con cintas de papel plegadas – rellenos degradados, brillo y tono](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Vídeo: Diseño de logotipos: gota de loto con la herramienta Bézier y rellenos degradados](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Relleno de patrón y de textura {#dlg-pattern}

**Organizar > Relleno > Relleno de patrón …** y **Organizar > Relleno > Relleno de textura …** abren el diálogo **Relleno de patrón y de textura**. En la parte superior, elija el tipo:

- **Dos colores**: un patrón de la lista en dos colores. **Primer plano:** y **Fondo:** definen los colores.
- **Mapa de bits**: una imagen se repite en mosaico. Con **Cargar imagen …** elige un archivo de imagen propio (PNG, JPEG, BMP, GIF, TIFF).
- **Textura**: una estructura generada de la lista en dos colores (**Color 1:**, **Color 2:**). **Aleatorizar** crea una variante nueva de la misma textura.

**Mosaico:** define el tamaño de una pieza del patrón en milímetros. La vista previa de la derecha muestra el resultado.

<!-- Imagen: diálogo Relleno de patrón y de textura con una textura seleccionada -->

## Relleno de malla

Un relleno de malla coloca una cuadrícula de nodos sobre el objeto; cada nodo tiene su propio color y los colores se mezclan suavemente entre ellos. Así se crean transiciones de color en varias direcciones, por ejemplo para brillos o tejidos.

1. Elija la herramienta **Relleno de malla** (`M`); véase también [Herramientas](03-werkzeuge.md#tool-mesh).
2. Haga clic dentro del objeto. La malla se crea con el color de relleno anterior.
3. Haga clic en un nodo y luego en un color de la paleta.

Más acciones:

- **Arrastrar nodos**: mueve los nodos seleccionados.
- `Shift`+clic: añade nodos a la selección o los quita de ella.
- Arrastrar dentro del objeto junto a los nodos: marco de selección sobre varios nodos.
- En la barra de propiedades, ajuste el **Número de columnas de la malla** y el **Número de filas de la malla**. **Borrar malla** lo convierte de nuevo en un relleno uniforme.

El valor predeterminado para las mallas nuevas está en **Herramientas > Opciones … > Espacio de trabajo > Caja de herramientas > Relleno de malla**.

<!-- Imagen: elipse con relleno de malla, malla con nodos seleccionados -->

## Contorno

El contorno es la línea que bordea un objeto o que forma una línea abierta.

La vía rápida:

- **Clic derecho** en un color de la paleta: color de contorno.
- **Organizar > Contorno**: **Línea finísima**, **0,25 mm**, **0,5 mm**, **1 mm**, **2 mm** ajustan el grosor directamente; **Sin contorno** lo quita.
- **Barra de propiedades**: el campo **Grosor de contorno** y la lista **Estilo de línea**. En las líneas con extremos abiertos se añaden **Punta de flecha al inicio** y **Punta de flecha al final**.

Si desea seguir editando el contorno como un objeto independiente que se puede rellenar, elija **Organizar > Convertir contorno en objeto** (`Ctrl+Shift+Q`).

### Pluma de contorno {#dlg-outline-pen}

Todos los ajustes del contorno se encuentran en el diálogo **Pluma de contorno**: **Organizar > Contorno > Pluma de contorno …** (`F12`).

| Ajuste | Efecto |
|---|---|
| **Color:** | color de contorno; **Sin contorno** quita el contorno |
| **Anchura:** | grosor de línea en mm |
| **Estilo:** | sólida o discontinua/punteada |
| **Esquinas** | **En ángulo**, **Redondeadas** o **Biseladas** |
| **Extremos de línea** | **Plano**, **Redondo** o **Cuadrado** |
| **Posición del contorno** | **Centrado** en el trayecto, completamente en el **Interior** o completamente en el **Exterior** |
| **Puntas de flecha** – **Inicio:** / **Final:** | punta de flecha en los extremos de la línea, por ejemplo Flecha abierta, Triángulo, Arpón, Círculo, Cuadrado, Rombo, Barra, Flecha doble, Punto |
| **Detrás del relleno** | el contorno queda detrás del relleno; de los contornos anchos solo sigue visible la mitad exterior |
| **Escalar con el objeto** | el grosor del contorno crece y disminuye al escalar el objeto |
| **Caligrafía** – **Estirar:** / **Ángulo:** | da a la plumilla forma de elipse: por debajo del 100 % la plumilla se vuelve más plana y el ángulo la gira. Así la línea es más gruesa o más fina según su dirección. **Predeterminado** restablece 100 % y 0° |
| **Anchura variable** | el grosor cambia a lo largo de la línea: valores preestablecidos como **Afilado en ambos extremos**, **Afilado al final**, **Abombado**, **Estrangulado** o **Pincelada**. En el perfil inferior, arrastre los puntos (grosor como múltiplo del grosor de contorno); un doble clic añade un punto, un clic derecho lo quita |

La **Vista previa:** de la derecha muestra un área y una línea abierta con los ajustes actuales.

![Diálogo Pluma de contorno con puntas de flecha y plumilla caligráfica](img/dlg-outline-pen.png)

[Vídeo: Dar forma a un texto: envoltura a partir de objeto, degradado dorado y doble contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Propiedades de objeto {#docker-properties}

La ventana acoplable **Propiedades de objeto** muestra las propiedades más importantes de la selección y permite cambiarlas directamente. Ábrala con **Edición > Propiedades de objeto** (`Alt+Enter`) o **Ventana > Ventanas acoplables > Propiedades de objeto**.

En la parte superior se muestra lo que está seleccionado (un objeto con su tipo, o el número de objetos). Debajo:

| Campo | Efecto |
|---|---|
| **Nombre:** | nombre propio del objeto; aparece en el Administrador de objetos y en la barra de estado (solo para un único objeto) |
| **Relleno:** | muestra el tipo o el color de relleno; un clic abre el diálogo de color para un relleno uniforme |
| **Contorno:** | muestra el color de contorno; un clic abre el diálogo de color |
| **Grosor de contorno:** | grosor en mm |
| **Estilo de línea:** | **Sólida** o uno de los estilos discontinuos |
| **Transparencia:** | transparencia uniforme en porcentaje |
| **Modo de fusión:** | cómo se combina el objeto con lo que hay debajo; véase [Efectos](07-effekte.md) |
| **Desenfoque:** | desenfoque gaussiano en mm |
| **Bloqueado** | bloquea el objeto contra la selección y los cambios |
| **Enlace:** | dirección web, dirección de correo electrónico, número de teléfono o `#seite-N`; las direcciones no válidas quedan con un borde rojo y no cambian nada. **…** abre el cuadro de diálogo [Enlace](04-objekte.md#dlg-link) |
| **Texto alternativo:** | breve descripción para lectores de pantalla; **…** abre el cuadro de diálogo [Texto alternativo](04-objekte.md#dlg-alt-text) |

## Tomar colores con el cuentagotas

Los cuentagotas comparten un menú desplegable en la caja de herramientas; véase también [Herramientas](03-werkzeuge.md#tool-eyedropper).

### Cuentagotas de color

1. Elija el **Cuentagotas de color**.
2. Haga clic en un punto del dibujo. El color se toma y se muestra como muestra de color junto al puntero del ratón; el puntero se convierte en un bote de pintura.
3. Haga clic dentro de un objeto para rellenarlo con el color. Un clic en el borde del objeto (o con la tecla `Shift` pulsada) aplica en cambio el color de contorno.

- `Ctrl`+clic toma un color nuevo, `Esc` descarta el color tomado.
- **Seleccionar del escritorio** en la barra de propiedades: toma un color de cualquier lugar de la pantalla, incluso en otro programa.
- **Añadir a la paleta**: el color tomado aparece como color propio en la paleta de colores.

### Cuentagotas de atributos

El **Cuentagotas de atributos** transfiere propiedades completas de un objeto a otros.

1. En la barra de propiedades, elija qué se transfiere: **Propiedades (relleno, contorno, texto)**, **Transformaciones (tamaño, rotación)** y/o **Efectos (transparencia, desenfoque)**.
2. Haga clic en el objeto de origen.
3. Haga clic, uno tras otro, en los objetos que deben recibir las propiedades.

`Ctrl`+clic toma un nuevo objeto de origen, `Esc` termina.

### Copiar propiedades {#dlg-copy-properties}

**Edición > Copiar propiedades de …** transfiere propiedades de forma selectiva a los objetos seleccionados: marque **Pluma de contorno (grosor, estilo de línea, flechas)**, **Color de contorno**, **Relleno** y/o **Propiedades de texto**, y luego haga clic en el objeto del que proceden las propiedades.
