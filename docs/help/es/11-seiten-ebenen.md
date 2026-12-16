# Páginas, capas y líneas guía

Un documento puede tener muchas páginas, además de una página maestra para todo lo que debe aparecer en cada página. Este capítulo muestra cómo añadir, organizar y cambiar el tamaño de las páginas, cómo trabajar con capas y con el Administrador de objetos, y cómo las líneas guía, las cuadrículas y las reglas le ayudan a colocar objetos con precisión.

## Páginas {#pages}

### Cambiar de página

- Haga clic en la pestaña de una página, en la parte inferior de la ventana del documento.
- Pulse `Page Up` / `Page Down`, o elija **Diseño > Página anterior** / **Diseño > Página siguiente**.
- Haga doble clic en una miniatura de la ventana acoplable [Páginas](#docker-pages).

### Insertar, eliminar y organizar páginas

Encontrará los comandos de página en el menú **Diseño**, en el menú contextual de una pestaña de página (clic derecho) y en la ventana acoplable **Páginas**:

| Comando | Efecto |
|---|---|
| **Insertar página** | abre el cuadro de diálogo **Insertar páginas**: **Número de páginas:**, **Insertar:** **Antes** o **Después**, respecto a **Página:** |
| **Insertar página antes** / **Insertar página después** | una página vacía directamente junto a la actual (menú contextual) |
| **Duplicar página …** | copia la página; elija **Antes de la página seleccionada** o **Después de la página seleccionada** y **Copiar solo las capas** (página vacía con las mismas capas) o **Copiar capas y contenido** |
| **Cambiar nombre de página …** | un **Nombre de página:** propio; si el campo se queda en «Página n», la página conserva su nombre automático |
| **Mover página …** | mueve la página a una **Nueva posición:** |
| **Eliminar página** | elimina la página actual junto con su contenido |
| **Cambiar orientación de página** | cambia entre vertical y horizontal |

La forma más rápida de reordenar páginas es arrastrar una pestaña de página a una nueva posición.

### Insertar páginas {#dlg-insert-pages}

**Diseño > Insertar página** (también **Insertar páginas …** en el menú contextual de una pestaña de página o en la ventana acoplable Páginas):

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Número de páginas:** | cuántas páginas vacías (de 1 a 999) | 1 |
| **Insertar:** | **Antes** o **Después** | Después |
| **Página:** | antes o después de qué página | la actual |

En un documento multilingüe, las páginas nuevas se crean en todos los idiomas.

### Duplicar página {#dlg-duplicate-page}

**Diseño > Duplicar página …** copia la página actual:

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Insertar página nueva:** | **Antes de la página seleccionada** o **Después de la página seleccionada** | Después |
| **Copiar solo las capas** | una página vacía con las mismas capas | |
| **Copiar capas y contenido** | una copia completa con todos los objetos | activado |

### Mover página {#dlg-move-page}

**Diseño > Mover página …** coloca una página en otra posición:

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Página:** | qué página (número) | la actual |
| **Nueva posición:** | a qué posición pasa; las demás se desplazan | la actual |

Es más rápido arrastrar la pestaña de página o la miniatura de la ventana acoplable Páginas a la nueva posición.

> **Consejo:** Si ha eliminado una página por error, **Edición > Deshacer** la recupera.

### Tamaño de página

Cuando no hay nada seleccionado, la barra de propiedades de la herramienta Selección muestra los ajustes de la página:

| Campo | Efecto |
|---|---|
| **Tamaño de papel** | un tamaño estándar como A4, o **Personalizado** |
| **Anchura de página**, **Altura de página** | dimensiones personalizadas; la página crece o se reduce por igual en todos los lados y el contenido queda en el centro |
| **Vertical**, **Horizontal** | orientación |
| **Todas las páginas** / **Página actual** | si el tamaño se aplica a todas las páginas o solo a la actual |
| **Unidades:** | unidad de medida de las reglas y de todos los campos numéricos |
| **Distancia de desplazamiento (teclas de flecha)** | cuánto mueve un objeto una pulsación de una tecla de flecha |
| **Distancia de duplicado horizontal** / **Distancia de duplicado vertical** | desplazamiento al duplicar |

Para más opciones, vaya a **Herramientas > Opciones … > Documento > Tamaño de página** (`Ctrl+J`), entre ellas **Aplicar el tamaño solo a la página actual**, **Mostrar borde de página** y **Sangrado:**.

En la vista de varias páginas también puede cambiar el tamaño de una página con el ratón (consulte más abajo).

[Vídeo: Gestionar varias páginas: ventana acoplable Páginas y vista de varias páginas](https://www.youtube.com/watch?v=snarzYb2rqY)

## Ventana acoplable Páginas {#docker-pages}

La ventana acoplable **Páginas** (**Ventana > Ventanas acoplables > Páginas**) muestra todas las páginas como miniaturas.

- **Buscar**: filtra las páginas por nombre.
- **Añadir página**: inserta una página vacía después de la página actual.
- **Eliminar página**: elimina la página actual.
- **Vista de varias páginas**: activa y desactiva la vista de varias páginas.
- **Configuración de la vista de varias páginas** (icono de engranaje): **Disposición:** **Cuadrícula**, **Horizontal** o **Vertical**, además de **Columnas:** y **Espaciado:**.
- **Opciones**: todos los comandos de página en forma de menú.
- En la parte inferior, elija **Vista de lista** o **Vista de cuadrícula**, y use el control deslizante para establecer el **Tamaño de miniaturas**.

Arrastre una miniatura a otra posición para mover la página; una línea azul muestra el punto de inserción. Haga doble clic en una miniatura para mostrar la página.

![Ventana acoplable Páginas en vista de cuadrícula con seis miniaturas](img/docker-pages.png)

## Vista de varias páginas

**Ver > Vista de varias páginas** muestra todas las páginas una junto a otra; todas siguen siendo editables. **Ver > Ajustar a todas las páginas** aplica un zoom para que todas las páginas sean visibles.

- Haga clic dentro de una página para convertirla en la página actual.
- Arrastre objetos de una página a otra.
- Haga clic en el nombre de una página para seleccionar la página; haga clic derecho en él para mostrar los comandos de página.
- Cuando hay una página seleccionada, arrastre sus tiradores para hacerla más grande o más pequeña. Mantenga pulsada `Shift` para que permanezca centrada.

La disposición se establece en la ventana acoplable **Páginas**, con el icono de engranaje.

<!-- Imagen: vista de varias páginas con cuatro páginas en cuadrícula, una página seleccionada -->

## Vista de libro {#book-view}

> **Procedimientos:** paso a paso en [Libros y documentos largos](18-ablaeufe.md#workflow-book) y [Cuadernillo con grapado a caballete](18-ablaeufe.md#workflow-booklet).

**Ver > Vista de libro** muestra el documento como un folleto que está sobre la mesa delante de usted. Al principio solo ve la portada; el canto de la derecha muestra las páginas que aún quedan por venir. Después, siempre quedan dos páginas abiertas una junto a otra: 2 y 3, 4 y 5 … La última página (contraportada) queda sola a la izquierda.

- **Pasar páginas:** haga clic en la esquina doblada de abajo a la derecha; se levanta cuando el ratón pasa por encima. La hoja gira alrededor del lomo y, a continuación, tiene delante la siguiente doble página. La esquina doblada de abajo a la izquierda pasa hacia atrás. `Page Down` y `Page Up` también pasan páginas.
- **Diseñar:** las dos páginas de la doble página se pueden editar; un clic en la otra página actúa allí directamente. Los objetos pueden sobrepasar el lomo (el centro), por ejemplo una imagen que ocupa las dos páginas: aparece en ambas páginas, también en el PDF y en la impresión.
- **Lomo:** la sombra del centro y los cantos de las páginas solo se muestran en pantalla.
- **Otras vistas:** un objeto pertenece a la página en la que lo creó. Si desactiva la vista de libro, el documento sigue siendo un libro: lo que sobrepasa el lomo también se muestra en la página vecina, y el PDF y la impresión lo reproducen en ambas páginas, cada página individual con su parte, cortada en el lomo. El objeto se edita en su propia página. Puede desactivarlo en **Herramientas > Opciones … > Documento > Diseño** (con la vista de libro desactivada) con **Libro: imprimir en ambas páginas los objetos que cruzan el lomo**.
- **Texto sobre el lomo:** un titular puede abarcar las dos páginas; deje un pequeño espacio en el centro para que ninguna letra desaparezca en el pliegue.
- **Idiomas:** las pestañas de idioma cambian el idioma de todo el libro; **Lado a lado** coloca debajo la doble página del segundo idioma (consulte [Documentos multilingües](#languages)).

Para crear un libro nuevo, use **Nuevo documento …** en la página de inicio o **Archivo > Nuevo** con la vista **Vista de libro (libro, folleto)**. Si **Archivo > Nuevo** crea un documento directamente sin preguntar, active «Mostrar el cuadro de diálogo 'Nuevo documento'» en **Herramientas > Opciones … > Espacio de trabajo > General**. Para folletos grapados, elija un número de páginas divisible por 4. La vista de libro se guarda con el documento.

## Página maestra

La página maestra contiene todo lo que debe aparecer en **cada** página, como un logotipo, un encabezado, un fondo o un borde de página.

- **Organizar > Mover a página maestra** mueve los objetos seleccionados a la página maestra. A partir de entonces aparecen en todas las páginas.
- **Organizar > Mover a la página actual** los devuelve a la página actual.

Cuando hay seleccionado un objeto de la página maestra, la barra de estado muestra el sufijo «(página maestra)». En el [Administrador de objetos](#docker-objects), la página maestra está arriba del todo.

Una página de este u otro documento también se puede colocar como objeto vinculado en otra página, por ejemplo un anuncio en una revista o un folleto reducido en una vista general: consulte [Colocar página](12-dateien.md#dlg-place-page).

## Documentos multilingües {#languages}

> **Procedimiento:** paso a paso en [Documentos multilingües](18-ablaeufe.md#workflow-languages).

Un documento puede existir en varios idiomas, por ejemplo un folleto en alemán, inglés y francés. Cada página existe entonces en cada idioma como página propia: los textos, las imágenes y la maquetación se pueden cambiar libremente por idioma, y la estructura de páginas es común.

### Añadir un idioma {#dlg-new-language}

1. Elija **Diseño > Idiomas > Nuevo idioma …** (o «+» en la barra de idiomas). El cuadro de diálogo **Nuevo idioma** explica arriba: cada página se crea como copia en el nuevo idioma; después se pueden cambiar libremente textos, imágenes y disposición por idioma, y las páginas nuevas existen automáticamente en todos los idiomas.
2. **Idioma del documento:** la primera vez, elija el idioma en el que está escrito el documento (por ejemplo «Deutsch (Schweiz)»); después solo se muestra. **Nuevo idioma:** elija el idioma de destino; la lista propone un idioma que todavía no existe en el documento.
3. Con **Traducir ahora todas las páginas con IA**, TANGENTA traduce todas las páginas con el acceso a IA de **Herramientas > Opciones > Global > IA** (consulte [IA](09-ki.md)). Sin esta opción, cada página se crea como copia; usted traduce después página por página o a mano.

### Cambiar de idioma

- **Barra de idiomas sobre la regla:** una pestaña por idioma. El punto de la pestaña muestra el estado de la página actual: verde, traducida; gris, aún no traducida (copia del original); naranja, desactualizada. «+» añade otro idioma.
- **Cambio rápido junto a las pestañas de página:** el código del idioma activo, por ejemplo «EN»; un clic muestra todos los idiomas y los comandos.
- La página sigue siendo la misma al cambiar. En un idioma traducido, las pestañas de página llevan el mismo punto de color.

### Traducir

- **Traducir página** (a la derecha de la barra de idiomas) traduce la página actual a partir del original. El formato dentro de un párrafo (negrita, cursiva, color) se conserva, al igual que los números de página; las celdas de tabla con texto también se traducen.
- **Traducir todas las páginas** (menú «⋯» o **Diseño > Idiomas**) recorre todas las páginas no traducidas o desactualizadas. Puede seguir trabajando mientras tanto; **Cancelar** lo detiene.
- Si después cambia la página original, la traducción se marca como **desactualizada**. En la vista traducida, cada punto modificado aparece **enmarcado**: en naranja, «texto modificado» o «modificado» (posición, tamaño, formato, imagen); en verde discontinuo, «nuevo en el original»; en rojo discontinuo, «eliminado en el original». Señale un marco con el ratón para ver la comparación palabra por palabra: las palabras eliminadas en rojo y tachadas, las palabras nuevas en verde.
- **Traducir los cambios** toma del original solo estos puntos y traduce solo los textos modificados y nuevos. Todo lo demás de la página, incluidas sus propias correcciones, se mantiene. Un solo Deshacer revierte ambas cosas.
- **Volver a traducir toda la página** (menú «⋯») sustituye la página por una traducción nueva del original. En documentos de versiones anteriores que aún no guardaban el estado en el momento de la traducción, el botón se llama **Volver a traducir** y hace esto.
- **Volver a copiar la página desde el original** restablece la página al original sin traducir.

Cada uno de estos pasos se puede deshacer con `Ctrl+Z`.

### Idiomas lado a lado {#languages-compare}

**Lado a lado**, en la barra de idiomas, muestra junto a ella la misma página en un segundo idioma; la flecha elige el idioma. Con **Páginas enfrentadas**, la doble página del segundo idioma queda debajo, fila por fila. Un clic en el segundo idioma cambia a ese idioma.

### Qué se aplica por idioma

- **Páginas:** las páginas nuevas, eliminadas, movidas y duplicadas se aplican a todos los idiomas. El tamaño de página es el mismo en todos los idiomas.
- **Marcos de texto enlazados**: el texto fluye por la misma cadena en cada idioma por separado; el desbordamiento solo se muestra en el idioma afectado.
- **Separación silábica**: sigue el idioma de la página (alemán, inglés, francés, italiano, español, portugués).
- **Revisión ortográfica**: cambia con el idioma mostrado (se incluyen diccionarios de alemán, inglés, francés, italiano, español y portugués).
- **Página maestra:** es común a todos los idiomas.
- **Compartir como PDF** pregunta en los documentos multilingües: **Todos los idiomas (un PDF cada uno)** escribe, por ejemplo, `brochure-de-CH.pdf` y `brochure-en-US.pdf`. La impresión y la exportación utilizan el idioma mostrado.
- **Quitar idioma** (menú «⋯») elimina un idioma con todas sus páginas; el idioma original siempre se mantiene.

## Capas {#layers}

Cada página contiene objetos en capas. En un documento nuevo, cada página tiene la capa «Capa 1» y la página maestra tiene la capa «Capa maestra 1». Los archivos de otros programas, como los archivos CDR, traen sus propias capas.

Las capas se gestionan en el [Administrador de objetos](#docker-objects):

- **Capa activa**: haga clic en el nombre de una capa para convertirla en la capa activa (en negrita). Los objetos nuevos van a esta capa.
- **Nueva capa** crea una capa encima de la activa; **Nueva capa maestra (en todas las páginas)** crea una capa de página maestra cuyo contenido aparece en todas las páginas.
- **Cambiar nombre**: haga doble clic en el nombre. Esto también funciona con los objetos.
- Los tres iconos de la derecha cambian la capa entre **visible/oculta**, **se imprime/no se imprime** y **bloqueada/editable**. Los objetos de capas ocultas o bloqueadas no se pueden seleccionar; las capas que no se imprimen se omiten al imprimir y exportar.
- **Subir capa** / **Bajar capa** cambian el orden de las capas.
- **Mover la selección a la capa activa** coloca los objetos seleccionados en la capa activa (o en la capa en la que se ha hecho clic).
- **Eliminar capa** elimina la capa junto con su contenido. La última capa de una página se mantiene.

Los mismos comandos están disponibles en el menú contextual (clic derecho) del Administrador de objetos.

Dentro de una capa, los objetos se ordenan con **Organizar > Orden**:

| Comando | Atajo de teclado |
|---|---|
| **Al frente de la página** | `Ctrl+Home` |
| **Al fondo de la página** | `Ctrl+End` |
| **Al frente de la capa** | `Shift+Page Up` |
| **Al fondo de la capa** | `Shift+Page Down` |
| **Avanzar uno** | `Ctrl+Page Up` |
| **Retroceder uno** | `Ctrl+Page Down` |

## Administrador de objetos {#docker-objects}

El **Administrador de objetos** (**Ventana > Ventanas acoplables > Administrador de objetos**) muestra la estructura del documento como un árbol: la **Página maestra** arriba del todo, después las páginas, las capas dentro de cada página y los objetos dentro de las capas. El objeto que está más al frente siempre aparece arriba.

- La página actual se muestra en negrita y expandida.
- Los grupos se pueden expandir («Grupo de 3 objetos»).
- Los objetos con un nombre propio aparecen con ese nombre. El nombre se asigna en la ventana acoplable [Propiedades de objeto](05-fuellung-kontur.md#docker-properties).
- Las capas ocultas aparecen atenuadas, y la capa activa en negrita.
- La barra situada sobre el árbol contiene los comandos para las [capas](#layers):

| Botón | Efecto |
|---|---|
| **Nueva capa** | crea una capa nueva encima de la capa activa |
| **Nueva capa maestra (en todas las páginas)** | crea una capa de la página maestra; su contenido aparece en todas las páginas |
| **Eliminar capa** | elimina la capa junto con su contenido (la última capa de una página se mantiene) |
| **Subir capa**, **Bajar capa** | cambian el orden de las capas |
| **Mover la selección a la capa activa** | coloca los objetos seleccionados en la capa activa |

A la derecha de cada capa, tres iconos cambian entre **Visible**/**Oculto**, **Se imprime y exporta**/**No se imprime** y **Editable**/**Bloqueado**. Un clic en el nombre convierte una capa en la capa activa (los objetos nuevos van allí); un doble clic cambia el nombre de capas y objetos.

Haga clic en una entrada para seleccionar el objeto; use `Ctrl`+clic o `Shift`+clic para seleccionar varios. Si el objeto está en otra página, TANGENTA cambia a esa página. A la inversa, el Administrador de objetos siempre resalta lo que usted selecciona en el área de dibujo, lo que resulta útil para encontrar un objeto oculto.

![Administrador de objetos con página maestra, dos páginas y un grupo expandido](img/docker-objects.png)

## Números de página {#page-numbers}

**Diseño > Insertar número de página** añade números de página numerados automáticamente:

- **En todas las páginas** coloca el número de página abajo en el centro, en la capa maestra «Números de página». Cada página muestra su propio número.
- **En la capa activa** lo coloca solo en la página actual.
- **Número de página como campo de texto** y **Total de páginas como campo de texto** insertan un campo en la posición del cursor mientras edita un texto, por ejemplo «Página # de #».

Mientras edita, un campo aparece como «#»; en los demás casos muestra el número de página. Los campos se pueden formatear como cualquier otro texto y son correctos al imprimir, al exportar y en la vista de varias páginas.

## Variables de texto {#text-variables}

**Texto > Insertar** (o **clic derecho > Insertar** mientras escribe) inserta una variable cuyo valor TANGENTA rellena en cada página: en
la posición del cursor mientras escribe y, en los demás casos, al final del texto seleccionado; si no hay nada seleccionado, el número de página, «Página x de y»,
la fecha, el nombre de archivo y el encabezado crean un texto nuevo abajo en el centro de la página. **Número de página en todas las páginas** e
**Índice …** también están aquí:

| Variable | Valor |
|---|---|
| **«Página x de y»** | inserta «Página # de #» con los dos campos de número de página |
| **Encabezado (párrafo de un estilo)** | el texto del primer o del último párrafo de la página con el estilo de párrafo elegido, p. ej. el título del capítulo. Si la página no tiene ninguno, se utiliza el último anterior. |
| **Fecha (hoy)** | la fecha de hoy al mostrar, imprimir y exportar |
| **Nombre de archivo** | el nombre del archivo sin su extensión |
| **Nota al pie …** | una nota al pie: un número en superíndice en el texto (numerado a lo largo de todo el documento) y, en la parte inferior del marco de texto de párrafo, una línea corta y el texto de la nota en un tamaño menor; el texto de encima se desplaza hacia arriba en consecuencia. Para cambiarla, elimine la nota al pie y vuelva a insertarla. |
| **Referencia cruzada …** | una referencia a un párrafo con un estilo de párrafo (p. ej. un título); consulte [Referencia cruzada](#dlg-cross-reference) |

Mientras edita, una variable aparece como etiqueta, p. ej. «‹Encabezado: Título 1›», y en los demás casos como su valor. Un encabezado
suele colocarse en la página maestra (cabecera de página): así cada página muestra el capítulo en el que se encuentra, y se actualiza en cuanto
cambia un título. A diferencia de los campos de fecha de las plantillas ([DD], [MMM] …), que se rellenan una sola vez al abrir la
plantilla, las variables de texto siguen vivas. Se conservan al traducir una página.

### Referencia cruzada {#dlg-cross-reference}

**Texto > Insertar > Referencia cruzada …** (al escribir, también en el menú contextual) coloca en la posición del cursor una referencia a otro párrafo. El cuadro de diálogo **Referencia cruzada** enumera los destinos posibles: todos los párrafos con un estilo de párrafo, como los títulos, cada uno como «p. 3 · Título 1 · Cómo llegar» (página, estilo, texto).

| Campo | Efecto |
|---|---|
| Lista | el destino; un doble clic lo acepta directamente |
| **Forma:** | **véase la página 12**, **Número de página: 12** (solo el número), **Texto del destino** o **«Texto», página 12** |

La página y el texto se mantienen actualizados aunque el destino se mueva o cambie de nombre; si falta el destino, aparece «??». Si no hay ningún párrafo con estilo de párrafo, **OK** queda en gris: cree primero títulos con un [estilo de párrafo](06-text.md#docker-styles).

## Índice {#toc}

**Diseño > Índice …** crea un índice a partir de todos los párrafos con determinados estilos de párrafo
(Ventana > Ventanas acoplables > Estilos), p. ej. «Título 1» y «Título 2»:

1. En el cuadro de diálogo, marque los estilos de párrafo y elija un **Nivel** para cada uno (el nivel 2 y los inferiores se sangran; el nivel 1 va
   en negrita). Se proponen los estilos que contienen «Encabezado», «Capítulo» o «Título» en su nombre.
2. **Título:** encabezado del índice (vacío = ninguno).
3. **Carácter de relleno:** puntos, línea, guiones o nada entre la entrada y el número de página; **Números de página alineados a la derecha** coloca el número
   de página en el borde derecho.

El índice se crea como texto de párrafo en la página actual y se puede mover, cambiar de tamaño, enlazar y formatear como cualquier
texto. **Los números de página se mantienen actualizados por sí solos**, incluso cuando se añaden páginas. Si cambia el texto de un
título, **Diseño > Actualizar índices** obtiene las nuevas entradas. Con un índice seleccionado, **Diseño > Índice …**
abre su configuración para modificarla.

## Líneas guía {#guides}

Las líneas guía son líneas que sirven para alinear objetos. No se imprimen ni se exportan.

### Crear y modificar líneas guía

1. Muestre las reglas (**Ver > Reglas**).
2. Arrastre una línea guía horizontal desde la regla superior o una línea guía vertical desde la regla izquierda hasta la página.

- **Mover**: haga clic en la línea guía y arrástrela.
- **Eliminar**: arrástrela de vuelta a la regla, o selecciónela y pulse `Del`.
- **Girar**: haga clic dos veces en la línea guía. Aparecen tiradores de rotación en los extremos; puede mover libremente el centro de rotación ⊙, incluso fuera de la línea.

Cuando hay una línea guía seleccionada, la barra de propiedades muestra:

| Campo | Efecto |
|---|---|
| **Punto de anclaje x** / **Punto de anclaje y** | posición de la línea guía |
| **Ángulo de la línea guía (en sentido antihorario)** | líneas guía inclinadas |
| **Poner horizontal** / **Poner vertical** | establece el ángulo en 0° o 90° |
| **Línea guía en todas las páginas** / **Línea guía solo en esta página** | si la línea guía se aplica a todas las páginas (valor predeterminado) o solo a la actual |

### Mostrar y ajustar

- **Ver > Líneas guía** muestra y oculta las líneas guía.
- **Ver > Ajustar a > Líneas guía** hace que los objetos se ajusten a las líneas guía al moverlos.
- **Ver > Ajustar a > Guías dinámicas** (`Alt+Shift+D`) muestra líneas guía temporales derivadas de los puntos de otros objetos mientras dibuja y mueve.
- **Ver > Ajustar a > Guías de alineación** (`Alt+Shift+A`) muestra líneas en cuanto los bordes o los centros de dos objetos quedan alineados.

### Introducir líneas guía con precisión

En **Herramientas > Opciones … > Documento > Líneas guía** se crean líneas guía mediante valores numéricos:

- **Horizontal** y **Vertical**: introduzca una posición y haga clic en **Añadir**; **Mover** o **Eliminar** las entradas seleccionadas, o **Eliminar todo**. **Solo en esta página** limita una nueva línea guía a la página actual.
- **Líneas guía**: líneas guía inclinadas con un punto y un **Ángulo:**.
- **Valores preestablecidos**: conjuntos ya preparados como **Márgenes de un centímetro**, **Área de sangrado**, **Bordes de página**, **Área imprimible**, **Boletín de tres columnas** o **Cuadrícula básica**. En **Valores preestablecidos del usuario** establece usted mismo los **Márgenes:**, las **Columnas:**, el **Medianil:** y la cuadrícula. **Aplicar valor preestablecido** crea las líneas guía.

En la página superior **Líneas guía** se establecen **Mostrar líneas guía**, **Ajustar a líneas guía** y los colores.

<!-- Imagen: página con líneas guía del valor preestablecido «Boletín de tres columnas» -->

[Vídeo: Diseñar la cubierta de un libro con forma de gota: Relleno inteligente y líneas guía](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Cuadrícula {#grid}

La cuadrícula del documento es una retícula regular sobre la página.

- **Ver > Cuadrícula** la muestra y la oculta.
- **Ver > Ajustar a > Cuadrícula** (`Ctrl+Y`) hace que los objetos se ajusten a la cuadrícula.

Ajustes en **Herramientas > Opciones … > Documento > Cuadrícula**:

| Ajuste | Efecto |
|---|---|
| **Especificar:** | **Líneas de cuadrícula por milímetro** o **Espaciado en milímetros** |
| **Horizontal:** / **Vertical:** | densidad o espaciado en ambas direcciones |
| **Ajustar a cuadrícula**, **Mostrar cuadrícula** | igual que en el menú **Ver** |
| **Como líneas** / **Como puntos** | cómo se muestra la cuadrícula |

En la misma página se establecen la [cuadrícula de línea base](06-text.md#baseline-grid) para el texto de párrafo y la **Cuadrícula de píxeles**. La cuadrícula de píxeles solo aparece con un aumento del 800% o superior; **Ajustar a píxeles** hace que los objetos se ajusten a píxeles enteros.

## Reglas {#rulers}

**Ver > Reglas** muestra y oculta las reglas superior e izquierda. Muestran las medidas en la unidad del documento y la posición del ratón.

- **Mover el origen**: arrastre desde la esquina entre las dos reglas hasta el área de dibujo. El origen se sitúa entonces allí.
- **Opciones de regla**: haga doble clic en la esquina entre las reglas.
- **Cambiar la unidad**: sin nada seleccionado, elija la unidad en la barra de propiedades, en **Unidades:**. También puede escribir otra unidad en los campos numéricos, como `10 pt` o `3 cm`; TANGENTA la convierte.

En **Herramientas > Opciones … > Documento > Reglas**:

| Ajuste | Efecto |
|---|---|
| **Distancia de desplazamiento:** | desplazamiento por cada pulsación de una tecla de flecha |
| **Superdesplazamiento (Mayús): ×** / **Microdesplazamiento (Ctrl): ÷** | factor para las teclas de flecha con `Shift` o `Ctrl` |
| **Unidades** – **Horizontal:** / **Vertical:** | unidades de medida de las reglas |
| **Origen** – **Horizontal:** / **Vertical:** | posición del origen |
| **Divisiones por unidad:** | marcas de graduación en las reglas |
| **Mostrar reglas** | igual que **Ver > Reglas** |
| **Escala de dibujo** – **1 mm en la página equivale a (mm):** | para dibujos a escala: con 100, las reglas y la barra de estado muestran las dimensiones reales para 1:100 |

Cuando edita texto de párrafo, las tabulaciones se establecen en la regla superior; consulte [Texto](06-text.md).

### Calibrar las reglas {#dlg-calibrate-rulers}

Para que un zoom del 100 % corresponda al tamaño real, compare una vez la regla de la pantalla con una regla real: **Herramientas > Opciones … > Espacio de trabajo > Caja de herramientas > Zoom/Desplazamiento**, botón **Calibrar reglas …**. Sostenga una regla junto a la pantalla y ajuste el tamaño en porcentaje de modo que los centímetros de la regla dibujada coincidan con los de la real. **OK** aplica el valor, que es válido para todos los documentos.
