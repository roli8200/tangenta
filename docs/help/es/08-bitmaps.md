# Mapas de bits

Este capítulo describe cómo incorporar fotos y otras imágenes de píxeles a TANGENTA, ajustarlas, aplicarles efectos, convertirlas en vectores, mejorarlas con IA y recortarlas. La mayoría de los comandos están en el menú **Mapas de bits**; algunas correcciones de color se encuentran en **Efectos > Ajustar**.

## Importar imágenes

- **Archivo > Importar …** (`Ctrl+I`) coloca una o varias imágenes en el documento actual.
- **Archivo > Abrir …** (`Ctrl+O`) abre una imagen como documento nuevo (tamaño de página A4).
- **Insertar > Imagen desde la búsqueda …** o **Mapas de bits > Búsqueda de imágenes …** busca en internet fotos e iconos gratuitos, consulte [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search).
- **Mapas de bits > Generar imagen con IA …** hace que una IA pinte una imagen según su descripción, consulte [Generar imagen con IA](#dlg-ai-generate).

TANGENTA lee todos los formatos de imagen que admite Qt (PNG, JPEG, TIFF incluido de 16 bits, WebP, GIF, BMP …), además de PSD y PCX.

### Archivos RAW de cámara

Los archivos RAW de cámaras digitales se abren e importan como cualquier otra imagen, por ejemplo NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW y RAW. TANGENTA los revela al importarlos con 16 bits por canal, el balance de blancos de la cámara y el espacio de color sRGB. Después, edite la imagen como cualquier otra, por ejemplo con el [Editor de ajuste de imagen](#dlg-image-adjust).

> **Consejo:** En **Herramientas > Opciones > Global > Filtros > Asociar** puede especificar que los archivos NEF se abran en TANGENTA al hacer doble clic en ellos (en Windows).

## Convertir en mapa de bits {#dlg-convert-bitmap}

**Mapas de bits > Convertir en mapa de bits …** convierte los objetos vectoriales seleccionados en una imagen de píxeles.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Resolución:** | de 36 a 2400 ppp; más ppp da una imagen más nítida, pero más grande | la resolución de representación de **Herramientas > Opciones … > Documento > Tamaño de página** |
| **Fondo transparente** | alrededor de los objetos, la imagen sigue siendo transparente; sin la marca, se rellena de blanco | activado |

## Recortar mapa de bits, máscara de color, modo {#bitmap-commands}

| Comando | Efecto |
|---|---|
| **Mapas de bits > Recortar mapa de bits** | En una imagen recortada (marco más pequeño que la imagen), se eliminan definitivamente los píxeles que quedan fuera del marco. El archivo se hace más pequeño. |
| **Mapas de bits > Máscara de color de mapa de bits …** | Oculta un color: elija el color en **Ocultar color** y, en **Tolerancia** (0–100 %), establezca en qué medida se incluyen los colores similares. |
| **Mapas de bits > Modo** | Convierte la imagen a **Blanco y negro (1 bit) …** (con **Umbral**), **Escala de grises (8 bits)**, **Escala de grises (16 bits)**, **Duotono (8 bits) …** o **Duotono (16 bits) …** (dos colores, ponderación del segundo color). |
| **Mapas de bits > Remuestrear …** | Vuelve a calcular la imagen con una nueva resolución; consulte más abajo. |
| **Mapas de bits > Enderezar imagen …** | Endereza una imagen torcida; consulte más abajo. |

Los cuadros de diálogo de **Blanco y negro (1 bit) …** y **Duotono …** se describen en [Efectos de mapa de bits en detalle](19-bitmap-effekte.md#fx-mode-bw).

### Máscara de color de mapa de bits {#dlg-color-mask}

**Mapas de bits > Máscara de color de mapa de bits …** hace transparente un color de la imagen, por ejemplo un fondo blanco. La vista previa muestra el resultado sobre un tablero de ajedrez.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Ocultar color:** | el color que debe desaparecer (muestra de color) | blanco |
| **Tolerancia (%):** | de 0 a 100: cuánto puede desviarse un color para que se oculte igualmente; un valor más alto incluye también tonos similares (sombras, suavizado de bordes) | 10 |

### Remuestrear {#dlg-resample}

**Mapas de bits > Remuestrear …** vuelve a calcular la imagen con un nuevo número de píxeles. El tamaño en la página no cambia.

| Campo | Efecto |
|---|---|
| **Resolución:** | de 10 a 4800 ppp, referida al tamaño en la página; se propone la resolución actual. Un valor menor reduce el archivo (p. ej. 150 ppp para pantalla, 300 ppp para impresión); un valor mayor no hace más nítida una imagen |
| **Nuevo tamaño:** | muestra el número de píxeles resultante |

### Enderezar imagen {#dlg-straighten}

**Mapas de bits > Enderezar imagen …** endereza una imagen fotografiada o escaneada torcida, con vista previa.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Ángulo de rotación (0,1°):** | de −450 a 450 en décimas de grado, es decir, de −45° a +45°; 15 significa 1,5° | 0 |
| **Recortar (1/0):** | 1: la imagen se amplía lo suficiente para que no queden bordes inclinados (los bordes desaparecen); 0: la imagen solo se gira y en las esquinas quedan cuñas transparentes | 1 |

## Cuadros de diálogo con vista previa

Casi todos los comandos de imagen abren un cuadro de diálogo con vista previa:

- Debajo de la vista previa, puede cambiar entre **Solo resultado** y **Antes/después**. En Antes/después, la mitad izquierda muestra el original y la mitad derecha el resultado.
- A la derecha de los controles deslizantes hay un histograma del resultado.
- Las zonas transparentes aparecen sobre un tablero de ajedrez.
- **OK** aplica el resultado a toda la imagen con la resolución completa. Cada aplicación es un paso de deshacer (`Ctrl+Z`).

En **Herramientas > Opciones > Global > Efectos de mapa de bits** puede especificar con qué método de vista previa se abren los cuadros de diálogo y si muestran los últimos valores utilizados.

## Editor de ajuste de imagen {#dlg-image-adjust}

**Mapas de bits > Editor de ajuste de imagen …** reúne las correcciones fotográficas más importantes en un solo cuadro de diálogo.

![Editor de ajuste de imagen con vista previa antes/después y controles deslizantes](img/dlg-image-adjust.jpg)

| Ajuste | Efecto |
|---|---|
| **Ajuste automático** | Interruptor: estira automáticamente el rango tonal antes de que actúen los controles deslizantes. |
| **Temperatura** | más cálido (más amarillo) o más frío (más azul) |
| **Matiz** | desplazamiento entre verde y magenta, contra las dominantes de color |
| **Saturación** | colores más intensos o más pálidos |
| **Luminosidad** | toda la imagen más clara o más oscura |
| **Contraste** | diferencia entre claro y oscuro |
| **Iluminaciones** | solo las zonas claras |
| **Sombras** | solo las zonas oscuras |
| **Medios tonos** | los niveles de luminosidad intermedios |

**Restablecer original** pone todos los controles deslizantes a cero y desactiva el ajuste automático.

**Mapas de bits > Ajuste automático** aplica solo la corrección tonal automática, sin cuadro de diálogo.

### Más correcciones de color {#dlg-color-corrections}

En **Efectos > Ajustar** y **Efectos > Corrección** hay más correcciones con vista previa. Cada cuadro de diálogo con todos sus campos se describe en el capítulo [Efectos de mapa de bits en detalle](19-bitmap-effekte.md#fx-adjust-bci):

| Comando | Descripción breve |
|---|---|
| **Mejora de contraste**, **Ecualización local …** | mejoran el contraste de forma global o por zonas |
| **Equilibrio muestra/destino …** | para sombras, medios tonos e iluminaciones, tome una **Muestra** con el cuentagotas en la vista previa y asigne a cada una un **Color de destino** |
| **Curva tonal …** | consulte [Curva tonal](#dlg-tone-curve) |
| **Brillo/contraste/intensidad …** (`Ctrl+B`), **Equilibrio de color …** (`Ctrl+Shift+B`), **Gamma …** | controles deslizantes clásicos |
| **Tono/saturación/brillo …** (`Ctrl+Shift+U`) | desplazar colores, saturación y brillo |
| **Corrección selectiva …** | cambiar un rango de **Colores** (rojos, amarillos … negros) en cian, magenta, amarillo y negro, de forma **Relativo** o **Absoluto** |
| **Reemplazar colores …** | sustituir un **Color antiguo** (también con el cuentagotas) por un **Color nuevo**; **Intervalo**, tono, saturación, brillo |
| **Desaturar** | convertir a escala de grises |
| **Mezclador de canales …** | para cada **Canal de salida**, mezclar las proporciones de rojo, verde, azul y una constante |
| **Invertir**, **Posterizar …** | negativo; reducir el número de niveles tonales |

## Curva tonal {#dlg-tone-curve}

**Efectos > Ajustar > Curva tonal …** cambia la distribución de la luminosidad con una curva. El valor de entrada va en horizontal y el valor de salida en vertical; la diagonal significa «sin cambios».

1. En **Canal activo**, elija RGB (todos los canales) o un solo canal (**Rojo**, **Verde**, **Azul**).
2. Haga clic en la curva para establecer un punto y arrástrelo. Hacia arriba aclara, hacia abajo oscurece. Una ligera forma de S aumenta el contraste.
3. Para eliminar un punto, arrástrelo lejos fuera del campo. Siempre quedan dos puntos.
4. **Restablecer canal activo** restablece solo la curva del canal seleccionado.

![curva tonal con una curva en S en el canal RGB](img/dlg-tone-curve.jpg)

## Efectos de mapa de bits {#dlg-bitmap-effects}

En el menú **Mapas de bits**, los efectos están ordenados por grupos:

| Grupo | Efectos |
|---|---|
| **Efectos 3D** | Rotación 3D, Perspectiva, Esfera, Cilindro, Rizo de página, Relieve, Pellizcar/Abombar |
| **Trazos artísticos** | Posterizar, Carboncillo, Impresionismo, Acuarela, Esgrafiado, Papel ondulado, Bloc de bocetos, Pintura al óleo |
| **Desenfoque** | Suavizar, Atenuar, Desenfoque gaussiano, Desenfoque de movimiento, Desenfoque radial, Desenfoque de zoom |
| **Transformación de color** | Solarizar, Psicodélico, Semitono |
| **Contorno** | Buscar bordes, Detectar bordes, Trazar contorno |
| **Creativo** | Tejido, Bloque de vidrio, Marco, Vidrio ahumado, Cristalizar, Mosaico, Viñeta |
| **Distorsionar** | Pixelar, Onda, Remolino, Viento, Mosaico de baldosas, Difuminar |
| **Ruido** | Añadir ruido, Eliminar ruido |
| **Enfoque** | Enfocar, Máscara de enfoque |

Cada efecto con ajustes abre un cuadro de diálogo de vista previa con controles deslizantes. **Restablecer** recupera los valores predeterminados. Cada uno de estos cuadros de diálogo, con todos sus campos, rangos y valores predeterminados, se describe en el capítulo [Efectos de mapa de bits en detalle](19-bitmap-effekte.md); `F1` o **?** en el cuadro de diálogo saltan directamente a la sección correspondiente.

**Aplicado a una imagen**, el efecto cambia los píxeles directamente.

**Aplicado a un objeto vectorial, a un texto o a un grupo**, el efecto se añade como efecto en vivo: el objeto sigue siendo editable. La ventana acoplable **Efectos** enumera los efectos del objeto; allí puede mostrarlos y ocultarlos, editarlos, reordenarlos o eliminarlos, o convertirlos definitivamente en un mapa de bits con **Aplicar efectos** (consulte [Efectos](07-effekte.md#docker-effects)).

### Cuadros de diálogo especiales

**Cilindro**, **Rizo de página** y **Marco** (Creativo) tienen cuadros de diálogo propios: consulte [Cilindro](19-bitmap-effekte.md#fx-3d-cylinder), [Rizo de página](19-bitmap-effekte.md#fx-3d-pagecurl) y [Marco](19-bitmap-effekte.md#fx-creative-frame). En un marco SuperClip, el efecto **Marco** recorta el contenido por el borde calculado.

### Dibujar y pintar como a mano

**Bloc de bocetos**, **Carboncillo**, **Acuarela** e **Impresionismo** trabajan como un artista: primero simplifican la imagen (el follaje, las redes y los pequeños detalles desordenados se convierten en superficies tranquilas), después dibujan los contornos y por último añaden tono, sombreado o color. Un control con el mismo nombre funciona igual en todos ellos:

- **Detalles (pocos – muchos)**: a la izquierda, un boceto rápido de las formas grandes; a la derecha, cada detalle.
- **Soltura**: a la izquierda, líneas limpias y continuas; a la derecha, trazos de boceto sueltos con líneas de búsqueda.
- **Dejar las luces / Borrar las luces / Reservar las luces**: cuánto de las zonas claras se queda como papel blanco.
- **Borde abierto**: el dibujo se desvanece de forma irregular en el papel hacia el borde de la imagen.

En **Bloc de bocetos** también controla el sombreado, la separación del sombreado, la dirección (siguiendo la forma o siempre con el **Ángulo de la mano**), el sombreado cruzado en las sombras, la dureza del **Lápiz** desde H (claro y fino) hasta 6B (blando y oscuro) y la textura del papel. **Carboncillo** añade **Carboncillo en superficies** y **Difuminar**; **Acuarela** añade un **Dibujo previo a lápiz** que se transparenta a través de las aguadas, e **Intensidad del color**.

**Impresionismo** tiene arriba la lista **Estilo**: Monet (según «Impresión, sol naciente»: TANGENTA observa primero la imagen –se elabora lo cercano y esencial, la lejanía solo se insinúa en la bruma–, aplica un fondo fino con unas pocas marcas deliberadas y luego lo pinta todo mediante transferencia de estilo con la pincelada del cuadro de Monet; **Pincelada del modelo** establece con qué intensidad, **Colores (foto – modelo)** si se mantienen los colores de la foto o se utiliza la armonía de colores de Monet), Renoir (suave y cálido), Pissarro (trazos densos y cruzados), Sisley (luminoso y frío), Van Gogh (pinceladas largas y amplias con contornos), Seurat (puntos de color puro) y Cézanne (planos de color inclinados con contornos azules). **Longitud del trazo** y **Sombras de color** parten del estilo elegido (en el centro = como el pintor); **Lienzo visible** y **Contornos** se suman a él.

**Modelos de dibujo:** Bloc de bocetos, Carboncillo y el dibujo previo de Acuarela dibujan los contornos como a mano con los modelos «Informative Drawings» (licencia MIT); con el modelo de profundidad «Depth Anything V2» (Apache-2.0), TANGENTA ve qué está delante y qué solo se insinúa en la lejanía. Si faltan, el cuadro de diálogo muestra arriba **Descargar modelos de dibujo**: dos modelos de dibujo de unos 17 MB cada uno y el modelo de profundidad de unos 27 MB, en total unos 61 MB, descargados una sola vez y verificados con suma de comprobación. Sin los modelos, TANGENTA calcula las líneas por sí mismo; todos los controles siguen funcionando. Los efectos se calculan en segundo plano: el puntero del ratón muestra el reloj de arena y bajo la vista previa avanza una barra de progreso.

[Vídeo: Efectos de mapa de bits de un vistazo: 8 efectos en una foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Vídeo: Foto con marco deshilachado y tinte rojo: efecto de marco y multiplicar](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Dibujar con IA {#dlg-ai-art}

**Mapas de bits > Trazos artísticos > Dibujar con IA …** es la segunda opinión frente a los trazos calculados: un modelo de imagen (OpenAI o Google Gemini, con la cuenta como en [Optimizar imagen con IA](#dlg-ai-image)) vuelve a dibujar la imagen.

- **Estilo**: **Boceto a lápiz**, **Dibujo al carboncillo**, **Dibujo a tinta**, **Acuarela** o **Impresionismo** con **Al estilo de** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat o Cézanne.
- **Configuración**: controles deslizantes como en los trazos calculados, según el estilo, p. ej. **Detalles**, **Contornos**/**Borde**, **Soltura**, **Sombreado**, **Dureza**, **Difuminar**, **Agua**, **Intensidad del color**, **Tamaño del trazo**, **Longitud del trazo** y **Luces**. Los modelos de imagen no tienen controles de estilo propios; TANGENTA escribe el ajuste como instrucción en la solicitud. En el centro (valor predeterminado) no se añade nada; hacia los extremos, cada vez con más claridad. Por eso el efecto es menos exacto que con los efectos calculados. **Cercanía a la foto** se aplica a todos los estilos: bajo = interpretación libre del motivo, alto = formas y detalles como en la foto (con gpt-image-1 también el ajuste «input_fidelity»). Los controles deslizantes se recuerdan por estilo.
- **Petición**: además, p. ej. «fondo solo insinuado».
- **Dibujar** envía la imagen a la IA; cada solicitud adicional produce una nueva **variante**, con el original a la izquierda para compararla.
- **Aplicar** sustituye los píxeles de la imagen (se puede deshacer). Las imágenes recortadas siguen recortadas.

La IA mantiene la composición y las proporciones, pero inventa los detalles de nuevo. Los efectos calculados, en cambio, funcionan sin internet, exactamente sobre el original y como efectos en vivo.

## SuperTrace y Calco rápido {#dlg-trace}

> **Procedimiento:** paso a paso en [Vectorizar un logotipo o un boceto](18-ablaeufe.md#workflow-trace).

SuperTrace convierte una imagen de píxeles en curvas vectoriales, por ejemplo un logotipo escaneado.

- **Mapas de bits > Calco rápido** calca sin cuadro de diálogo. El valor preestablecido que utiliza se elige en **Herramientas > Opciones > Espacio de trabajo > SuperTrace** (**Calco rápido:** «Último utilizado» o un tipo de imagen fijo). Allí, **Rendimiento** controla también cuánto se reduce la imagen previamente (más rápido frente a más preciso).
- **Mapas de bits > Calco de contorno** abre el cuadro de diálogo **SuperTrace** con un valor preestablecido: **Dibujo lineal**, **Logotipo**, **Logotipo detallado**, **Imágenes prediseñadas**, **Imagen de baja calidad** o **Imagen de alta calidad**.

![Cuadro de diálogo SuperTrace con vista previa de antes y después](img/dlg-trace.jpg)

### Vista previa

Arriba, elija la **Vista previa**: **Antes y después**, **Vista previa grande** o **Superposición de estructura alámbrica** (con **Transparencia** ajustable). La rueda del ratón hace zoom y la vista se desplaza con el ratón; también hay botones para acercar, alejar y ajustar la imagen completa.

### Pestaña Configuración

| Ajuste | Efecto |
|---|---|
| **Tipo de imagen** | valor preestablecido como arriba; ajusta todos los controles deslizantes en consecuencia |
| **Detalle** | Poco detalle fusiona las manchas pequeñas con su entorno. |
| **Suavizado** | Suaviza los contornos y ahorra nodos. |
| **Suavizado de esquinas** | Los valores más altos redondean las esquinas. |
| **Eliminar imagen original** | La imagen se elimina después del calco. |
| **Quitar fondo** | Omite el color de fondo: **Elegir color automáticamente** (el color de borde más frecuente) o **Especificar color:** (muestra de color o cuentagotas; después, haga clic en la vista previa) |
| **Quitar el color de toda la imagen** | Sin la marca de verificación, solo desaparecen las zonas de este color que tocan el borde de la imagen. |
| **Unir los objetos adyacentes del mismo color** | menos curvas, más grandes |
| **Quitar superposición de objetos** | Cada zona de color queda solo en su propia región en lugar de apilarse unas sobre otras. |
| **Agrupar objetos por color** | Las curvas del mismo color van a un grupo. |
| **Detectar degradados** | Los degradados de color se convierten en rellenos degradados reales en lugar de muchos escalones de color. En logotipos con fondo, active primero **Quitar fondo**. Con **Líneas de contorno**, evita líneas en los escalones de color de un degradado. |

Arriba a la derecha, elija el **Tipo de calco**:

- **Contorno (áreas)**: áreas de color, como se ha descrito arriba.
- **Línea central (trazos)**: las líneas oscuras se convierten en trazos a lo largo de su centro, con una anchura de contorno ajustable. Adecuado para dibujos de línea, planos y escritura a mano.
- **Líneas de contorno (solo contornos)**: solo los contornos de las áreas como líneas, por ejemplo para plotters de corte o láseres.

Mientras TANGENTA recalcula después de un cambio, la vista previa muestra **Recalculando …**; después muestra el estado actual.

### Pestaña Colores

En **Número de colores** establece cuántos colores se usan para el calco; **Ordenar por** ordena la lista por **Frecuencia** o **Similitud**. Seleccione varios colores y haga clic en **Fusionar** para combinarlos en un solo color; **Editar …** cambia el color seleccionado.

### Resultado

**Detalles del resultado del calco** muestra el número de curvas, nodos y colores. Con los botones **Deshacer** y **Rehacer** retrocede y avanza dentro del cuadro de diálogo, **Restablecer** recupera el valor preestablecido, **Opciones …** abre las opciones de SuperTrace y **Ayuda** muestra unas breves instrucciones. **OK** crea las curvas como grupo.

[Vídeo: Contorno de imagen para cortadoras láser y de vinilo: línea de corte alrededor de una figura](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Vectorizar por línea central {#trace-centerline}

**Mapas de bits > Vectorizar por línea central …** convierte dibujos de línea, planos, escritura a mano o firmas en líneas abiertas a lo largo del centro de los trazos, a diferencia de SuperTrace, que calca los contornos como áreas. Las líneas reciben como contorno la anchura de trazo medida y extremos redondeados.

| Ajuste | Efecto |
|---|---|
| **Umbral (0 = automático):** | a partir de qué luminosidad un píxel cuenta como trazo; 0 determina el umbral automáticamente |
| **Línea más corta (píxeles):** | los fragmentos más cortos se descartan (motas, flecos) |
| **Suavizado:** | más alto = menos nodos, líneas más tranquilas |
| **Misma anchura (1/0):** | 1: una anchura de contorno común en una sola curva; 0: cada línea con su propia anchura como curva propia |

La vista previa muestra la imagen atenuada con las líneas encontradas en rojo. El resultado se coloca sobre la imagen; los cruces dividen las líneas en subtrayectos separados.

## Generar imagen con IA {#dlg-ai-generate}

**Mapas de bits > Generar imagen con IA …** hace que un modelo de imagen pinte una imagen según su descripción: una foto, una ilustración, una acuarela. Es útil cuando la [Búsqueda de imágenes](10-bildersuche.md#dlg-image-search) no encuentra ninguna foto libre adecuada. En «Sencillo», el mismo cuadro de diálogo se abre desde la pestaña **Elementos**, la pestaña **IA** y **Imagen IA …** en la barra contextual de un marco de foto vacío, consulte [Generar imagen con IA en «Sencillo»](21-einfach.md#simple-elemente-ai).

1. En **¿Qué debe mostrar la imagen?**, describa el motivo con sus propias palabras, por ejemplo «campo de girasoles con luz de atardecer, montañas al fondo». Puede escribir en español. `Enter` genera las imágenes y `Shift+Enter` empieza una línea nueva.
2. Elija el **Estilo**: **Foto**, **Ilustración**, **Acuarela**, **Plano** (formas sencillas en colores nítidos, sin degradados), **3D**, **Dibujo**, **Óleo** o **Cómic**.
3. Compruebe la **Relación de aspecto:** (consulte más abajo) y elija en **Variantes:** cuántas imágenes pinta la IA: 1, 2, 3 o 4.
4. Haga clic en **Generar imágenes**. El [indicador de progreso](09-ki.md#ai-progress) muestra lo que ocurre; allí puede cancelar la solicitud. La IA suele tardar entre medio minuto y dos minutos.
5. En **Variantes**, haga clic en la mejor imagen. **Generar más variantes** vuelve a preguntar a la IA; las variantes anteriores se conservan.
6. Inserte la variante con uno de los botones de abajo. Un doble clic en una variante equivale al botón en negrita.

| Relación de aspecto | Preseleccionada si … |
|---|---|
| **Como el marco** | hay un marco de foto seleccionado |
| **Como la imagen** | hay una imagen seleccionada |
| **Como la página**, por ejemplo «(A4 vertical)» | no hay nada de eso seleccionado |
| **Cuadrado (1:1)**, **Horizontal (3:2)**, **Vertical (2:3)**, **Panorámico (16:9)** | para elegir libremente |

OpenAI pinta imágenes de 1024 × 1024, 1536 × 1024 o 1024 × 1536 píxeles; TANGENTA pide el formato más próximo y lo recorta centrado a la relación de aspecto elegida. A Google Gemini se le transmite la relación de aspecto.

| Botón | Efecto |
|---|---|
| **Insertar** o **Insertar como imagen nueva** | La variante se coloca como imagen nueva en el centro de la página: con la relación de aspecto de la página, tan grande como la página; si no, como máximo el 60 % de la página. |
| **Colocar en el marco** (hay un marco de foto seleccionado) | La variante rellena el marco. Un doble clic en el marco selecciona la imagen que contiene, para moverla. |
| **Sustituir imagen** (hay una imagen seleccionada) | La variante sustituye los píxeles de la imagen. La posición, el tamaño, el marco y los efectos se mantienen; si la relación de aspecto es otra, TANGENTA recorta centrado. |

Insertar es un paso de deshacer. El nombre de la imagen (pestaña **Capas** o Administrador de objetos) indica su origen, por ejemplo «Imagen IA (OpenAI, gpt-image-2): Campo de girasoles con luz de atardecer». Su descripción se convierte en el [texto alternativo](04-objekte.md#dlg-alt-text) de la imagen.

### Para imprimir: aumentar la resolución

Una imagen de la IA tiene como máximo unos 1500 píxeles. En una hoja A4 son unos 125 ppp; para imprimir hacen falta unos 300 ppp. Por eso, en los formatos de papel el cuadro de diálogo indica debajo del botón cuántos ppp tiene la imagen con el tamaño elegido y ofrece **Después, aumentar la resolución para imprimir** (activado; TANGENTA recuerda la elección). Si la casilla está marcada y la imagen queda por debajo de 300 ppp, tras insertarla se abre [Aumentar resolución con IA](#dlg-ai-upscale) con la imagen nueva. El aumento de resolución se calcula en su equipo y no cuesta nada. En los formatos de pantalla en píxeles (Instagram, presentación) no aparece esta opción; ahí basta la imagen de la IA.

### Acceso a IA, datos y costes

- El cuadro de diálogo necesita un [acceso a IA](09-ki.md#dlg-ai-accounts) a **OpenAI** o **Google Gemini** con clave de API, como [Optimizar imagen con IA](#dlg-ai-image). En **Acceso IA:** elija el acceso, el modelo de imagen y, para OpenAI, la calidad (**Alta**, **Media** como valor predeterminado, **Baja**). Si no hay ningún acceso adecuado, el cuadro de diálogo muestra un aviso con **Configurar IA …**.
- Encima del botón **Generar imágenes** se indica adónde va la descripción: su descripción (con el estilo, completada en inglés) se envía al proveedor elegido y se procesa allí. TANGENTA no envía ninguna imagen de su documento.
- La facturación se realiza según el uso con el proveedor, no a través de TANGENTA. Cada variante es una imagen propia: 4 variantes cuestan aproximadamente el doble que 2. OpenAI pinta todas las variantes en una sola solicitud; Gemini, una tras otra.
- La IA no pone texto en la imagen, salvo que la descripción lo pida. Es mejor colocar los títulos y los textos encima como texto de TANGENTA: se mantienen nítidos y editables.

> **Atención:** Revise con atención las imágenes de la IA antes de imprimir, sobre todo las manos, las caras y el texto. Para las imágenes de la IA rigen las condiciones de uso del proveedor.

## Optimizar imagen con IA {#dlg-ai-image}

**Mapas de bits > Optimizar imagen con IA …** mejora una foto seleccionada con un servicio de IA. En **Método**, elija entre dos enfoques:

- **La IA edita la imagen**: un modelo de imagen (OpenAI o Google Gemini) edita una copia de la imagen. TANGENTA transfiere el resultado al original.
- **La IA sugiere valores para los controles**: la IA ve una copia reducida y solo sugiere valores para los controles deslizantes; el cálculo se realiza en TANGENTA sobre el original. Rápido y económico, pero limitado a estos controles deslizantes.

Ambos métodos requieren un [acceso a IA](09-ki.md#dlg-ai-accounts) con su propia clave de API. **Configurar …**, junto al campo **Acceso a IA**, abre directamente **Herramientas > Opciones > Global > IA**.

![Cuadro de diálogo Optimizar imagen con IA, método «La IA edita la imagen»](img/dlg-ai-image.jpg)

### Por qué el campo Acceso a IA aparece atenuado

El campo está bloqueado si no hay configurado ningún acceso adecuado. El cuadro de diálogo muestra entonces un aviso.

- El acceso **Claude (suscripción mediante Claude Code)** no puede transmitir imágenes y nunca aparece aquí.
- Para **La IA edita la imagen** solo aparecen los accesos de **OpenAI** y **Google Gemini**, porque solo estos ofrecen un modelo de imagen.
- Para **La IA sugiere valores para los controles** también son adecuados Claude con clave de API, DeepSeek, Ollama y LiteLLM, siempre que el modelo seleccionado pueda ver imágenes.

### La IA edita la imagen

1. Elija el **Acceso a IA** y, en **Modelo de imagen**, el modelo del proveedor (para OpenAI, por ejemplo, gpt-image-2, gpt-image-1.5, gpt-image-1-mini; para Gemini, gemini-2.5-flash-image o gemini-3-pro-image-preview). Puede escribir nombres de modelo propios. Para OpenAI, elija además la calidad **Alta**, **Media** o **Baja**: más alta es más precisa, tarda más y cuesta más.
2. En **Destino**, elija el aspecto deseado: **Natural y equilibrado**, **Vivo, colores intensos**, **Cálido**, **Frío**, **Luminoso y alegre**, **Atmosférico, más oscuro** o **Para impresión**.
3. En **Mejorar**, marque las tareas:
    - **Eliminar dominante de color, balance de blancos**
    - **Exposición y contraste**
    - **Colores naturales e intensos**
    - **Realzar el cielo**
    - **Enfocar, resaltar detalles**
    - **Eliminar ruido**
    - **Suavizar la piel (retrato)**
    - **Restaurar foto antigua**
    - **Colorear foto en blanco y negro**
4. En **Petición** también puede describir con sus propias palabras lo que debe cambiar, por ejemplo «cielo un poco más azul, caras más claras».
5. En **Aplicar**, elija cómo llega el resultado a la imagen (consulte más abajo).
6. Haga clic en **Editar con IA** (pulsar Intro en el campo **Petición** tiene el mismo efecto). La respuesta suele tardar entre medio minuto y dos minutos.

#### Aplicar: color y luz o imagen IA

- **Aplicar color y luz al original**: el original conserva toda su resolución, profundidad de color y nitidez. Se transfieren los colores, el balance de blancos, la exposición y las correcciones de gran superficie de la IA. Es la opción predeterminada.
- **Aplicar imagen IA**: la imagen de la IA sustituye al original. Tiene como máximo 1536 píxeles y se escala al tamaño original; los detalles pueden cambiar.

Las tareas enfocar, eliminar ruido, suavizar la piel, restaurar y colorear cambian el contenido de la imagen. No se pueden transferir como color y luz: si marca una de ellas, TANGENTA establece automáticamente **Aplicar** en **Aplicar imagen IA**.

> **Consejo:** Si la IA ha desplazado o redibujado la imagen, el cuadro de diálogo lo indica. Con «color y luz» se transfieren entonces principalmente el color y la luminosidad generales.

#### Variantes, intensidad y ajuste fino

Cada clic adicional en **Otra variante** envía una nueva solicitud y crea otra variante. En **Variante** puede comparar todos los resultados.

| Control deslizante | Efecto |
|---|---|
| **Intensidad (%)** | 0 % = original, 100 % = el resultado de la IA, hasta 150 % amplificado |
| **Local (%)** | solo con «color y luz»: con qué precisión se transfieren las correcciones de gran superficie de la IA (cielo, zonas aclaradas); 0 = una única asignación de color para toda la imagen |
| Temperatura, Matiz, Saturación, Luminosidad, Contraste, Iluminaciones, Sombras, Medios tonos | ajuste fino como en el [Editor de ajuste de imagen](#dlg-image-adjust) |
| **Estirar antes los niveles tonales (como Ajuste automático)** | corrección tonal automática antes de los controles deslizantes |

**OK** aplica a la imagen la variante seleccionada con todos los controles deslizantes.

### La IA sugiere valores para los controles

1. Elija el **Acceso a IA**, el **Destino** y, en **La IA puede cambiar**, los ámbitos permitidos: **Dominante de color (temperatura, matiz)**, **Exposición y contraste**, **Saturación**.
2. Introduzca una **Petición** si es necesario.
3. Haga clic en **Preguntar a la IA**. La IA establece los controles deslizantes; debajo del botón aparece un comentario de la IA.
4. Ajuste los controles deslizantes si es necesario o haga clic en **Volver a preguntar a la IA**. **OK** aplica los valores.

### Costes

La facturación se realiza según el uso con el proveedor, no a través de TANGENTA. Para la edición de imágenes, TANGENTA envía la imagen con un máximo de 1536 píxeles; para las sugerencias de los controles deslizantes, una copia reducida.

## Aumentar resolución con IA {#dlg-ai-upscale}

> **Procedimiento:** paso a paso en [Aumentar la resolución de las imágenes para imprimir](18-ablaeufe.md#workflow-upscale).

Una foto que aparece grande en la impresión necesita muchos píxeles: unos 300 ppp en el tamaño impreso. Si tiene muy pocos, se ve borrosa o pixelada. **Mapas de bits > Aumentar resolución con IA …** recalcula la imagen con más píxeles. Una IA añade detalles finos que faltan en el original; el resultado se ve más nítido que una ampliación normal.

- El tamaño en la página sigue siendo exactamente el mismo. Solo se sustituyen los píxeles; el marco, el recorte, el giro y los efectos se quedan como están.
- Todo se calcula en su equipo. Ninguna imagen sale del equipo y no hay ningún coste.
- Un JPEG sigue siendo un JPEG (alta calidad); una imagen con transparencia se guarda como PNG. Así los archivos mantienen un tamaño razonable.

Seleccione una imagen y abra el cuadro de diálogo. En «Sencillo» también puede usar **Aumentar resolución** en la barra contextual o en la pestaña **IA**.

| Campo | Significado |
|---|---|
| **Imagen:** | píxeles de la imagen y su tamaño en la página en mm |
| **Resolución:** | la resolución efectiva en ppp con ese tamaño |
| **Objetivo:** | **Para imprimir: 300 dpi** (predeterminado), **Para impresiones grandes: 400 dpi**, **Tamaño doble (2 ×)** o **Tamaño cuádruple (4 ×)**. Debajo aparecen los píxeles nuevos, el factor, la resolución nueva y el tamaño aproximado del archivo. Si la imagen ya alcanza el objetivo, el cuadro de diálogo indica «no hay nada que hacer». TANGENTA no amplía más de ocho veces. |
| **Calidad:** | **Máxima calidad (fotos)**: modelo Real-ESRGAN x4plus, para fotos. **Rápido**: modelo Real-ESRGAN General x4v3, unas diez veces más rápido y algo más suave. Debajo se indica cuánto tardará aproximadamente y si calcula el procesador o la tarjeta gráfica. |
| **Imágenes:** | **Solo la imagen seleccionada** o **Todas las imágenes por debajo de … dpi** del documento. El umbral es 300 ppp; el cuadro de diálogo indica cuántas imágenes quedan por debajo. Se cuentan todas las páginas, la página maestra y todos los idiomas de un documento multilingüe, cada una con su tamaño en la página. |

**Vista previa:** a la izquierda, el cuadro de diálogo muestra el centro de la imagen en la resolución de destino, píxel a píxel: a la izquierda sin IA (solo ampliado), a la derecha con IA. Así ve antes de calcular lo que aporta la IA.

**Aumentar resolución** lo inicia. Una ventana de progreso muestra el estado; con varias imágenes, por ejemplo «Aumentando la resolución con IA: imagen 2 de 5 …». Con **Cancelar**, todas las imágenes se quedan como estaban. Todas las imágenes recalculadas juntas forman un solo paso de deshacer. Después, la barra de estado indica en cuántas imágenes se ha aumentado la resolución.

**¿Qué calidad?** Si calcula una tarjeta gráfica dedicada (véase [Tarjeta gráfica para los modelos de IA](09-ki.md#ai-gpu)), está preseleccionada **Máxima calidad (fotos)**; si no, **Rápido**. En el procesador, «Máxima calidad» puede tardar fácilmente media hora con una foto grande; «Rápido» basta para la mayoría de los impresos. La estimación de tiempo se basa en mediciones en su equipo y es más precisa con cada ejecución.

**Modelos:** la instalación típica incluye los dos modelos Real-ESRGAN (licencia BSD-3-Clause). Si faltan, el cuadro de diálogo muestra **Descargar modelos**: TANGENTA los descarga una vez de Internet, los comprueba y los guarda en la carpeta de modelos. Sus imágenes no se transmiten.

> **Consejo:** Qué imágenes son demasiado pequeñas también lo indican la comprobación previa de **Compartir como PDF** (con CMYK y PDF/X: mapas de bits por debajo de 150 ppp) y el informe de [Recopilar para salida](12-dateien.md#collect-output) (imágenes por debajo de 200 ppp). Ambos proponen **Mapas de bits > Aumentar resolución con IA …** como solución.

> **Atención:** La IA inventa detalles. En el texto dentro de la imagen, en las caras y en los patrones finos puede equivocarse. Compruebe el resultado en la vista previa y con un zoom del 100 %.

## Ampliar la imagen con IA {#dlg-ai-expand}

**Mapas de bits > Ampliar la imagen con IA …** pinta en una foto un borde que falta, acorde con la imagen: más cielo, más prado, la continuación de una pared. Esto se necesita a menudo en la maquetación: una foto vertical tiene que llenar un marco horizontal, o faltan unos milímetros de sangrado en el borde de la página para la impresión.

El original se conserva píxel a píxel. Solo en los bordes ampliados se funde suavemente con el borde nuevo en una franja estrecha. La imagen crece con el borde nuevo y se queda en su sitio.

| Ajuste | Significado |
|---|---|
| **Ampliar** | **Rellenar el marco**: hasta el marco, si la imagen está en un marco SuperClip o si su marco se ha ampliado con la herramienta Forma. **Hasta el borde de la página con sangrado**: en los lados cercanos al borde de la página, más allá del borde. **Relación de aspecto**: por igual en ambos lados, p. ej. a 16:9 o al formato A. **Libre**: valores propios para cada lado. |
| **Sangrado** | cuánto sobresale la imagen del borde de la página (las imprentas suelen pedir 2 o 3 mm) |
| **Borde nuevo** | Izquierda, Arriba, Derecha, Abajo en mm, tal como aparecen en el documento. Si cambia un valor aquí, se pasa a **Libre**. Debajo verá el nuevo tamaño en mm y en píxeles y la proporción del borde nuevo en la superficie. |
| **En el borde nuevo** | vacío = continuar la imagen de forma adecuada; si no, una petición, p. ej. «más cielo con nubes» |
| **Acceso a IA**, **Modelo de imagen** | acceso a OpenAI o Google Gemini con una clave de API, como en [Optimizar imagen con IA](#dlg-ai-image) |

**Ampliar** envía la imagen a la IA; la ventana de progreso muestra lo que está ocurriendo. Cada solicitud adicional (**Otra variante**) produce una nueva variante; puede recorrerlas con las flechas. **Aplicar** inserta la variante mostrada; **Edición > Deshacer** restaura la imagen original.

Conviene saber:

- La IA trabaja con un máximo de unos 1500 píxeles. Por eso, en fotos grandes el borde nuevo es menos nítido que el original; con unos pocos milímetros de sangrado no se nota.
- Cuanto mayor sea el borde nuevo en comparación con la imagen, más tiene que inventar la IA. Si es mayor que la propia imagen, el cuadro de diálogo le avisa.
- Para el sangrado sin IA, la imposición ofrece **Completar el sangrado que falta (reflejar el borde de la página)**, consulte [Preparar para la impresión](12-dateien.md#print-ready).

## Asistente de recorte {#dlg-cutout-assistant}

> **Procedimiento:** paso a paso en [Recortar una imagen](18-ablaeufe.md#workflow-cutout).

**Mapas de bits > Asistente de recorte …** elimina el fondo de una foto. Pruebe primero con IA: **Recortar con IA** encuentra el motivo y lo marca. Si no queda del todo bien, retóquelo a mano o márquelo todo a mano: se pinta una banda sobre el borde, se rellena el interior y TANGENTA calcula la opacidad de cada píxel de la banda. El pelo fino se conserva y los halos de color del fondo anterior se pueden eliminar.

![Asistente de recorte con una banda verde alrededor de una persona con pelo](img/dlg-cutout-assistant.jpg)

### Recortar con IA {#dlg-cutout}

En la parte superior del asistente, elija el **Método** y haga clic en **Recortar con IA**:

- **Local, al píxel (sin conexión)**: un modelo de recorte encuentra el motivo en su equipo. Ninguna imagen sale del equipo.
- **OpenAI (contorno desde la nube)**: envía la imagen a OpenAI (gpt-image-1.5). Solo se utiliza el contorno; los colores siguen siendo los del original. Se necesita una cuenta de OpenAI con clave de API; OpenAI factura los costes.

La IA coloca la banda verde sobre el borde y rellena el motivo; la vista previa aparece enseguida. Revise los bordes sobre distintos fondos y ampliados. Donde falte algo o quede de más, retóquelo con las herramientas que se describen más abajo (consulte los pasos). `Ctrl+Z` vuelve a quitar la marca de la IA.

La primera vez que recorta en local, TANGENTA pregunta si debe descargar una vez el modelo **BiRefNet** (unos 224 MB, licencia MIT). El archivo se verifica y se guarda en la carpeta de datos del programa, en `models`. Después, el recorte funciona sin internet.

> **Nota:** El recorte local requiere ONNX Runtime. Está incluido en los paquetes para Windows, Linux y Mac con Apple silicon; en los Mac con procesador Intel, debe instalarlo usted mismo (consulte [Preguntas frecuentes](16-fragen.md)). El recorte a mano funciona sin él.

### Procedimiento a mano

1. **Dibujar borde**: arrastre una franja sobre el borde del objeto, mitad sobre el objeto y mitad sobre el fondo. Para el pelo y la piel de animales, pinte más ancho, de modo que todos los mechones finos queden dentro de la franja verde. El borde de la imagen cierra la franja.
2. **Relleno**: haga clic dentro del borde (no sobre la franja) para rellenar el objeto. Si después queda relleno casi toda la imagen, el borde tiene un hueco: deshaga el paso, cierre el hueco con **Dibujar borde** y vuelva a rellenar.
3. Haga clic en **Vista previa**. TANGENTA calcula los bordes; una barra de progreso muestra el estado. Una vez calculada la vista previa, se recalcula automáticamente tras cada cambio.
4. Compruebe el resultado sobre distintos fondos. Si falta algo o ha quedado fondo, corrija allí el borde con **Dibujar borde** y el **Borrador** y vuelva a rellenar con **Relleno**.
5. Elija el **Resultado** y haga clic en **OK**.

### Herramientas

| Herramienta | Efecto |
|---|---|
| **Dibujar borde** | pinta la franja verde sobre el borde |
| **Borrador** | borra el borde dibujado y el relleno |
| **Relleno** | rellena el interior del borde |
| **Mano** | desplaza la imagen; también manteniendo pulsada la `barra espaciadora` o con el botón central del ratón |

En **Opciones de herramienta**, establezca el **Tamaño de punta** en píxeles; las teclas `[` y `]` lo reducen y lo aumentan. La rueda del ratón hace zoom; los botones situados sobre la imagen acercan, alejan y muestran la imagen en **Tamaño original (1:1)** o como **Imagen completa**. El área **Consejos** explica la herramienta seleccionada en ese momento.

### Vista previa

- **Mostrar marca**, **Mostrar relleno**: muestran u ocultan la banda y el relleno.
- **Mostrar imagen original**: muestra la imagen sin cambios.
- **Fondo**: **Tablero de ajedrez**, **Blanco**, **Negro**, **Gris** o **Verde**. Revise los bordes sobre fondos claros y oscuros: así se ven los halos y los restos.

### Bordes

| Ajuste | Efecto |
|---|---|
| **Eliminar halo de color** | Los bordes semitransparentes (pelo) adoptan el color del objeto en lugar del color del fondo anterior. |
| **Desplazar borde** | desplaza el borde hacia dentro (−) o hacia fuera (+), en píxeles; contra los halos claros u oscuros |
| **Borde suave** | suaviza el borde |
| **Dureza del borde** | endurece las transiciones semitransparentes |

### Resultado

- **Recorte**: la imagen se sustituye por el motivo recortado.
- **Recorte e imagen original**: el motivo se coloca como copia en la misma posición sobre el original sin cambios.

### Deshacer

En el asistente, `Ctrl+Z` deshace el último paso y `Ctrl+Y` lo rehace (también con los botones situados debajo de la imagen). **Restablecer** borra todas las marcas. Después de **OK**, todo el recorte es un único paso de deshacer en el documento.
