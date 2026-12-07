# Efectos

Los efectos cambian el aspecto de los objetos sin destruir los objetos en sí: mezclas, siluetas, sombras, extrusiones, envolturas, transparencia, lentes y mucho más. La mayoría de los efectos siguen siendo ajustables hasta que los separa o los convierte. Este capítulo describe todos los efectos, SuperClip, los símbolos y clones, y los códigos QR.

## Vista general

Puede acceder a los efectos desde el menú **Efectos** y desde el menú desplegable de las herramientas interactivas en la caja de herramientas (consulte [Herramientas](03-werkzeuge.md#tool-effects)). La barra de propiedades muestra los ajustes de cada efecto.

| Efecto | Menú / herramienta | Atajo de teclado |
|---|---|---|
| Mezcla | **Efectos > Mezcla** | |
| Mezcla a lo largo de un trayecto | **Efectos > Mezcla a lo largo de un trayecto …** | |
| Silueta | **Efectos > Silueta** | `Ctrl+F9` |
| Envoltura | **Efectos > Envoltura** | `Ctrl+F7` |
| Extrusión | **Efectos > Extrusión** | |
| Distorsión | **Efectos > Distorsión** | |
| Bisel | **Efectos > Bisel …** | |
| Lente | **Efectos > Lente …** | `Alt+F3` |
| Perspectiva | **Efectos > Añadir perspectiva** | |
| Transparencia | **Efectos > Transparencia …** | |
| Desenfoque | **Efectos > Desenfoque …** | |
| Sombra, sombra interior | Herramienta **Sombra** | |
| Sombra de bloque | Herramienta **Sombra de bloque** | |

Para todos los efectos:

- **Efectos > Borrar efecto** elimina los efectos de los objetos seleccionados.
- **Efectos > Copiar efecto > Efectos de …** y **Efectos > Clonar efecto > Efectos de …**: seleccione los objetos de destino, elija el comando y haga clic en el objeto cuyos efectos desea aplicar.
- **Efectos > Clonar efecto > Vinculado a …** aplica los efectos de la misma manera, pero los mantiene vinculados: si más adelante cambia los efectos del origen, también cambian los efectos de los destinos. **Desvincular** termina este vínculo; los efectos se quedan como están.
- **Organizar > Separar** (`Ctrl+K`) separa mezclas, siluetas, extrusiones y sombras de bloque en objetos individuales normales.

## Mezcla

Una mezcla crea una serie de pasos intermedios entre dos objetos que transforman gradualmente la forma y el color de uno en el otro.

1. Dibuje dos objetos, p. ej. dos estrellas de colores diferentes.
2. Elija **Efectos > Mezcla** (o la herramienta **Mezcla**).
3. Arrastre desde el primer objeto hasta el segundo.

Cuando la mezcla está seleccionada, la barra de propiedades muestra:

| Campo | Efecto |
|---|---|
| **Pasos de mezcla** | número de pasos intermedios (de 1 a 999, valor predeterminado 20) |
| **Dirección de mezcla (rotación)** | gira además los pasos intermedios, en grados |
| **Nuevo trayecto: unir la mezcla a un trayecto** | consulte más abajo |
| **Invertir el orden (final debajo)** | lleva el objeto final al fondo |

Si después cambia uno de los dos objetos finales (forma, color, posición), la mezcla se adapta.

<!-- Imagen: mezcla entre dos estrellas -->

### Mezcla a lo largo de un trayecto

1. Seleccione la mezcla y un trayecto (p. ej. una curva o un círculo) y elija **Efectos > Mezcla a lo largo de un trayecto …**.
2. Si solo está seleccionada la mezcla, haga clic en el trayecto después de elegir el comando.

Cuando la mezcla está unida a un trayecto, la barra de propiedades añade:

- **Separar del trayecto**
- **Mezcla a lo largo de todo el trayecto**: distribuye los pasos a lo largo de toda la longitud del trayecto.
- **Girar todos los objetos (según el trayecto)**: orienta cada paso según la dirección del trayecto.

[Vídeo: Muelle helicoidal a partir de dos círculos: mezcla a lo largo de un trayecto](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Silueta

El efecto Silueta crea copias del contorno desplazadas de forma uniforme hacia dentro o hacia fuera, como las curvas de nivel de un mapa.

1. Elija **Efectos > Silueta** (`Ctrl+F9`).
2. Arrastre sobre el objeto: alejándose del centro para ir hacia fuera, hacia el centro para ir hacia dentro. La longitud del arrastre determina el desplazamiento.

Ajustes en la barra de propiedades:

| Campo | Efecto |
|---|---|
| **Hacia el centro**, **Silueta interior**, **Silueta exterior** | dirección; **Hacia el centro** rellena el objeto hasta el centro |
| **Pasos de silueta** | número de líneas |
| **Desplazamiento de silueta** | distancia entre las líneas |
| **Color de relleno**, **Color de contorno** | color del último paso; los pasos intermedios pasan del color del objeto a este color |
| **Borrar silueta** | elimina el efecto |

[Vídeo: Diseñar un folleto escolar: degradado radial, mezcla, soldar, SuperClip, silueta](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distorsión

La herramienta **Distorsión** (**Efectos > Distorsión**) deforma el contorno de un objeto. Arrastre alejándose del objeto; la longitud del arrastre determina la intensidad. En el proceso, el objeto se convierte en una curva.

Elija el tipo en la barra de propiedades:

- **Empujar y tirar**: empuja los bordes hacia fuera o hacia dentro (formas de flor o de estrella).
- **Cremallera**: añade zigzags al contorno. **Frecuencia de cremallera** establece su número. Además: **Aleatorio** (la amplitud varía), **Suave** (ondas en lugar de zigzags) y **Local** (la amplitud disminuye del centro hacia fuera).
- **Remolino**: retuerce el contorno en espiral alrededor del centro.

## Sombra y sombra interior

La herramienta **Sombra** (en el menú desplegable de las herramientas interactivas) coloca una sombra suave debajo del objeto o dentro del objeto.

1. Elija la herramienta y arrastre sobre el objeto.
   - Arrastre desde el centro: una sombra plana, desplazada en la dirección del arrastre.
   - Arrastre desde el borde inferior o superior: una sombra en perspectiva que parece proyectada sobre el suelo.
2. Arrastre el tirador final para cambiar la sombra. El pequeño control deslizante de la línea establece la opacidad.

Ajustes en la barra de propiedades:

| Campo | Efecto |
|---|---|
| **Valores preestablecidos** | sombras ya preparadas, p. ej. **Plana abajo a la derecha**, **Resplandor (centro)**, **Perspectiva arriba**; para sombras interiores **Borde interior**, **Resplandor interior**, **Interior arriba a la izquierda**, etc. |
| **Tipo de sombra** | **Sombra** (debajo del objeto) o **Sombra interior** (dentro del objeto, a lo largo de los bordes interiores) |
| **Ángulo de sombra**, **Estiramiento de sombra** | inclinación y longitud de una sombra en perspectiva |
| **Desplazamiento horizontal de sombra** / **vertical** | desplazamiento de una sombra plana |
| **Opacidad de sombra** | grado de opacidad de la sombra |
| **Difuminado de sombra** | suavidad con la que se desvanece el borde |
| **Fundido de sombra** | una sombra en perspectiva se vuelve más clara hacia su extremo |
| **Color de sombra** | color de la sombra |
| **Modo de fusión de la sombra** | las nuevas sombras se multiplican con el fondo |
| **Borrar sombra** | elimina la sombra |

<!-- Imagen: rótulo con sombra en perspectiva y círculo con sombra interior -->

[Vídeo: Rótulo con motivo floral y sombra interior: SuperClip en texto](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Sombra de bloque

La herramienta **Sombra de bloque** crea una sombra vectorial sólida sin borde suave, como un bloque empujado hacia el fondo.

1. Elija la herramienta y arrastre desde el objeto en la dirección deseada. Con `Ctrl`, la dirección se ajusta en pasos de 15°.
2. Arrastre el tirador final para cambiar la dirección y la profundidad.

En la barra de propiedades: **Profundidad de la sombra de bloque**, **Dirección de la sombra de bloque**, **Color de la sombra de bloque**, **Expandir sombra de bloque**, **Simplificar: omitir la parte bajo el objeto**, **Eliminar huecos**, **Incluir el contorno del objeto**, **Separar sombra de bloque (Ctrl+K)** y **Borrar sombra de bloque**.

## Envoltura

Una envoltura coloca un marco deformable alrededor del objeto; el objeto se adapta a la forma del marco. El texto sigue siendo editable como texto.

1. Seleccione el objeto y elija **Efectos > Envoltura** (`Ctrl+F7`). Se abre la ventana acoplable **Envoltura**.
2. Haga clic en **Nueva envoltura**: aparece una envoltura rectangular alrededor del objeto.
3. Arrastre los tiradores de la envoltura para deformarla.

En la ventana acoplable y en la barra de propiedades:

- **Elegir un valor preestablecido:** formas ya preparadas como **Arco hacia arriba**, **Arco hacia abajo**, **Abombamiento**, **Cintura**, **Bandera**, **Perspectiva**, **Círculo**, **Rombo**, **Cojín**, **Barril**, **Escudo**, **Corazón** u **Onda**.
- **Envoltura desde objeto …**: utiliza la forma de otro objeto como envoltura; a continuación, haga clic en ese objeto.
- Modos para arrastrar los tiradores: **Modo línea recta**, **Modo arco simple**, **Modo arco doble**, **Modo sin restricciones**.
- **Asignación:** cómo se proyecta el objeto en la envoltura: **Libre**, **Horizontal**, **Original**, **Masilla** o **Vertical**.
- **Añadir sobre la envoltura existente**: una nueva envoltura actúa además de la existente.
- **Borrar envoltura**, **Aplicar**.

Los mismos ajustes están disponibles con la herramienta **Envoltura** en el menú desplegable de las herramientas interactivas.

<!-- Imagen: rótulo en la envoltura «Arco hacia arriba» con tiradores -->

[Vídeo: Doblar texto en una forma: envoltura desde objeto, degradado dorado y doble silueta](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusión

Una extrusión prolonga el objeto en profundidad para que parezca tridimensional.

1. Elija **Efectos > Extrusión** (o la herramienta **Extrusión**).
2. Arrastre alejándose del objeto. Las caras laterales se extienden hasta el puntero del ratón.
3. A continuación, arrastre el tirador del punto de fuga para cambiar la dirección y la profundidad.

Ajustes en la barra de propiedades:

| Campo | Efecto |
|---|---|
| **Tipo de extrusión** | **Pequeño detrás (punto de fuga)**: la parte trasera se hace más pequeña; **Paralelo detrás**: la parte trasera conserva el mismo tamaño |
| **Profundidad de extrusión** | profundidad de las caras laterales |
| **Color de extrusión** | color de las caras laterales |
| **Iluminación (sombreado de los lados)** | sombrea las caras laterales más claras o más oscuras según su dirección |
| **Borrar extrusión** | elimina el efecto |

### Girar la extrusión en el espacio

En **Rotar extrusión** encontrará una esfera: arrástrela para girar libremente la extrusión en el espacio; con `Shift`, gira alrededor del eje de visión. Introduzca valores exactos en los campos:

- **X:** rotación alrededor del eje horizontal (inclinar)
- **Y:** rotación alrededor del eje vertical (girar lateralmente)
- **Z:** rotación en el plano

**Restablecer rotación** pone todos los ángulos a 0.

<!-- Imagen: letra extruida girada en el espacio, con la esfera de rotación en la barra de propiedades -->

## Perspectiva

**Efectos > Añadir perspectiva** coloca un cuadrilátero con cuatro tiradores de esquina sobre el objeto seleccionado. Arrastre las esquinas para distorsionar el objeto en perspectiva, p. ej. para que parezca apoyado sobre una superficie inclinada. En el proceso, el objeto se convierte en curvas. `Esc` termina la herramienta.

[Vídeo: Rótulo 3D estriado hecho de líneas: perspectiva, distorsión, mezcla](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparencia

**Efectos > Transparencia …** selecciona la herramienta **Transparencia**. Arrastre sobre el objeto para crear un degradado de transparencia. Elija el tipo en la barra de propiedades:

- **Ninguna**, **Uniforme**, **Lineal**, **Radial**, **Cónico** o **Patrón**
- **Inicio:** y **Final:** transparencia al inicio y al final del degradado (en **Uniforme**, solo **Inicio:**)
- **Modo de fusión**: consulte más abajo
- en **Patrón**: **Elegir patrón de transparencia …**

Cuando hace clic en un nodo del degradado, una pequeña ventana junto a él muestra la transparencia de ese nodo.

También puede establecer una transparencia simple y uniforme en la ventana acoplable [Propiedades de objeto](05-fuellung-kontur.md#docker-properties).

## Desenfoque

**Efectos > Desenfoque …** selecciona la herramienta **Desenfoque**. Funciona como la herramienta Transparencia: de forma uniforme o como un degradado arrastrado sobre el objeto. El desenfoque actúa sobre cualquier objeto, incluidos grupos, texto e imágenes; los trayectos siguen siendo nítidos y editables.

## Modos de fusión

El modo de fusión determina cómo se combina un objeto con todo lo que hay debajo. Se establece en la barra de propiedades de la herramienta Transparencia o en la ventana acoplable **Propiedades de objeto**, en **Modo de fusión:**.

Entre las opciones se encuentran **Normal**, **Multiplicar**, **Trama**, **Superponer**, **Luz suave**, **Luz fuerte**, **Sobreexponer color**, **Subexponer color**, **Sumar**, **Restar**, **Diferencia**, **Exclusión**, **Si más claro**, **Si más oscuro**, **Tono**, **Saturación**, **Color**, **Luminosidad** e **Invertir**.

> **Consejo:** **Multiplicar** tiñe una foto sin aclarar las zonas oscuras, por ejemplo con un rectángulo rojo sobre una imagen en blanco y negro.

[Vídeo: Foto con marco deshilachado y tinte rojo: efecto de marco y multiplicar](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lente {#docker-lens}

Una lente cambia el aspecto de todo lo que hay debajo: el objeto lente actúa como un filtro o una lupa.

1. Dibuje una forma sobre los objetos, p. ej. un círculo, y selecciónela.
2. Elija **Efectos > Lente …** (`Alt+F3`). Se abre la ventana acoplable **Lente**.
3. En **Tipo:**, elija la lente, establezca los valores y haga clic en **Aplicar**.

| Tipo | Efecto |
|---|---|
| **Aclarar** | aclara (u oscurece) |
| **Añadir color** | añade un color |
| **Límite de color** | deja pasar un solo color |
| **Mapa de colores personalizado** | asigna la luminosidad a un rango entre dos colores (**De:** / **A:**) |
| **Ojo de pez** | abomba la imagen bajo la lente (**Tasa:**) |
| **Mapa de calor** | colores falsos como los de una cámara térmica (**Rotación de paleta:**) |
| **Invertir** | invierte los colores |
| **Ampliar** | lupa (**Cantidad:**) |
| **Escala de grises teñida** | escala de grises en un color |
| **Transparencia** | hace la lente translúcida |
| **Estructura alámbrica** | muestra los objetos subyacentes solo como contornos con su propio color de contorno y de relleno |
| **Efecto de mapa de bits** | aplica un efecto de mapa de bits (**Efecto:**) a la zona bajo la lente |

Más ajustes:

- **Inmovilizada**: lo que la lente muestra en ese momento se convierte en objetos independientes que puede mover.
- **Punto de vista**: la lente muestra lo que hay alrededor de este punto (**X:**, **Y:**) en lugar de lo que hay directamente debajo.

<!-- Imagen: círculo como lupa sobre un mapa, ventana acoplable Lente -->

## Bisel

**Efectos > Bisel …** da a la superficie seleccionada un borde iluminado en relieve.

| Campo | Efecto |
|---|---|
| **Estilo:** | **Ninguno**, **Borde suave** o **Relieve** |
| **Desplazamiento:** | **Hasta el centro** o una **Distancia:** fija en mm desde el borde |
| **Intensidad:** | intensidad de la luz y la sombra |
| **Dirección de la luz:** | dirección de la que procede la luz (de 0 a 360°) |
| **Elevación de la luz:** | altura de la luz (de 1 a 89°) |

## SuperClip

Con SuperClip, coloca fotos, patrones o gráficos dentro de un marco: en una forma, en un círculo o incluso en un texto. Solo es visible lo que queda dentro del marco; el contenido sigue pudiéndose mover y sustituir.

**Colocar contenido dentro de un marco:**

1. Seleccione el contenido, p. ej. una foto.
2. Elija **Efectos > SuperClip > Colocar dentro de marco …**.
3. Haga clic en el marco.

Más rápido arrastrando: arrastre el contenido sobre el marco con la herramienta Selección y pulse `W` antes de soltar; el contenido entra en el marco (se añade al contenido existente). Con `R` en lugar de `W`, sustituye el contenido existente.

**Más comandos en el menú Efectos > SuperClip:**

| Comando | Efecto |
|---|---|
| **Extraer contenido** | vuelve a sacar el contenido del marco |
| **Editar SuperClip** | selecciona el contenido para que pueda moverlo, escalarlo o cambiarlo |
| **Finalizar edición** | vuelve al marco |
| **Crear marco SuperClip vacío** | convierte el objeto seleccionado en un marco vacío para contenido que añadirá más adelante |
| **Bloquear contenido en SuperClip** | el contenido se mueve junto con el marco |
| **Mostrar el exterior (recortar la forma)** | muestra el contenido solo fuera del marco: la forma del marco se convierte en un hueco |
| **Ocultar marco (solo máscara)** | el marco en sí no se muestra y solo actúa como máscara |
| **Centrar contenido**, **Ajustar contenido proporcionalmente**, **Rellenar marco proporcionalmente**, **Estirar contenido al marco** | ajusta el contenido al marco |

Cuando hay un SuperClip seleccionado, aparece sobre el dibujo una pequeña barra con **Editar SuperClip**, **Seleccionar contenido de SuperClip**, **Extraer contenido**, **Bloquear contenido (se mueve con el marco)** y **Ajustar contenido**. Al editar, termine con **Listo** o `Esc`.

### Imágenes como máscaras

Una imagen también puede ser el marco. Si está recortada (consulte [Asistente de recorte](08-bitmaps.md)), no recorta el
rectángulo de la imagen, sino el motivo: donde la imagen es opaca se ve el contenido, donde es transparente no.
Así puede rellenar, por ejemplo, la silueta de una persona con un patrón o con una segunda foto.

**Mostrar el exterior (recortar la forma)** invierte esto: el contenido recibe un hueco con la forma del motivo, como un
rótulo con la silueta recortada. **Ocultar marco** deja de mostrar la imagen en sí; entonces solo actúa como máscara.
También puede cambiar ambas opciones en la barra del SuperClip. Todo sigue siendo no destructivo: **Extraer contenido**
recupera los originales.

La forma más rápida son los comandos de forma (capítulo [Objetos](04-objekte.md)): **Recortar** con una imagen recortada
como herramienta recorta su motivo del objeto de destino; **Intersección** conserva solo la parte del objeto de destino
que queda dentro del motivo. También funciona al revés: una foto puede recortarse con una forma vectorial sin
convertirla en curva.

<!-- Imagen: foto dentro de un rótulo como SuperClip, con la barra de SuperClip -->

[Vídeo: Diseñar un folleto inmobiliario completo: marcos de fotos, SuperClip y tipografía](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Ajustes {#docker-adjustments}

La ventana acoplable **Ajustes** (**Ventana > Ventanas acoplables > Ajustes**) corrige imágenes directamente con controles deslizantes, sin cuadro de diálogo. Actúa sobre el objeto seleccionado: tanto imágenes como objetos vectoriales, texto y grupos. Los ajustes se añaden a la pila de efectos como efectos en vivo: el objeto en sí no cambia y los valores pueden modificarse en cualquier momento.

| Sección | Controles deslizantes |
|---|---|
| **Balance de blancos** | Temperatura (más frío–más cálido), Matiz (verde–magenta) |
| **Luz** | Brillo, Contraste, Iluminaciones, Sombras, Medios tonos |
| **Color** | Tono, Saturación, Luminosidad |
| **Balance de color** | Cian–Rojo, Magenta–Verde, Amarillo–Azul |

- Haga clic en un título para expandir o contraer una sección.
- La **casilla de verificación** de la derecha desactiva una sección y la vuelve a activar; resulta práctico para compararla con el original.
- La flecha **Restablecer** pone una sección a cero; **Restablecer todo**, en la parte inferior, lo restablece todo.
- **Predefinidos**, en la parte superior, establece varios controles deslizantes a la vez (por ejemplo *Más cálido*, *Aclarar sombras*, *Colores vivos*, *Blanco y negro*). Con **+** guarda los ajustes actuales como predefinido propio.
- **Aplicar** convierte el objeto con todos sus efectos en una imagen; después ya no se pueden cambiar los ajustes.

Al soltar un control deslizante se crea un paso de deshacer. Las secciones también aparecen en la ventana acoplable **Efectos**, donde se pueden reordenar.

## Efectos de mapa de bits en objetos vectoriales {#docker-effects}

Los filtros del menú **Mapas de bits** (desenfoque, efectos artísticos, marcos, etc.) también actúan sobre objetos vectoriales y texto. En ellos no cambian los objetos, sino que se añaden como **efecto en vivo**: el objeto sigue siendo editable y el efecto se vuelve a calcular con cada cambio. En una imagen, en cambio, los filtros cambian los píxeles. El capítulo [Mapas de bits](08-bitmaps.md#dlg-bitmap-effects) describe cada uno de los filtros.

La ventana acoplable **Efectos** (**Ventana > Ventanas acoplables > Efectos**) enumera los efectos en vivo del objeto seleccionado, de arriba abajo en el orden en que se aplican.

| Control | Efecto |
|---|---|
| Marca de verificación (ojo) | activar o desactivar el efecto |
| Doble clic en un efecto, **Editar …** | abrir los ajustes del efecto |
| **Subir (aplicar antes)** / **Bajar (aplicar después)** | cambiar el orden |
| **Eliminar efecto** | quitar el efecto |
| **Aplicar efectos** | convierte el objeto junto con sus efectos en un mapa de bits |

<!-- Imagen: ventana acoplable Efectos con dos efectos en vivo en un texto -->

[Vídeo: Efectos de mapa de bits de un vistazo: 8 efectos en una foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Efectos de trazado {#docker-path-effects}

Los efectos de trazado cambian la forma de un objeto sin destruirla: usted sigue editando la forma original (por ejemplo con la herramienta Forma), mientras que lo que se dibuja y se exporta es el resultado. La ventana acoplable **Efectos de trazado** (**Ventana > Ventanas acoplables > Efectos de trazado**) enumera los efectos del objeto seleccionado; se aplican en orden.

| Efecto | Efecto sobre la forma |
|---|---|
| **Rugosidad** | desplaza la línea de forma aleatoria transversalmente a su dirección: **Espaciado:** entre los puntos, **Intensidad:** del desplazamiento, **Semilla:** para obtener otro patrón, **Suave** para transiciones redondeadas en lugar de dentadas |
| **Redondear esquinas** | redondea todas las esquinas agudas con el **Radio:** |
| **Curvar** | curva la forma a lo largo de un arco; **Curvatura:** en % de un semicírculo, los valores negativos curvan hacia abajo |
| **Patrón a lo largo del trazado** | repite una forma a lo largo de la línea (**Repetir**) o la estira una vez a lo largo de toda la longitud; **Espaciado:** entre las repeticiones, **Anchura:** transversal a la línea |
| **Simetría de espejo** | añade la imagen reflejada respecto a un eje que pasa por **Centro X:** / **Centro Y:** con el ángulo **Eje:** |
| **Simetría rotacional** | añade **Cantidad:** copias giradas alrededor del centro |

Elija el efecto en la lista de la parte superior y haga clic en **Añadir**. Para **Patrón a lo largo del trazado**, seleccione juntas la línea y la forma del patrón; el objeto seleccionado que está más arriba se convierte en el patrón. La casilla situada delante de un efecto lo desactiva y lo activa, **Subir** / **Bajar** cambian el orden y **Quitar** lo elimina. **Organizar > Convertir en curvas** convierte el resultado en una curva fija.

### Dibujo simétrico

Con **Dibujar formas nuevas de forma simétrica**, todas las curvas, rectángulos, elipses y polígonos que dibuje a partir de ese momento reciben automáticamente un efecto de simetría: **Reflejar** respecto a un eje (ángulo **Eje:**) o **Girar** con **Cantidad:** copias. Establezca el centro con **Centro de la página**, **Centro de la selección** o mediante valores numéricos. Mientras el modo está activado, el área de dibujo muestra el eje o los radios como una línea discontinua naranja.

### Dibujo en perspectiva

En el área **Dibujo en perspectiva**, active **Dibujar formas nuevas sobre el plano** y elija el **Plano:** **Suelo**, **Pared izquierda**, **Pared derecha** o **De la selección**. Para este último, seleccione primero un cuadrilátero, por ejemplo una curva con cuatro nodos, y haga clic en **Usar el cuadrilátero seleccionado**. El plano aparece como una cuadrícula azul.

Todo lo que dibuje ahora con las herramientas Rectángulo, Elipse, Polígono o de curva queda sobre el plano: un rectángulo se convierte en un trapecio en la cuadrícula y un círculo en una elipse en perspectiva. Las esquinas que arrastre se quedan donde las haya arrastrado. Las formas conservan el efecto de trazado **Perspectiva** y siguen siendo editables en plano; junto con el dibujo simétrico, las copias se crean sobre el plano.

## Símbolos y clones {#docker-symbols}

Los símbolos y los clones son referencias a un original: cuando cambia el original, todas las referencias cambian con él. Esto ahorra trabajo con logotipos, iconos o elementos decorativos que aparecen varias veces.

### Clones

1. Seleccione un objeto.
2. Elija **Edición > Clonar**.

Puede mover, escalar y girar el clon. Toma su forma, su color y sus efectos del original.

### Clones en mosaico {#dlg-tiled-clones}

**Edición > Clones en mosaico …** crea un patrón de filas y columnas a partir de un objeto seleccionado. La vista previa muestra el resultado inmediatamente.

| Ajuste | Efecto |
|---|---|
| **Filas:** / **Columnas:** | tamaño de la cuadrícula; el original forma el mosaico superior izquierdo |
| **Simetría:** | **Desplazar**, **Reflejar columnas**, **Reflejar columnas y filas**, **Girar 180° alternando** o **Girar 90° (roseta de 4)** |
| **Separación horizontal:** / **Separación vertical:** | separación entre los mosaicos en % del tamaño del objeto (negativa: superpuestos) |
| **Desplazamiento por fila:** | desplaza cada fila un % de la anchura, por ejemplo 50 % para un aparejo de ladrillos |
| **Girar:** / **Escalar:** | rotación en grados y cambio de tamaño en % que aumenta de columna en columna (campo izquierdo) o de fila en fila (campo derecho) |
| **Clones vinculados (siguen al original)** | los mosaicos son clones: si cambia el original, cambia todo el patrón. Sin esta opción se crean copias independientes |
| **Tono (solo copias):** | en las copias, gira el tono del relleno y del contorno por columna o por fila el ángulo indicado |

Los mosaicos se colocan en un grupo «Clones en mosaico» junto al original.

### Símbolos

1. Seleccione uno o varios objetos.
2. Elija **Edición > Símbolo > Nuevo símbolo …** e introduzca un nombre.

Los objetos se convierten en la definición del símbolo; en su lugar aparece una instancia del símbolo.

La ventana acoplable **Administrador de símbolos** (**Edición > Símbolo > Administrador de símbolos**, `Ctrl+F3`) enumera todos los símbolos del documento con el número de sus instancias:

- **Insertar** (o doble clic): coloca una instancia en el centro de la página actual.
- **Cambiar nombre …**: da un nuevo nombre al símbolo.
- **Eliminar**: elimina el símbolo. Esto solo es posible cuando ya no se utiliza ninguna instancia.

### Volver a objetos normales

**Edición > Símbolo > Convertir de nuevo en objetos** convierte los clones o las instancias de símbolo seleccionados en objetos independientes que ya no siguen al original.

## Código QR {#dlg-qrcode}

**Edición > Insertar código QR …** crea un código QR como objeto vectorial. Sigue siendo editable: cuando hay un código QR seleccionado, **Editar código QR …** en la barra de propiedades abre el mismo cuadro de diálogo.

1. En **Contenido:**, elija el tipo: **Texto**, **Sitio web**, **Correo electrónico**, **Teléfono**, **SMS**, **Wi-Fi** o **Tarjeta de visita**.
2. Rellene los campos, p. ej. la dirección web o, para Wi-Fi, **Nombre de la red:**, **Contraseña:** y **Cifrado:**.
3. Establezca el aspecto en **Apariencia** y haga clic en **OK**.

| Ajuste | Efecto |
|---|---|
| **Corrección de errores:** | **L – 7 %**, **M – 15 %**, **Q – 25 %** o **H – 30 %**. Una corrección de errores más alta permite leer el código aunque esté sucio o tenga un logotipo en el centro, pero necesita más módulos |
| **Módulos:** | **Cuadrados** o **Puntos** |
| **Zona de silencio:** | margen en blanco alrededor del código, en módulos; la norma exige 4 |
| **Color:** | color de los módulos |
| **Fondo:** | casilla de verificación y color para un fondo |
| **Tamaño:** | longitud del lado en mm (solo al insertar) |

Debajo de la vista previa, el cuadro de diálogo muestra la versión, el número de módulos y la cantidad de datos. Si los módulos son demasiado pequeños para la impresión, le avisa.

> **Consejo:** Pruebe siempre un código QR con un teléfono móvil antes de imprimirlo.

[Vídeo: Folleto de empresa con mosaico de fotos y código QR: rectángulos girados, SuperClip, modo de fusión](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Código de barras {#barcode}

**Edición > Insertar código de barras** coloca un código de barras en el centro de la página. Sigue siendo un objeto editable: en la barra de propiedades, elija el tipo (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** o **ITF (2 de 5 intercalado)**), introduzca el contenido y active o desactive el texto legible bajo las barras.

- Para EAN y UPC basta con el número sin el dígito de control; TANGENTA lo añade. Si el dígito de control es incorrecto, se indica, y el código se muestra entonces como un marco vacío.
- Code 128 admite letras, cifras y signos de puntuación (sin diéresis); los contenidos formados solo por cifras con una longitud par se codifican de forma especialmente compacta.
- Las barras usan el color de relleno del objeto. Al escalar cambian la anchura y la altura de los módulos; para la impresión, la anchura de módulo de EAN no debería ser inferior a 0.26 mm (tamaño estándar 0.33 mm).

## Fotomosaico y puntillismo

**Efectos > Fotomosaico …** reconstruye una imagen seleccionada a partir de las imágenes de una carpeta, y **Efectos > Puntillismo …** la reconstruye como una cuadrícula vectorial de círculos, cuadrados o una segunda forma seleccionada. Los efectos de **Efectos > Ajustar** y **Efectos > Corrección** actúan sobre imágenes. El capítulo [Mapas de bits](08-bitmaps.md) describe ambos.
