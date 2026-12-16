# Efectos de mapa de bits en detalle

Este capítulo describe cada cuadro de diálogo de efecto de los menús **Mapas de bits** y **Efectos** con todos sus campos, sus rangos, sus valores predeterminados y su efecto. Encontrará un resumen de los grupos en [Efectos de mapa de bits](08-bitmaps.md#dlg-bitmap-effects).

## Cómo funcionan los cuadros de diálogo

Todos los cuadros de diálogo de efectos tienen la misma estructura (consulte también [Cuadros de diálogo con vista previa](08-bitmaps.md)):

- A la izquierda está la vista previa; a la derecha, los campos y, debajo, un histograma del resultado. Debajo de la vista previa puede cambiar entre **Solo resultado** y **Antes/después**. En Antes/después, el lado izquierdo muestra el original; la línea divisoria se puede arrastrar o desplazar con un clic en la imagen. **−**, **+** e **Imagen completa** hacen zoom, al igual que la rueda del ratón; con la imagen ampliada, desplace el encuadre arrastrando; un doble clic vuelve a mostrar la imagen completa.
- El control deslizante y el campo numérico van juntos: arrastre el control deslizante o escriba el valor. Los campos con «(1/0)» en el nombre son interruptores: 1 = activado, 0 = desactivado. Los cuadros de diálogo con muchos controles deslizantes los muestran en un área desplazable.
- Un clic en una muestra de color abre la [selección de color](05-fuellung-kontur.md#dlg-color).
- **Restablecer** recupera los valores predeterminados de las tablas siguientes. Solo los cuadros de diálogo **Cilindro** y **Rizo de página** no tienen este botón.
- **OK** aplica el efecto; **Cancelar** lo descarta.
- **Aplicado a una imagen**, el efecto cambia los píxeles con la resolución completa. Es un único paso de deshacer (`Ctrl+Z`). Los efectos costosos se calculan en segundo plano; si tardan más, aparece una ventana de progreso con **Cancelar**.
- **Aplicado a un objeto vectorial, a un texto o a un grupo**, el efecto se añade como efecto en vivo; el objeto sigue siendo editable. En la ventana acoplable **Efectos** puede volver a abrirlo con un doble clic, desactivarlo, cambiar el orden o eliminarlo (consulte [Efectos](07-effekte.md#docker-effects)).
- **Valores en píxeles** (indicados en las tablas con «píxeles» en el rango): en una imagen, se refieren a píxeles de esa imagen. En los efectos en vivo se refieren a 300 ppp, es decir, unos 12 píxeles por milímetro. Si TANGENTA rasteriza con más o menos resolución según el zoom o la salida, convierte estos valores en consecuencia para que el efecto mantenga el mismo tamaño.
- Los efectos con azar (por ejemplo, Añadir ruido, Difuminar, Viento, Mosaico de baldosas, Cristalizar) generan siempre el mismo patrón con los mismos valores.
- En **Herramientas > Opciones > Global > Efectos de mapa de bits** puede establecer con qué vista previa se abren los cuadros de diálogo (**Modo de vista previa al abrir**) y si muestran los últimos valores utilizados.

## Modo {#fx-group-mode}

En **Mapas de bits > Modo** se convierten los colores de una imagen. **Escala de grises (8 bits)** y **Escala de grises (16 bits)** actúan sin cuadro de diálogo: cada píxel se vuelve gris según su luminosidad; con 8 bits se redondea a 256 niveles.

### Blanco y negro {#fx-mode-bw}

**Mapas de bits > Modo > Blanco y negro (1 bit) …**

Convierte la imagen en blanco y negro puros. Las zonas transparentes siguen siendo transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Umbral:** | 0 a 255 (128) | Los píxeles cuya luminosidad alcanza este valor se vuelven blancos; todos los demás, negros. Más alto = más negro. |

Si se pierden líneas oscuras finas, aumente el umbral; si la imagen queda demasiado oscura, redúzcalo.

### Duotono {#fx-mode-duotone}

**Mapas de bits > Modo > Duotono (8 bits) …** y **Mapas de bits > Modo > Duotono (16 bits) …**

Convierte la imagen, según su luminosidad, en dos tintas de impresión sobre papel blanco; los colores se superponen como en la impresión. El color 1 lleva las sombras y el color 2 los medios tonos. Ambas entradas de menú abren el mismo cuadro de diálogo: con 8 bits, el resultado se redondea a 256 niveles por canal; con 16 bits conserva toda la profundidad.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Color 1 (sombras):** | muestra de color (#000000, negro) | color de los tonos oscuros |
| **Color 2:** | muestra de color (#965f28, un marrón) | color de los medios tonos |
| **Peso del color 2:** | 0 a 100 (50) | Más alto = el color 2 se vuelve más intenso y llega más lejos hacia los claros; el color 1 se retira a los tonos más profundos. Más bajo = más color 1. |

## Ajustar y Corrección {#fx-group-adjust}

**Efectos > Ajustar** y **Efectos > Corrección** contienen correcciones de color y de valores tonales. Hay un resumen breve en [Más correcciones de color](08-bitmaps.md#dlg-color-corrections). Sin cuadro de diálogo actúan:

- **Mejora de contraste**: estira las luminosidades de todos los canales a la vez hasta el rango completo; los colores se mantienen.
- **Desaturar**: convierte la imagen a escala de grises.
- **Invertir** (en **Efectos > Corrección**): crea un negativo.

**Curva tonal …** se describe en la sección [Curva tonal](08-bitmaps.md#dlg-tone-curve).

### Ecualización local {#fx-adjust-localequalize}

**Efectos > Ajustar > Ecualización local …**

Iguala la luminosidad por zonas: TANGENTA divide la imagen en ventanas del tamaño ajustado, redistribuye las luminosidades en cada ventana y funde suavemente las transiciones entre ventanas. Así, las partes apagadas de la imagen ganan contraste. La amplificación está limitada para que el ruido no destaque. Los colores solo se aclaran u oscurecen; los píxeles transparentes no se modifican.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Anchura (píxeles):** | 4 a 2000 píxeles (100) | anchura de una ventana |
| **Altura (píxeles):** | 4 a 2000 píxeles (100) | altura de una ventana |

Las ventanas pequeñas actúan de forma muy local; una ventana tan grande como la imagen iguala toda la imagen en conjunto.

### Equilibrio muestra/destino {#fx-adjust-sampletarget}

**Efectos > Ajustar > Equilibrio muestra/destino …**

Corrige dominantes de color y valores tonales mediante tres pares de colores: para las sombras, los medios tonos y las iluminaciones, tome en cada caso una **Muestra** de la imagen y establezca qué color debe tener en el resultado (**Destino**). TANGENTA traza en cada canal de color una curva que pasa por los tres pares. En cada canal se aplica: lo que es más oscuro que la muestra de sombras recibe el valor del destino de sombras, y lo que es más claro que la muestra de iluminaciones, el valor del destino de iluminaciones.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Sombras:** Muestra, Destino | muestras de color (#000000 y #000000) | Muestra: color de una zona oscura de la imagen; Destino: el color que debe recibir |
| **Medios tonos:** Muestra, Destino | muestras de color (#808080 y #808080) | lo mismo para un tono medio |
| **Iluminaciones:** Muestra, Destino | muestras de color (#ffffff y #ffffff) | lo mismo para una zona clara |
| **Cuentagotas** (en cada fila) | botón | Active el cuentagotas y haga clic en la vista previa: el color de ese punto se convierte en la muestra. En los medios tonos, el cuentagotas pone además el destino en el gris neutro de la misma luminosidad. |

> **Consejo:** Con el cuentagotas de los medios tonos, haga clic en una zona que debería ser gris, como un muro o una calle. Así elimina una dominante de color en un solo paso.

### Brillo/contraste/intensidad {#fx-adjust-bci}

**Efectos > Ajustar > Brillo/contraste/intensidad …** (`Ctrl+B`)

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Brillo:** | −100 a 100 (0) | desplaza todos los valores tonales por igual hacia más claro (+) o más oscuro (−) |
| **Contraste:** | −100 a 100 (0) | + separa los tonos en torno al gris medio (lo oscuro, más oscuro; lo claro, más claro); − hace la imagen más apagada |
| **Intensidad:** | −100 a 100 (0) | aclara (+) u oscurece (−) los medios tonos; los extremos de la escala tonal se mantienen |

Al editar texto, `Ctrl+B` aplica en cambio la negrita.

### Equilibrio de color {#fx-adjust-colorbalance}

**Efectos > Ajustar > Equilibrio de color …** (`Ctrl+Shift+B`)

Desplaza los colores entre colores complementarios, sobre todo en los medios tonos; las sombras y las luces cambian menos. Así se compensan las dominantes de color.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Cian – Rojo:** | −100 a 100 (0) | + más rojo, − más cian |
| **Magenta – Verde:** | −100 a 100 (0) | + más verde, − más magenta |
| **Amarillo – Azul:** | −100 a 100 (0) | + más azul, − más amarillo |

Si una foto tiene una dominante amarilla, lleve **Amarillo – Azul** un poco hacia el positivo.

### Gamma {#fx-adjust-gamma}

**Efectos > Ajustar > Gamma …**

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Valor gamma (×100):** | 10 a 500 (100) | el valor gamma multiplicado por 100. 100 (= 1.0) deja la imagen sin cambios; los valores más altos aclaran los medios tonos y los más bajos los oscurecen. El negro y el blanco se mantienen. |

### Tono/saturación/brillo {#fx-adjust-hsl}

**Efectos > Ajustar > Tono/saturación/brillo …** (`Ctrl+Shift+U`)

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tono:** | −180 a 180 (0) | gira todos los colores ese número de grados en el círculo cromático; el gris sigue siendo gris. ±180 da los colores complementarios. |
| **Saturación:** | −100 a 100 (0) | − más pálido, con −100 totalmente gris; + más intenso |
| **Brillo:** | −100 a 100 (0) | + hacia el blanco, − hacia el negro; ±100 da blanco total o negro total |

### Corrección selectiva {#fx-adjust-selectivecolor}

**Efectos > Ajustar > Corrección selectiva …**

Cambia solo un rango de colores, por ejemplo los rojos, mediante las proporciones de las tintas cian, magenta, amarillo y negro. Los controles deslizantes valen para cada rango de colores por separado: elija arriba el rango, ajuste los controles y pase luego al siguiente. Todos los rangos actúan juntos. Un píxel pertenece tanto más a un rango de colores cuanto más claramente muestra ese tono; los blancos son los píxeles claros, los negros los oscuros y los neutros los intermedios y poco coloreados.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Colores:** | Rojos, Amarillos, Verdes, Cianes, Azules, Magentas, Blancos, Neutros, Negros (Rojos) | qué rango se edita; los controles deslizantes muestran sus valores |
| **Cian (%):** | −100 a 100 (0) | + más cian (menos rojo), − menos cian |
| **Magenta (%):** | −100 a 100 (0) | + más magenta (menos verde), − menos magenta |
| **Amarillo (%):** | −100 a 100 (0) | + más amarillo (menos azul), − menos amarillo |
| **Negro (%):** | −100 a 100 (0) | + más oscuro, − más claro; actúa sobre los tres canales de color |
| **Método:** | Relativo, Absoluto (Relativo) | Relativo: el cambio depende de la cantidad de color existente. Absoluto: el cambio es una cantidad fija. |

### Reemplazar colores {#fx-adjust-replacecolors}

**Efectos > Ajustar > Reemplazar colores …**

Sustituye un color, junto con los colores similares, por otro. Los sombreados se conservan: TANGENTA desplaza el tono, la saturación y el brillo de los píxeles afectados según la diferencia entre el color antiguo y el nuevo. Si el color antiguo es un gris, los píxeles reciben el tono del color nuevo.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Color antiguo:** | muestra de color (#ff0000, rojo) con el botón **Cuentagotas** | el color que se sustituye; con el cuentagotas, haga clic sobre él en la vista previa |
| **Color nuevo:** | muestra de color (#0000ff, azul) | el color que ocupa su lugar |
| **Intervalo:** | 0 a 100 (30) | cuánto debe parecerse un color al antiguo para sustituirse también. En la mitad interior del intervalo se sustituye por completo; hacia fuera, la transición es suave; 0 = solo exactamente ese color. |
| **Tono:** | −180 a 180 (0) | gira además el tono de los píxeles sustituidos (en grados) |
| **Saturación:** | −100 a 100 (0) | hace los píxeles sustituidos además más pálidos (−) o más intensos (+) |
| **Brillo:** | −100 a 100 (0) | hace los píxeles sustituidos además más oscuros (−) o más claros (+) |

### Mezclador de canales {#fx-adjust-channelmixer}

**Efectos > Ajustar > Mezclador de canales …**

Recompone cada canal de color del resultado a partir de proporciones de los tres canales de entrada. Elija arriba el **Canal de salida** y ajuste su mezcla; cada canal de salida conserva sus propios valores. El canal de salida resulta de rojo × proporción de rojo + verde × proporción de verde + azul × proporción de azul + constante, dividido entre 100.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Canal de salida:** | Rojo, Verde, Azul (Rojo) | qué canal del resultado se ajusta |
| **Rojo (%):** | −200 a 200 (100 en el canal de salida Rojo; si no, 0) | proporción del canal de entrada rojo |
| **Verde (%):** | −200 a 200 (100 en el canal de salida Verde; si no, 0) | proporción del canal de entrada verde |
| **Azul (%):** | −200 a 200 (100 en el canal de salida Azul; si no, 0) | proporción del canal de entrada azul |
| **Constante (%):** | −100 a 100 (0) | sube (+) o baja (−) el canal de salida en una proporción fija del valor máximo |

> **Consejo:** Para una imagen en escala de grises, ajuste la misma mezcla en los tres canales de salida, por ejemplo rojo 30, verde 59, azul 11. Con esta misma ponderación trabaja también **Desaturar**.

### Posterizar {#fx-correction-posterize}

**Efectos > Corrección > Posterizar …**

Reduce el número de niveles tonales; los degradados se convierten en escalones.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Niveles:** | 2 a 32 (4) | número de niveles tonales por canal de color; menos niveles = superficies más toscas |

Un efecto parecido tiene **Mapas de bits > Trazos artísticos > Posterizar …** (valor predeterminado: 6 niveles).

## Efectos 3D {#fx-group-3d}

**Mapas de bits > Efectos 3D** deforma la imagen como si estuviera en el espacio o sobre una superficie curva. El resultado conserva el tamaño de la imagen.

### Rotación 3D {#fx-3d-rotate}

**Mapas de bits > Efectos 3D > Rotación 3D …**

Gira la imagen como una tarjeta en el espacio, con escorzo en perspectiva. La imagen girada se ajusta al formato anterior; las zonas restantes se vuelven transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Vertical (grados):** | −75 a 75 (20) | inclina la imagen alrededor del eje horizontal |
| **Horizontal (grados):** | −75 a 75 (20) | gira la imagen alrededor del eje vertical |

### Perspectiva {#fx-3d-perspective}

**Mapas de bits > Efectos 3D > Perspectiva …**

Acorta un borde de la imagen, de modo que parece alejarse en diagonal hacia el fondo. La imagen distorsionada se ajusta al formato anterior; las zonas restantes se vuelven transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Horizontal (%):** | −100 a 100 (40) | + acorta el borde derecho, − el izquierdo |
| **Vertical (%):** | −100 a 100 (0) | + acorta el borde superior, − el inferior |

Con 100, el borde acortado mide solo una décima parte del borde opuesto.

### Esfera {#fx-3d-sphere}

**Mapas de bits > Efectos 3D > Esfera …**

Abomba el centro de la imagen hacia delante como una esfera: en un círculo alrededor del centro de la imagen, cuyo diámetro corresponde al lado más corto de la imagen, el centro se amplía y el borde se comprime. Fuera del círculo, la imagen no cambia.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 0 a 100 (60) | 0 = sin abombamiento, 100 = esfera completa |

### Cilindro {#fx-3d-cylinder}

**Mapas de bits > Efectos 3D > Cilindro …**

Curva la imagen en una dirección, como si estuviera colocada alrededor de un cilindro.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Modo:** | Horizontal, Vertical (Horizontal) | Horizontal: la imagen se curva a lo ancho (eje vertical). Vertical: se curva a lo alto (eje horizontal). |
| **Porcentaje:** | −100 a 100 (40) | + hacia fuera: centro ampliado, bordes comprimidos; − hacia dentro: centro comprimido; 0 = sin cambios |

### Rizo de página {#fx-3d-pagecurl}

**Mapas de bits > Efectos 3D > Rizo de página …**

Enrolla una esquina de la imagen como una hoja de papel. El rizo está sombreado y proyecta una sombra sobre la imagen; bajo la esquina enrollada aparece el fondo.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Esquina:** | cuatro botones: superior izquierda, superior derecha, inferior derecha, inferior izquierda (inferior derecha) | qué esquina se enrolla |
| **Dirección:** | Vertical, Horizontal (Vertical) | Vertical: la esquina se enrolla hacia arriba o hacia abajo. Horizontal: se enrolla hacia un lado. |
| **Papel:** | Opaco, Transparente (Opaco) | Opaco: el reverso muestra el color del rizo. Transparente: la imagen se transparenta invertida como en un espejo, aclarada con el color del rizo. |
| **Color del rizo:** | muestra de color (#ffffff, blanco) | color del reverso del papel |
| **Color de fondo:** | muestra de color (#ffffff, blanco) e interruptor **Transparente** (desactivado) | lo que se ve bajo la esquina enrollada; con **Transparente**, esa zona sigue siendo transparente |
| **Anchura (%):** | 1 a 100 (50) | hasta dónde llega la zona enrollada en la anchura de la imagen |
| **Altura (%):** | 1 a 100 (50) | hasta dónde llega la zona enrollada en la altura de la imagen |

### Relieve {#fx-3d-emboss}

**Mapas de bits > Efectos 3D > Relieve …**

Hace que la imagen parezca estampada en relieve: las diferencias de luminosidad se convierten en aristas con un lado claro y otro oscuro. También los bordes de las superficies opacas reciben una arista; las zonas transparentes siguen siendo transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Otro color:** | muestra de color (#c8a03c, un tono dorado) | color base del relieve cuando **Color** está en 3 |
| **Profundidad:** | 1 a 100 (20) | cuánto destacan las aristas |
| **Dirección (grados):** | 0 a 359 (135) | dirección del relieve: determina qué lado de una arista queda claro y cuál oscuro |
| **Color (0 original, 1 gris, 2 negro, 3 otro):** | 0 a 3 (0) | color base: 0 = colores de la imagen, 1 = gris medio, 2 = negro, 3 = **Otro color** |

### Pellizcar/Abombar {#fx-3d-pinch}

**Mapas de bits > Efectos 3D > Pellizcar/Abombar …**

Abomba el centro de la imagen hacia fuera o lo hunde hacia dentro. El efecto actúa en un círculo alrededor del centro de la imagen cuyo diámetro corresponde al lado más corto de la imagen; fuera de él, la imagen no cambia.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad (− pellizcar, + abombar):** | −100 a 100 (50) | + abomba el centro hacia fuera (lo amplía), − lo hunde hacia dentro (lo reduce) |

## Trazos artísticos {#fx-group-art}

**Mapas de bits > Trazos artísticos** convierte la imagen en un dibujo o una pintura. Cómo trabajan **Bloc de bocetos**, **Carboncillo**, **Acuarela** e **Impresionismo** se describe en el capítulo [Mapas de bits](08-bitmaps.md#dlg-bitmap-effects), en la sección «Dibujar y pintar como a mano». Estos efectos tardan más en calcularse; mientras tanto, bajo la vista previa avanza una barra de progreso. Al final del menú está **Dibujar con IA …**, consulte [Dibujar con IA](08-bitmaps.md#dlg-ai-art).

**Modelos de dibujo:** En **Bloc de bocetos**, **Carboncillo** y **Acuarela**, el cuadro de diálogo muestra arriba un aviso con el botón **Descargar modelos de dibujo** si faltan los modelos «Informative Drawings» (líneas como a mano) o el modelo de profundidad «Depth Anything V2» (qué está delante y qué a lo lejos). El aviso indica el tamaño, el origen y la ubicación de almacenamiento. Los modelos se descargan y se comprueban una sola vez; después el aviso desaparece y la vista previa muestra las líneas de los modelos. Sin los modelos, TANGENTA calcula las líneas por sí mismo. El aviso solo aparece si ONNX Runtime está disponible.

### Posterizar {#fx-art-posterize}

**Mapas de bits > Trazos artísticos > Posterizar …**

Reduce el número de niveles de color y da a la imagen un aspecto de cartel, con superficies planas. Las zonas transparentes siguen siendo transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Niveles:** | 2 a 32 (6) | número de niveles por canal de color; menos niveles = superficies de color más grandes y uniformes |

### Carboncillo {#fx-art-charcoal}

**Mapas de bits > Trazos artísticos > Carboncillo …**

Dibuja la imagen al carboncillo sobre papel claro: pocos niveles tonales en trazos anchos, contornos marcados, grano del papel. Las zonas transparentes siguen siendo transparentes. Sobre los modelos de dibujo, consulte más arriba.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño:** | 1 a 20 píxeles (3) | anchura del carboncillo: los contornos, los trazos anchos y el grano se vuelven más gruesos |
| **Borde:** | 0 a 100 (50) | fuerza de los contornos |
| **Detalles (pocos – muchos):** | 0 a 100 (40) | a la izquierda solo las formas grandes, a la derecha cada detalle |
| **Soltura (limpio – gestual):** | 0 a 100 (65) | a la izquierda contornos limpios, a la derecha trazos sueltos y gestuales |
| **Carboncillo en superficies:** | 0 a 100 (60) | cuánto carboncillo reciben las superficies (trazos con el lateral de la barra de carboncillo) |
| **Difuminar:** | 0 a 100 (50) | frotado con el dedo en la dirección del trazo; 0 = sin difuminar |
| **Borrar las luces:** | 0 a 100 (50) | trazos claros sacados con la goma en las luces; 0 = ninguno |
| **Textura del papel:** | 0 a 100 (50) | intensidad del grano del papel; el carboncillo solo se adhiere a las partes elevadas |
| **Ángulo de la mano (grados):** | −90 a 90 (−55) | dirección básica de los trazos, tal como los guía la mano; en las formas claras siguen en parte la forma |
| **Borde abierto:** | 0 a 100 (0) | el dibujo se desvanece de forma irregular en el papel hacia el borde de la imagen; 0 = dibujado hasta el borde |

### Impresionismo {#fx-art-impressionism}

**Mapas de bits > Trazos artísticos > Impresionismo …**

Vuelve a pintar la imagen con pinceladas al estilo de un pintor. La lista **Estilo** está arriba en el cuadro de diálogo. Con **Monet**, TANGENTA pinta además la imagen preparada mediante transferencia de estilo con la pincelada de «Impresión, sol naciente» de Monet; para ello se necesitan los modelos de transferencia de estilo incluidos y ONNX Runtime; de lo contrario, **Pincelada del modelo** no tiene efecto. En una foto, el cálculo puede tardar un rato.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Estilo:** | Sin modelo; Monet – impresión, luz y bruma; Renoir – suave y cálido; Pissarro – trazos densos y cruzados; Sisley – luminoso y frío; Van Gogh – pinceladas onduladas; Seurat – puntos de color puro; Cézanne – planos de color y contornos (Monet) | manera de pintar: longitud y dirección del trazo, armonía de colores, sombras, contornos y lienzo según el modelo |
| **Tamaño de trazo (píxeles):** | 3 a 100 píxeles (16) | tamaño de las pinceladas |
| **Coloración:** | 0 a 100 (30) | lo coloridas y quebradas que resultan las pinceladas |
| **Brillo:** | −100 a 100 (0) | más claro o más oscuro |
| **Resolución (detallado – suelto):** | 0 a 100 (40) | a la izquierda las formas siguen siendo legibles con trazos finos; a la derecha los detalles se disuelven en trazos más grandes y en bruma |
| **Longitud del trazo (corta – larga):** | 0 a 100 (50) | 50 = como el estilo elegido; a la izquierda más corto, a la derecha más largo; sin efecto en Seurat (puntos) |
| **Sombras de color:** | 0 a 100 (50) | sombras hacia el azul violáceo; 50 = como el estilo. Sin efecto con «Sin modelo» y con Monet. |
| **Lienzo visible:** | 0 a 100 (0) | el lienzo claro se ve entre los trazos (además del estilo) |
| **Contornos:** | 0 a 100 (0) | contornos oscuros además del estilo; sin efecto con Monet |
| **Pincelada del modelo:** | 0 a 100 (80) | solo con Monet: intensidad de la transferencia de estilo; 0 = desactivada |
| **Colores (foto – modelo):** | 0 a 100 (0) | solo con Monet: a la izquierda se mantienen los colores de la foto; a la derecha la imagen adopta la armonía de colores de Monet |

### Acuarela {#fx-art-watercolor}

**Mapas de bits > Trazos artísticos > Acuarela …**

Pinta la imagen como una acuarela: aguadas de claro a oscuro, bordes corridos, granulado en el papel y, si se desea, un dibujo previo a lápiz. El papel blanco se transparenta. Sobre los modelos de dibujo, consulte más arriba.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño del pincel:** | 1 a 50 píxeles (5) | tamaño de las aguadas |
| **Granulosidad:** | 0 a 100 (50) | el color se acumula en los poros del papel |
| **Cantidad de agua:** | 0 a 100 (50) | hasta dónde se corre el color y con qué fuerza se marcan los bordes de las aguadas |
| **Brillo:** | −100 a 100 (0) | más claro o más oscuro |
| **Resolución (detallado – suelto):** | 0 a 100 (40) | a la izquierda más aguadas y más finas, a la derecha superficies más grandes y sueltas |
| **Detalles (pocos – muchos):** | 0 a 100 (50) | a la izquierda superficies de color tranquilas en lugar de pequeños detalles, a la derecha cada detalle |
| **Dibujo previo a lápiz:** | 0 a 100 (30) | líneas ligeras de lápiz que se transparentan a través de las aguadas; 0 = ninguna |
| **Reservar las luces:** | 0 a 100 (30) | las zonas muy claras se quedan como papel blanco |
| **Intensidad del color:** | 0 a 100 (50) | 50 = colores como en la imagen; a la izquierda más pálidos, a la derecha más intensos |
| **Borde abierto:** | 0 a 100 (0) | la acuarela se desvanece en el papel hacia el borde de la imagen; 0 = pintada hasta el borde |

### Esgrafiado {#fx-art-scraperboard}

**Mapas de bits > Trazos artísticos > Esgrafiado …**

Compone la imagen con líneas claras e inclinadas sobre negro, como en un cartón para esgrafiar: cuanto más clara es una zona, más anchas son las líneas. Las zonas transparentes siguen siendo transparentes.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Densidad:** | 1 a 100 (50) | separación de las líneas; más alto = líneas más juntas |
| **Grosor de trazo:** | 1 a 100 (50) | lo anchas que se vuelven las líneas en las zonas claras |
| **Color (1/0):** | 0 a 1 (0) | 0 = líneas blancas, 1 = líneas con los colores de la imagen |

### Papel ondulado {#fx-art-wavypaper}

**Mapas de bits > Trazos artísticos > Papel ondulado …**

Lleva la imagen a un papel ondulado con estructura de fibras: ondas irregulares desplazan y sombrean ligeramente la imagen, y las fibras claras y oscuras absorben el color de forma distinta. La longitud de onda depende del tamaño de la imagen.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Presión del pincel:** | 0 a 100 (50) | intensidad de las ondas y de la estructura del papel |
| **Color (1/0):** | 0 a 1 (1) | 1 = colores de la imagen, 0 = escala de grises |

### Bloc de bocetos {#fx-art-sketch}

**Mapas de bits > Trazos artísticos > Bloc de bocetos …**

Dibuja la imagen como un boceto a lápiz sobre papel: contornos con presión variable, sombreado en grupos de trazos, grafito ligeramente difuminado, mucho papel blanco en las luces. Las zonas transparentes siguen siendo transparentes. Sobre los modelos de dibujo, consulte más arriba.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Ancho del trazo (píxeles):** | 1 a 20 píxeles (3) | anchura del lápiz; determina también la anchura y la separación de los trazos de sombreado |
| **Detalles (pocos – muchos):** | 0 a 100 (50) | a la izquierda un boceto rápido de las formas grandes, a la derecha cada detalle |
| **Líneas:** | 0 a 100 (70) | intensidad de los contornos; 0 = sin contornos |
| **Soltura (limpio – esbozado):** | 0 a 100 (40) | a la izquierda líneas limpias y continuas, a la derecha trazos de boceto sueltos con pequeños huecos |
| **Sombreado:** | 0 a 100 (60) | tono mediante sombreado; 0 = solo líneas |
| **Separación del sombreado (estrecha – amplia):** | 0 a 100 (50) | separación de los trazos de sombreado |
| **Dirección (forma – mano):** | 0 a 100 (25) | a la izquierda el sombreado sigue más la forma; a la derecha va siempre en el ángulo de la mano |
| **Ángulo de la mano (grados):** | −90 a 90 (−50) | dirección del sombreado según la mano |
| **Sombreado cruzado:** | 0 a 100 (50) | sombreado adicional en sentido transversal en las sombras; 0 = ninguno |
| **Dejar las luces:** | 0 a 100 (50) | cuánto de las zonas claras se queda como papel blanco |
| **Lápiz (H – 6B):** | 0 a 100 (50) | dureza del lápiz: a la izquierda H (claro y fino), a la derecha 6B (blando y oscuro) |
| **Textura del papel:** | 0 a 100 (50) | intensidad de la textura del papel; en los valles del papel queda blanco |
| **Borde abierto:** | 0 a 100 (0) | el dibujo se desvanece de forma irregular en el papel hacia el borde de la imagen; 0 = dibujado hasta el borde |

### Pintura al óleo {#fx-art-oilpaint}

**Mapas de bits > Trazos artísticos > Pintura al óleo …**

Agrupa los píxeles vecinos en manchas de color, como pinceladas al óleo: cada píxel recibe el color medio del nivel de luminosidad más frecuente de su entorno.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño del pincel:** | 1 a 8 (3) | radio del entorno en píxeles de la imagen rasterizada (en los efectos en vivo no se convierte); más grande = manchas más toscas |
| **Niveles de color:** | 2 a 64 (20) | en cuántos niveles de luminosidad se divide el entorno; menos = superficies más grandes y tranquilas |

## Desenfoque {#fx-group-blur}

### Suavizar {#fx-blur-smooth}

**Mapas de bits > Desenfoque > Suavizar …**

Suaviza la imagen con un pequeño filtro de media (3 × 3 píxeles), varias veces seguidas según la intensidad.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (40) | número de pasadas: por debajo de 40, una; a partir de 40, dos; a partir de 60, tres; a partir de 80, cuatro; con 100, cinco. Los valores dentro de un mismo escalón tienen el mismo efecto. |

### Atenuar {#fx-blur-soften}

**Mapas de bits > Desenfoque > Atenuar …**

Mezcla con la imagen una versión ligeramente desenfocada. La opacidad sigue siendo la del original; solo los colores se suavizan.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Porcentaje:** | 1 a 100 (50) | con qué intensidad se mezcla la versión suave |

Incluso con 100, el efecto sigue siendo suave. Para un desenfoque claro, use **Desenfoque gaussiano**.

### Desenfoque gaussiano {#fx-blur-gaussian}

**Mapas de bits > Desenfoque > Desenfoque gaussiano …**

Desenfoca la imagen de manera uniforme. En los efectos en vivo, el área rasterizada crece en consecuencia para que el borde suave no quede cortado.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Radio (píxeles):** | 1 a 200 píxeles (10) | intensidad del desenfoque; se extiende aproximadamente 1.5 veces el radio |

Para un desenfoque ligero bastan de 2 a 5 píxeles; los valores grandes difuminan mucho el motivo.

### Desenfoque de movimiento {#fx-blur-motion}

**Mapas de bits > Desenfoque > Desenfoque de movimiento …**

Difumina la imagen en una dirección, como si se hubieran movido el motivo o la cámara.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Distancia (píxeles):** | 1 a 200 píxeles (20) | longitud del difuminado |
| **Dirección (grados):** | 0 a 359 (0) | 0 = horizontal, 90 = vertical. El difuminado llega igual de lejos hacia ambos lados; por eso 0 y 180 tienen el mismo efecto. |

### Desenfoque radial {#fx-blur-radial}

**Mapas de bits > Desenfoque > Desenfoque radial …**

Difumina la imagen en un giro alrededor del centro de la imagen; cuanto más hacia fuera, más fuerte.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (20) | ángulo de giro del difuminado; 100 corresponde a 30 grados |

### Desenfoque de zoom {#fx-blur-zoom}

**Mapas de bits > Desenfoque > Desenfoque de zoom …**

Difumina la imagen en forma de rayos hacia el centro de la imagen; el centro sigue nítido y el desenfoque aumenta hacia fuera.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (30) | longitud del difuminado; con 100 alcanza una cuarta parte del camino hasta el centro de la imagen |

## Transformación de color {#fx-group-color}

### Solarizar {#fx-color-solarize}

**Mapas de bits > Transformación de color > Solarizar …**

Invierte en cada canal de color los valores que están por encima del nivel (como un negativo); los valores inferiores se mantienen.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Nivel:** | 0 a 255 (128) | a partir de qué valor se invierte; 255 = sin cambios, 0 = negativo casi completo |

### Psicodélico {#fx-color-psychedelic}

**Mapas de bits > Transformación de color > Psicodélico …**

Triplica los valores de color y deja que se desborden: los degradados se convierten en bandas de color chillonas que se repiten varias veces.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Nivel:** | 0 a 255 (60) | desplaza las bandas de color; otros valores dan otros colores |

### Semitono {#fx-color-halftone}

**Mapas de bits > Transformación de color > Semitono …**

Convierte la imagen en una trama de puntos negros sobre blanco: cuanto más oscura es una zona, más grande es el punto. Los colores se pierden. Las zonas transparentes siguen siendo transparentes y las semitransparentes conservan su opacidad.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño de celda (píxeles):** | 2 a 100 píxeles (8) | separación de los puntos de la trama; más grande = trama más gruesa |

## Contorno {#fx-group-contour}

Los efectos de **Mapas de bits > Contorno** producen una imagen opaca en escala de grises; los colores y la transparencia del original se pierden.

### Buscar bordes {#fx-contour-findedges}

**Mapas de bits > Contorno > Buscar bordes …**

Dibuja los bordes de la imagen en oscuro sobre blanco.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (50) | más alto = bordes más oscuros; también se hacen visibles los bordes débiles |

### Detectar bordes {#fx-contour-detectedges}

**Mapas de bits > Contorno > Detectar bordes …**

Dibuja los bordes de la imagen en claro sobre negro.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (50) | más alto = bordes más claros; también se hacen visibles los bordes débiles |

### Trazar contorno {#fx-contour-trace}

**Mapas de bits > Contorno > Trazar contorno …**

Traza líneas negras finas sobre blanco allí donde la luminosidad supera el umbral o queda por debajo de él.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Umbral:** | 0 a 255 (128) | luminosidad en cuyo límite se forman las líneas |

## Creativo {#fx-group-creative}

### Tejido {#fx-creative-fabric}

**Mapas de bits > Creativo > Tejido …**

Teje la imagen con ligamento tafetán: los hilos pasan alternativamente por encima y por debajo de los hilos transversales y adoptan los colores de la imagen.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño (píxeles):** | 3 a 200 píxeles (16) | anchura de un hilo |
| **Complejidad:** | 0 a 100 (50) | más hebras por hilo (hasta cuatro), más retorcidas e irregulares |
| **Brillo:** | −100 a 100 (0) | más claro o más oscuro |
| **Rotación (grados):** | −90 a 90 (0) | gira la dirección de los hilos |

### Bloque de vidrio {#fx-creative-glassblock}

**Mapas de bits > Creativo > Bloque de vidrio …**

Muestra la imagen a través de bloques de vidrio: cada bloque amplía ligeramente su sección y la distorsiona con ondas finas; juntas oscuras y biseles con un lado claro y otro oscuro separan los bloques.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Anchura del bloque (píxeles):** | 4 a 2000 píxeles (60) | anchura de un bloque |
| **Altura del bloque (píxeles):** | 4 a 2000 píxeles (60) | altura de un bloque |

### Marco {#fx-creative-frame}

**Mapas de bits > Creativo > Marco …**

Coloca un borde decorativo alrededor de la imagen. Las plantillas se calculan y se escalan con la imagen; el resultado no depende de la resolución.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Plantilla de marco:** | Papel rasgado, Pincelada, Borde suave, Sello postal, Salpicaduras, Onda, Óvalo, Tijeras dentadas (Papel rasgado) | forma del borde; la lista muestra una miniatura de cada plantilla |
| **Modo:** | Máscara (borde transparente), Borde de color (Máscara) | Máscara: el borde se vuelve transparente. Borde de color: el borde se pinta con el color del marco sobre la imagen; la opacidad de la imagen se mantiene. |
| **Color del marco:** | muestra de color (#ffffff, blanco) | color del borde, solo en el modo **Borde de color** |
| **Anchura del borde (%):** | 1 a 50 (12) | anchura del borde en porcentaje del lado más corto de la imagen |
| **Opacidad (%):** | 0 a 100 (100) | intensidad del borde; por debajo de 100, la imagen sigue siendo parcialmente visible en el borde |
| **Suavidad (%):** | 0 a 100 (10) | suavidad de la transición entre la imagen y el borde |
| **Escala (%):** | 10 a 300 (100) | tamaño del marco en relación con la imagen; lo que queda fuera de un marco reducido forma parte del borde |
| **Rotación (grados):** | −180 a 180 (0) | gira el marco alrededor del centro de la imagen |
| **Variación:** | 1 a 100 (1) | otra forma aleatoria en **Papel rasgado**, **Pincelada** y **Salpicaduras** |

[Vídeo: Foto con marco deshilachado y tinte rojo: efecto de marco y multiplicar](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Vidrio ahumado {#fx-creative-smokedglass}

**Mapas de bits > Creativo > Vidrio ahumado …**

Muestra la imagen como detrás de un vidrio tintado y esmerilado: el color del vidrio filtra y vela, y el esmerilado dispersa y difumina; se añaden un grano fino y un leve brillo de luz arriba a la izquierda.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Color:** | muestra de color (#202020, gris oscuro) | color del vidrio |
| **Matiz (%):** | 0 a 100 (50) | intensidad del tintado del vidrio; 0 = sin tintado |
| **Desenfoque (%):** | 0 a 100 (20) | intensidad del esmerilado; depende del tamaño de la imagen (con 100, unos 2 % del lado más largo). 0 = vidrio transparente |

### Cristalizar {#fx-creative-crystallize}

**Mapas de bits > Creativo > Cristalizar …**

Divide la imagen en celdas poligonales irregulares; cada celda recibe el color de su núcleo.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño de celda (píxeles):** | 2 a 200 píxeles (16) | tamaño aproximado de una celda |

### Mosaico {#fx-creative-mosaic}

**Mapas de bits > Creativo > Mosaico …**

Compone la imagen con teselas cuadradas de su color medio, separadas por juntas claras.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño de tesela (píxeles):** | 2 a 200 píxeles (12) | longitud del lado de una tesela |

### Viñeta {#fx-creative-vignette}

**Mapas de bits > Creativo > Viñeta …**

Funde el borde de la imagen hacia el color elegido; el centro no se modifica. La forma sigue la relación de aspecto de la imagen.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Color:** | muestra de color (#000000, negro) | color hacia el que se funde el borde |
| **Intensidad (%):** | 0 a 100 (60) | cobertura del color en las esquinas; 100 = esquinas totalmente del color |
| **Zona interior (%):** | 5 a 100 (50) | tamaño del centro sin modificar; más grande = la viñeta empieza más hacia fuera |

## Distorsionar {#fx-group-distort}

### Pixelar {#fx-distort-pixelate}

**Mapas de bits > Distorsionar > Pixelar …**

Compone la imagen con bloques cuadrados toscos; cada bloque recibe el color medio de sus píxeles.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Tamaño de píxel:** | 1 a 200 píxeles (10) | longitud del lado de un bloque |

### Onda {#fx-distort-ripple}

**Mapas de bits > Distorsionar > Onda …**

Desplaza la imagen en ondas, en horizontal y en vertical a la vez.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Amplitud (píxeles):** | 0 a 200 píxeles (8) | cuánto se desvían los píxeles |
| **Período (píxeles):** | 2 a 1000 píxeles (60) | longitud de onda |

### Remolino {#fx-distort-swirl}

**Mapas de bits > Distorsionar > Remolino …**

Gira la imagen con más fuerza en el centro; hacia las esquinas, el giro disminuye hasta cero.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Rotaciones completas:** | −10 a 10 (0) | giros completos de 360 grados cada uno |
| **Grados adicionales:** | −359 a 359 (120) | ángulo que se suma |

El ángulo de giro en el centro es rotaciones × 360 + grados; los valores negativos giran en el otro sentido.

### Viento {#fx-distort-wind}

**Mapas de bits > Distorsionar > Viento …**

Arrastra estelas desde los píxeles hacia la derecha, como si el viento se las llevara; los píxeles claros dejan estelas más largas que los oscuros.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 200 píxeles (30) | longitud máxima de las estelas |

### Mosaico de baldosas {#fx-distort-tiles}

**Mapas de bits > Distorsionar > Mosaico de baldosas …**

Corta la imagen en baldosas del mismo tamaño y las desplaza aleatoriamente unas respecto a otras; lo que queda libre es blanco.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Baldosas por fila:** | 1 a 100 (8) | número de baldosas una al lado de otra; una encima de otra hay el mismo número |
| **Desplazamiento (%):** | 0 a 100 (20) | cuánto se desplazan aleatoriamente las baldosas; 0 = sin desplazar |

### Difuminar {#fx-distort-diffuse}

**Mapas de bits > Distorsionar > Difuminar …**

Sustituye cada píxel por un píxel aleatorio de su entorno; las superficies se vuelven granuladas y los bordes, deshilachados.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Distancia (píxeles):** | 1 a 50 píxeles (4) | a qué distancia máxima está el píxel sustituto |

## Ruido {#fx-group-noise}

### Añadir ruido {#fx-noise-add}

**Mapas de bits > Ruido > Añadir ruido …**

Coloca un grano aleatorio sobre la imagen. Las zonas transparentes quedan libres.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad (%):** | 0 a 100 (25) | cuánto se desvían aleatoriamente los valores de color; 0 = sin ruido |
| **Monocromo (1/0):** | 0 a 1 (0) | 1 = la misma desviación en todos los canales (grano gris), 0 = cada canal por separado (ruido de color) |

### Eliminar ruido {#fx-noise-median}

**Mapas de bits > Ruido > Eliminar ruido …**

Sustituye cada valor de color por el valor central (mediana) de su entorno. Desaparecen los valores atípicos aislados, como el polvo o los píxeles parásitos.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Radio (píxeles):** | 1 a 10 (2) | tamaño del entorno: 1 = 3 × 3 píxeles, 2 = 5 × 5 píxeles, etc. El valor se aplica en píxeles de la imagen rasterizada y en los efectos en vivo no se convierte. |

Para píxeles parásitos aislados bastan 1 o 2; los valores más altos también eliminan los detalles finos al suavizar.

## Enfoque {#fx-group-sharpen}

### Enfocar {#fx-sharpen-sharpen}

**Mapas de bits > Enfoque > Enfocar …**

Refuerza los bordes de la imagen. El efecto equivale a **Máscara de enfoque** con el doble de la intensidad como valor porcentual, radio de 1.5 píxeles y umbral 0.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Intensidad:** | 1 a 100 (40) | cuánto se refuerzan los bordes; 40 corresponde a 80 % en la máscara de enfoque |

### Máscara de enfoque {#fx-sharpen-unsharp}

**Mapas de bits > Enfoque > Máscara de enfoque …**

Enfoca reforzando la diferencia entre la imagen y una versión desenfocada. Con los tres controles deslizantes, el enfoque se controla con más precisión que con **Enfocar**.

| Campo | Rango (valor predeterminado) | Efecto |
|---|---|---|
| **Porcentaje:** | 1 a 500 (100) | intensidad; con 100, la diferencia se suma una vez |
| **Radio (píxeles):** | 1 a 50 píxeles (2) | radio del desenfoque para la comparación; pequeño = bordes finos, grande = halos de contraste más anchos |
| **Umbral:** | 0 a 255 (0) | las diferencias por debajo de este valor no se modifican; 0 = se enfoca todo |

Si al enfocar aparece ruido en las superficies lisas, aumente el **Umbral**.
