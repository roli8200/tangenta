# Efectos

Los efectos cambian el aspecto de los objetos sin destruir los objetos en sí: mezclas, siluetas, sombras, extrusiones, envolturas, transparencia, lentes y mucho más. La mayoría de los efectos siguen siendo ajustables hasta que los separa o los convierte. Este capítulo describe todos los efectos, SuperClip, los símbolos y clones, así como los códigos QR, los códigos de barras y la factura QR suiza.

## Vista general

Puede acceder a los efectos desde el menú **Efectos** y desde el menú desplegable de las herramientas interactivas en la caja de herramientas (consulte [Herramientas](03-werkzeuge.md#tool-effects)). La barra de propiedades muestra los ajustes de cada efecto.

| Efecto | Menú / herramienta | Atajo de teclado |
|---|---|---|
| Mezcla | **Efectos > Mezcla** | |
| Mezcla a lo largo de un trayecto | **Efectos > Mezcla a lo largo de un trayecto …** | |
| Silueta | **Efectos > Silueta** | `Ctrl+F9` |
| Envoltura | **Efectos > Envoltura** | `Ctrl+F7` |
| Extrusión | **Efectos > Extrusión** | |
| 3D real | **Efectos > 3D > Convertir a 3D** | `Ctrl+Alt+3` |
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

## Envoltura {#docker-envelope}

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

## 3D real {#docker-3d}

El 3D real convierte objetos vectoriales en cuerpos en el espacio que un trazador de rayos (raytracer) calcula con luz, material, sombras y reflejos (en la tarjeta gráfica o, si no, en la CPU).

- **Efectos > 3D > Convertir a 3D** (`Ctrl+Alt+3`) convierte la selección en un objeto 3D; cada objeto (un grupo como un todo) se convierte en un cuerpo de la misma escena. **Convertir a 3D por separado** crea un objeto 3D propio para cada objeto, y **Deshacer 3D** restablece los objetos originales.
- **Insertar cuerpo básico** (esfera, cubo, cilindro, cono, toro, cápsula), **Importar modelo 3D (OBJ, STL)**, **Insertar llama** y **Llamas desde el cuerpo** se encuentran en el mismo menú.
- Con la herramienta **Girar en 3D**, gire la escena y los cuerpos con el ratón y arrastre las luces como soles sobre el círculo.

En la ventana acoplable **3D** se ajusta todo: **Forma** (profundidad, inflar, cuerpo de revolución, bisel, láminas, posición), **Material** (biblioteca, superficie, patrón), **Luz** y **Escena** (cámara, entorno, sombra sobre la página, calidad, impresión y exportación). Cada cambio es un paso de deshacer. Todos los campos se describen en la sección [Ventana acoplable 3D](#docker-3d-settings).

### Ventana acoplable 3D {#docker-3d-settings}

La ventana acoplable se abre con **Efectos > 3D > Ventana acoplable 3D** o **Ventana > Ventanas acoplables > 3D**; tras **Efectos > 3D > Convertir a 3D** (`Ctrl+Alt+3`), **Insertar cuerpo básico**, **Insertar llama** e **Importar modelo 3D (OBJ, STL) …** aparece sola. Muestra los ajustes del objeto 3D seleccionado. Cada cambio actúa de inmediato y es un paso de deshacer propio. En los campos numéricos también puede calcular, p. ej. `120/4`.

**Parte superior de la ventana acoplable**

- Título: el nombre del objeto 3D (si no, «Objeto 3D»). Si no hay ningún objeto 3D seleccionado, aquí aparece «Ningún objeto 3D seleccionado» con un aviso, y las pestañas quedan ocultas.
- **Convertir a 3D**: la selección se convierte en un objeto 3D; cada objeto (un grupo como un todo) pasa a ser un cuerpo de la misma escena. El botón solo aparece si la selección contiene objetos que todavía no son 3D.
- **Por separado**: cada objeto seleccionado se convierte en su propio objeto 3D. Solo aparece si hay varios objetos seleccionados.
- **Deshacer 3D**: vuelve a los objetos a partir de los que se creó el objeto 3D. Si desde entonces se ha movido, girado o escalado, eso se aplica también a los objetos de partida. Solo aparece en objetos 3D convertidos; los cuerpos básicos, las llamas y los modelos no tienen objetos de partida.
- **Cuerpo:** elige a qué cuerpos se aplican los campos que afectan a un cuerpo (pestaña **Forma** sin el grupo **Escena completa**, pestaña **Material**):
    - **Todos los cuerpos** (con un solo cuerpo, la entrada se llama **Objeto completo**)
    - un cuerpo concreto, p. ej. **Cuerpo 2** o **Cuerpo 2: Llama**; los cuerpos combinados llevan el añadido «(soldado)», «(recorta)» o «(intersección)»

    Los campos muestran los valores del cuerpo elegido o del primero; un cambio se aplica a todos los cuerpos elegidos. Los campos que no corresponden al tipo de cuerpo quedan ocultos, igual que los grupos sin ningún campo aplicable.
- Línea de estado abajo del todo: «Renderizando …», luego «Renderizando: … de … muestras» y al final «Renderizado con …: … muestras, … s» con el método de cálculo (p. ej. CPU o Vulkan) y, si lo hay, un mensaje de error.

> **Consejo:** Una llama sobre un objeto 3D (**Insertar llama** con un objeto 3D seleccionado, **Llamas desde el cuerpo**) es un cuerpo propio de la escena. Elíjalo en **Cuerpo:** para que aparezca el grupo **Fuego**.

**Pestaña Forma**

| Campo | Efecto | Rango (valor predeterminado) |
|---|---|---|
| **Grupo «Forma»** | Forma del cuerpo | |
| **Tipo:** | Cómo se convierte el contorno en un cuerpo: **Extruir** lo estira en línea recta hacia el fondo, **Inflar** abomba la superficie hacia delante, **Cuerpo de revolución** gira el contorno alrededor de un eje vertical. Solo en cuerpos creados a partir de objetos vectoriales. | Extruir, Inflar, Cuerpo de revolución (Extruir) |
| **Cuerpo básico:** | Forma del cuerpo básico. Solo en cuerpos básicos. | Esfera, Cubo, Cilindro, Cono, Toro, Cápsula (tal como se insertó) |
| **Profundidad:** | Extruir: profundidad del cuerpo. Inflar: altura de la curvatura. Llamas desde un cuerpo: profundidad de la superficie de la que salen las llamas. | 0,1 a 2000 mm (al convertir, el 20 % del lado menor de la selección, de 1 a 40 mm) |
| **Alcance de la curvatura hacia dentro:** | Solo con Inflar: hasta dónde llega la curvatura desde el borde hacia dentro, en % de la forma. | 1 a 100 % (100 %) |
| **Curvado por delante y por detrás** | Solo con Inflar: también se abomba la parte trasera. | activado/desactivado (desactivado) |
| **Eje de rotación:** | Solo con Cuerpo de revolución: posición del eje a lo ancho del contorno, 0 % = borde izquierdo, 100 % = borde derecho. | 0 a 100 % (0 %) |
| **Anchura:** | Solo en cuerpos básicos: anchura; en la esfera, el cilindro, el cono y la cápsula, el diámetro; en el toro, el diámetro exterior. | 0,1 a 5000 mm (40 mm) |
| **Altura:** | Cuerpos básicos excepto esfera y toro: altura. | 0,1 a 5000 mm (40 mm) |
| **Profundidad:** | Solo en el cubo y el toro: en el cubo, la profundidad; en el toro, el grosor del tubo. | 0,1 a 5000 mm (cubo 40 mm, toro 12 mm) |
| **Redondear bordes:** | Solo en el cubo y el cilindro: radio de los bordes redondeados; actúa como máximo hasta la mitad de la dimensión más pequeña. | 0 a 1000 mm (0 mm) |
| **Radio superior:** | Solo en el cono: radio superior en % del radio de la base; 0 % = en punta, 100 % = tan ancho como abajo. | 0 a 100 % (0 %) |
| **Escala:** | Solo en modelos 3D (OBJ, STL): tamaño del modelo. | 1 a 10000 % (100 %) |
| **Grupo «Fuego»** | Solo en llamas. Las partículas ascienden desde la fuente, se arremolinan, se enfrían y se convierten en humo. | |
| **Altura de las llamas:** | Hasta esta altura suben las llamas. | 0,5 a 5000 mm (cuatro veces la anchura de la fuente; insertada sola, 24 mm; llamas desde el cuerpo: el 70 % de la altura del contorno) |
| **Anchura de la fuente:** | Diámetro del disco horizontal del que salen las llamas (como una mecha). Solo en llamas insertadas, no en llamas desde un cuerpo. | 0,1 a 5000 mm (insertada sola, 6 mm; sobre un objeto 3D, el 30 % de la dimensión más estrecha (anchura o profundidad) del cuerpo más alto, de 1 a 60 mm) |
| **Turbulencia:** | Cuánto se arremolinan las llamas. | 0 a 100 % (30 %; llamas desde el cuerpo, 45 %) |
| **Temperatura:** | Temperatura en la parte más caliente; de ella sale el color. Más caliente = más claro y más blanco. Valores orientativos: brasas 1000 K, fuego de leña 1400 K, vela 1900 K, llama de gas 2200 K. | 800 a 12000 K (1900 K; llamas desde el cuerpo, 1500 K) |
| **Brillo:** | Luminosidad de las llamas. | 0 a 1000 % (100 %) |
| **Humo:** | Humo sobre las llamas. | 0 a 100 % (0 %) |
| **Valor aleatorio:** | Otro valor da otra llama. | 1 a 99999 (1) |
| **Grupo «Combinación»** | Solo si en **Cuerpo:** está elegido un cuerpo concreto a partir del segundo; no en modelos ni llamas. **Organizar > Dar forma** (Soldar, Recortar, Intersección) crea estas combinaciones cuando se aplica a objetos 3D. | |
| **Con los cuerpos anteriores:** | Cómo actúa el cuerpo sobre lo que forman los cuerpos anteriores desde el último cuerpo independiente: **Independiente** (está por sí solo), **Soldado** (se funde con ellos), **Recorta** (recorta su forma de ellos), **Intersección** (solo queda lo común). Al recortar y en la intersección, el cuerpo es una herramienta y él mismo es invisible. | Independiente, Soldado, Recorta, Intersección (Independiente) |
| **Transición suave:** | Transición suave entre los cuerpos combinados a lo largo de esta anchura; 0 = borde nítido. No con **Independiente**. | 0 a 1000 mm (0 mm) |
| **Grupo «Cortar en láminas»** | No en modelos ni llamas. | |
| **Láminas:** | Corta el cuerpo en este número de láminas horizontales. | 1 a 64 (1 = **ninguna**) |
| **Junta:** | Separación entre las láminas. A partir de 2 láminas. | 0 a 1000 mm (2 mm) |
| **Giro por lámina:** | Cada lámina está girada esta cantidad más alrededor de la vertical. A partir de 2 láminas. | −180 a 180° (0°) |
| **Colores:** | **Todas iguales**, **Arcoíris** (a partir del color base) o **Más oscuras hacia abajo**. A partir de 2 láminas. | Todas iguales, Arcoíris, Más oscuras hacia abajo (Todas iguales) |
| **Grupo «Bisel»** | Solo con el tipo **Extruir**. | |
| **Bisel:** | Forma del borde delantero. | Ninguno, Plano, Redondo, Cóncavo (Ninguno) |
| **Anchura:** | Hasta dónde entra el bisel en la superficie. No con **Ninguno**. | 0 a 500 mm (1 mm) |
| **Profundidad:** | Hasta dónde llega el bisel en profundidad. No con **Ninguno**. | 0 a 500 mm (1 mm) |
| **Biselar igual por detrás** | También el borde trasero recibe el mismo bisel. No con **Ninguno**. | activado/desactivado (desactivado) |
| **Grupo «Posición del cuerpo»** | Se aplica a los cuerpos elegidos en **Cuerpo:**. | |
| **Rotación x:** | Gira el cuerpo alrededor de su propio centro; los valores positivos inclinan el borde superior hacia atrás. | −360 a 360° (0°) |
| **Rotación y:** | Los valores positivos giran el lado derecho hacia atrás. | −360 a 360° (0°) |
| **Rotación z:** | Gira en el plano; los valores positivos, en el sentido de las agujas del reloj. | −360 a 360° (0°) |
| **Desplazamiento x:** | Desplaza el cuerpo; positivo = hacia la derecha. | −10000 a 10000 mm (0 mm) |
| **Desplazamiento y:** | Positivo = hacia abajo, como en la página. | −10000 a 10000 mm (0 mm) |
| **Desplazamiento z:** | Positivo = hacia la cámara. | −10000 a 10000 mm (0 mm) |
| **Proyecta sombra** | El cuerpo proyecta sombra. | activado/desactivado (activado) |
| **Recibe sombra** | Sobre el cuerpo aparecen sombras. | activado/desactivado (activado) |
| **Grupo «Escena completa»** | Se aplica siempre a todo el objeto 3D. | |
| **Rotación x:** | Gira toda la escena alrededor de su centro, con las direcciones de arriba. | −360 a 360° (0°; cuerpos básicos excepto la esfera, −20°) |
| **Rotación y:** | como arriba | −360 a 360° (0°; cuerpos básicos excepto la esfera, 30°) |
| **Rotación z:** | como arriba | −360 a 360° (0°) |
| **Los cuerpos proyectan sombras unos sobre otros** | Los cuerpos se sombrean entre sí. Solo con varios cuerpos. | activado/desactivado (activado) |

Debajo de la pestaña aparece el aviso: con la herramienta **Girar en 3D** (**Efectos > 3D > Girar en 3D**) gira la escena y los cuerpos directamente con el ratón.

**Pestaña Material**

Los campos se aplican a las partes de los cuerpos elegidos en **Cuerpo:** y **Parte:**. Una parte tiene forma y material propios: en un grupo, cada objeto es una parte; en un texto, cada color; en los modelos 3D, cada grupo de materiales.

| Campo | Efecto | Rango (valor predeterminado) |
|---|---|---|
| **Parte:** | **Todas las partes** o una parte concreta (**Parte 1**, **Parte 2** … o su nombre). Solo se puede elegir si en **Cuerpo:** está elegido un cuerpo concreto con varias partes. | (Todas las partes) |
| **Grupo «Biblioteca»** | Materiales listos: calculados (nítidos a cualquier tamaño, vista previa como esfera calculada) y materiales fotográficos. | |
| Categoría (lista desplegable) | Muestra solo una categoría, p. ej. Madera, Piedra, Pared, Suelo, Metal, Tela y cuero, Plástico y pintura, Naturaleza, Otros. | **Todos** y las categorías existentes (Todos) |
| Campo de búsqueda **Buscar** | Filtra por nombre, identificador y origen; si hay varias palabras, deben aparecer todas. | (vacío) |
| Lista | Un clic aplica el material a las partes elegidas y sustituye todo su material. El tamaño del patrón se rige por el cuerpo: en los materiales fotográficos, el 60 % de su dimensión mayor (de 5 a 2000 mm); los patrones calculados, en proporción. Menú contextual: **Aplicar**, **Quitar de la biblioteca** (solo los descargados), origen. La información sobre herramientas indica el origen y la licencia. | |
| **Más materiales …** | Abre el cuadro de diálogo **Descargar materiales** (ambientCG, Poly Haven). | |
| Nota de origen | Materiales fotográficos y HDRI de ambientCG y Poly Haven, de uso libre (CC0); los enlaces abren los sitios web. | |
| **Grupo «Superficie»** | | |
| **Color:** | Color base; un clic abre la selección de color. Si da al objeto 3D un color de relleno nuevo, todas las partes reciben ese color. | muestra de color (al convertir, el color de relleno; sin relleno, el color del contorno; imágenes, blanco; cuerpos básicos #c83c28, un rojo) |
| **Color propio para laterales y bisel** | Los laterales y el bisel reciben un color propio; al activarlo, una versión algo más oscura del color. | activado/desactivado (desactivado; imágenes convertidas, activado) |
| **Color lateral:** | Color de los laterales y del bisel. Solo si el campo de arriba está activado. | muestra de color (imágenes convertidas #ebebeb, gris claro) |
| **Brillos especulares:** | Intensidad de los puntos de brillo. | 0 a 100 % (60 % al convertir y en cuerpos básicos; imágenes, 30 %) |
| **Rugosidad:** | 0 % = liso; más alto = más mate. En la biblioteca, p. ej., Cromo 2 %, Mármol blanco 6 %, Hormigón 85 %. | 0 a 100 % (20 %) |
| **Metal:** | 100 % = metal; el color es entonces el color del reflejo (cromo, oro, cobre). | 0 a 100 % (0 %) |
| **Reflexión:** | Reflejo nítido en la superficie; en la biblioteca, p. ej., Jade 5 %, Mármol blanco 8 %. | 0 a 100 % (0 %) |
| **Transparencia (vidrio):** | Hace la parte transparente como el vidrio; Vidrio transparente 95 %, Diamante 100 %. | 0 a 100 % (0 %) |
| **Índice de refracción:** | Cuánto refracta la luz el material transparente: agua 1,33, vidrio 1,5, cristal 1,6, diamante 2,42. Solo con **Transparencia** mayor que 0. | 1,00 a 3,00 (1,50) |
| **Translucidez:** | La luz penetra y se dispersa en el interior, como en el mármol, la cera, el jade o la piel; Cera de vela 85 %, Jade 80 %. | 0 a 100 % (0 %) |
| **Penetración de la luz:** | Hasta dónde llega por término medio la luz en el interior. Solo con **Translucidez** mayor que 0. | 0,05 a 500 mm (3 mm) |
| **Emisión:** | La parte emite luz propia. | 0 a 100 % (0 %) |
| **Cepillado (brillo direccional):** | Brillo en estrías como en el metal cepillado; las estrías van en la dirección x del cuerpo. | 0 a 100 % (0 %) |
| **Dispersión del color (fuego):** | Descompone la luz en colores dentro del material transparente, el «fuego» de un diamante; 100 % equivale a una diferencia del índice de refracción entre azul y rojo de 0,1. Diamante 44 %, Cristal 15 %. Solo con **Transparencia** mayor que 0. | 0 a 100 % (0 %) |
| **Grupo «Patrón»** | | |
| **Patrón:** | Imagen o patrón calculado sobre la superficie: Ninguno, Imagen, Cuadros, Rayas, Madera, Mármol, Ruido, Cepillado, Granito, Hormigón, Ladrillos, Azulejos, Hexágonos, Terrazo, Corcho, Cuero, Tejido, Carbono, Martillado, Óxido, Purpurina metálica, Tablones, Chapa estriada, Revoque, Camuflaje, Puntos, Ondas, Nubes, Lava, Escamas, Espiga, Trenzado de mimbre, Chapa perforada, Malaquita. | 34 entradas (Ninguno; imágenes convertidas: Imagen) |
| **Proyección:** | Cómo llega el patrón al cuerpo: **Plana** (en el plano de la página; una imagen convertida queda como antes), **Cubo**, **Cilindro**, **Esfera**, **UV (modelo)** (coordenadas de imagen de un modelo 3D). Si elige un patrón calculado, **UV (modelo)** cambia a **Cubo**. No con **Ninguno**. | Plana, Cubo, Cilindro, Esfera, UV (modelo) (Plana; desde la biblioteca, Cubo) |
| **Tamaño:** | Tamaño de una repetición del patrón. No con **Ninguno**. | 0,1 a 10000 mm (10 mm; desde la biblioteca, según el tamaño del cuerpo) |
| **Color 2:** | Segundo color del patrón calculado. Solo en patrones calculados (no **Ninguno** ni **Imagen**). | muestra de color (#3c3c3c) |
| **Color 3:** | Tercer color del patrón calculado; no todos los patrones lo usan. Solo en patrones calculados. | muestra de color (#141414) |
| **Relieve:** | El patrón se ve en relieve. Solo en patrones calculados. | 0 a 100 % (0 %; Roble de la biblioteca, 15 %) |
| **Profundidad de la textura:** | Intensidad de la textura de la superficie. Solo en materiales fotográficos con mapa de normales. | 0 a 400 % (100 %) |

**Pestaña Luz**

Arriba del todo está la lista de luces, cada fila con una muestra de color y, p. ej., «Luz 1: Sol, 135°, altura 50°, 90 %» (tipo, dirección, altura, intensidad). El tipo es **Sol**, **Luz puntual**, **Foco**, **Tubo** o **Panel**. Un clic elige la luz para los campos de debajo. Una escena nueva tiene dos luces: una luz principal (Sol, dirección 135°, altura 50°, intensidad 90 %, proyecta sombra) y una luz de relleno (dirección −40°, altura 25°, intensidad 35 %, sin sombra).

| Campo | Efecto | Rango (valor predeterminado) |
|---|---|---|
| **Añadir luz** | Añade una luz y la elige: Sol, dirección 45°, altura 35°, intensidad 50 %. | |
| **Quitar** | Quita la luz elegida. | |
| **Grupo «Luz seleccionada»** | Solo si hay una luz elegida. | |
| **Tipo de luz:** | Plantilla para la luz elegida (véase más abajo); ajusta el tipo, el tamaño, la distancia, la temperatura de color y la intensidad, y las plantillas de sol, además, el cielo. Después, la selección vuelve a **Elegir plantilla …**. | Elegir plantilla …, Foco de estudio, Softbox, Tubo de neón, Luz LED indirecta, Bombilla, Luz solar directa, Luz solar nublada, Sol tras la niebla, Luz de la mañana, Luz del atardecer |
| **Dirección:** | De dónde viene la luz: 0° = desde la derecha, y luego en sentido contrario a las agujas del reloj. | −360 a 360° (135°) |
| **Altura:** | 0° = rasante, 90° = desde delante. | 0 a 90° (50°) |
| **Tipo:** | **Sol o luz puntual**, **Tubo** (tubo de neón) o **Panel** (softbox, luz LED indirecta). El tubo y el panel están a la distancia indicada del centro de la escena y orientados hacia él. Al cambiar a tubo o panel, una distancia 0 se convierte en 500 mm; un tubo cuyo diámetro superaría la mitad de su longitud recibe 600 × 26 mm. | Sol o luz puntual, Tubo, Panel (Sol o luz puntual) |
| **Distancia:** | Distancia al centro de la escena. 0 = **infinito (sol)**. Una luz puntual con distancia es una esfera luminosa (bombilla). La intensidad vale para el centro de la escena: más lejos = allí igual de clara, pero con luz más paralela y sombras más duras. Tubo y panel, como mínimo 10 mm. | 0 a 1000000 mm (0 = infinito) |
| **Diámetro:** | Luz puntual con distancia: diámetro de la esfera luminosa. | 1 a 100000 mm (60 mm) |
| **Longitud:** | Solo en el tubo: longitud. | 1 a 100000 mm (véase **Tipo:**, normalmente 600 mm) |
| **Diámetro:** | Solo en el tubo: diámetro. | 1 a 10000 mm (véase **Tipo:**, normalmente 26 mm) |
| **Anchura:** | Solo en el panel: anchura. | 1 a 100000 mm (60 mm) |
| **Altura del panel:** | Solo en el panel: altura. | 1 a 100000 mm (60 mm) |
| **Cono de luz:** | Luz puntual con distancia: ángulo de apertura; por encima de 0 se convierte en un foco. | 0 a 179° (0 = **en todas direcciones**) |
| **Suavidad del borde del cono:** | En qué % del cono se desvanece la luz. Solo con **Cono de luz** mayor que 0. | 1 a 100 % (30 %) |
| **Color:** | Color de la luz. | muestra de color (#ffffff, blanco) |
| **Temperatura de color:** | Color de la luz en kelvin, además del color; 0 = **desactivada (solo color)**, los valores por debajo de 1000 K pasan a 1000 K. Valores orientativos: luz de vela 1900 K, bombilla 2700 K, halógena 3200 K, neón 4000 K, sol de mediodía 5500 K, cielo cubierto 6500 K. | 0 a 20000 K, en pasos de 100 K (desactivada) |
| **Intensidad:** | Brillo de la luz en el centro de la escena. | 0 a 400 % (90 %) |
| **Proyecta sombra** | La luz proyecta sombra. | activado/desactivado (activado) |
| **Tamaño del sol:** | Solo en el sol (luz puntual sin distancia): tamaño del disco solar; más grande = sombras más suaves. | 0 a 100 % (25 %) |
| **Grupo «Luz ambiental»** | | |
| **Aclarado:** | Cuánto aclara la escena la luz del entorno (estudio fotográfico o cielo). | 0 a 100 % (18 %) |

Las plantillas de **Tipo de luz:** ponen el color en blanco y activan **Proyecta sombra**, y además:

- Lámparas:
    - **Foco de estudio**: luz puntual, distancia 700 mm, diámetro 80 mm, cono de luz 35°, borde 35 %, 5600 K, intensidad 110 %
    - **Softbox**: panel de 500 × 500 mm, distancia 600 mm, 5600 K, intensidad 95 %
    - **Tubo de neón**: tubo de 600 mm de longitud y 26 mm de diámetro, distancia 350 mm, 4300 K, intensidad 80 %
    - **Luz LED indirecta**: panel de 1000 × 160 mm, distancia 450 mm, 3200 K, intensidad 70 %
    - **Bombilla**: luz puntual, distancia 400 mm, diámetro 60 mm, 2700 K, intensidad 85 %
- Soles (ponen además el entorno en **Cielo (posición del sol)** y quitan un HDRI):
    - **Luz solar directa**: tamaño del sol 2 %, 5500 K, intensidad 120 %; bruma 2,5, nubosidad 0 %
    - **Luz solar nublada**: tamaño 100 %, 6500 K, intensidad 35 %; bruma 6, nubosidad 85 %
    - **Sol tras la niebla**: tamaño 40 %, 5000 K, intensidad 60 %; bruma 9, nubosidad 45 %
    - **Luz de la mañana**: baja desde la izquierda (dirección 165°, altura 30°), tamaño 4 %, 3600 K, intensidad 100 %; bruma 3, nubosidad 0 %
    - **Luz del atardecer**: baja desde la derecha (dirección 15°, altura 25°), tamaño 5 %, 2600 K, intensidad 90 %; bruma 4,5, nubosidad 5 %

Debajo de la pestaña aparece el aviso: con la herramienta **Girar en 3D** arrastra las luces como soles sobre el círculo; con la tecla `Shift` pulsada cambia su distancia (del todo hacia fuera = infinitamente lejos, como el sol).

**Pestaña Escena**

| Campo | Efecto | Rango (valor predeterminado) |
|---|---|---|
| **Grupo «Cámara»** | | |
| **Distancia:** | Distancia de la cámara al objetivo; más cerca = más perspectiva. No con proyección paralela. | 10 a 100000 mm (800 mm) |
| **Giro:** | Mueve la cámara lateralmente alrededor del objetivo; positivo = cámara hacia la derecha. | −180 a 180° (0°) |
| **Inclinación:** | Cámara arriba y abajo; positivo = cámara hacia arriba. | −89 a 89° (0°) |
| **Proyección paralela (sin punto de fuga)** | Imagen sin punto de fuga: los bordes paralelos siguen siendo paralelos. | activado/desactivado (desactivado) |
| **Apertura (profundidad de campo):** | Diámetro de la apertura; por encima de 0 solo el plano de enfoque está nítido, delante y detrás se desenfoca. No con proyección paralela. | 0 a 200 mm (0 = sin profundidad de campo) |
| **Plano de enfoque:** | Posición del plano nítido delante (−) o detrás (+) del objetivo. Solo con **Apertura** mayor que 0. | −5000 a 5000 mm (0 mm) |
| **Resplandor:** | Las zonas claras irradian hacia su entorno. | 0 a 200 % (20 %) |
| **Filtro de estrellas:** | Rayos en forma de estrella sobre los puntos de brillo. | 0 a 200 % (0 %) |
| **Grupo «Entorno»** | Lo que se refleja en la escena y la ilumina desde todas partes. | |
| **Sin HDRI (estudio fotográfico o cielo)** | Botón: quita el HDRI; en lugar de una foto del entorno, un estudio fotográfico calculado con softboxes o un cielo según la posición del sol. | |
| Categoría, campo de búsqueda **Buscar**, lista | Entornos HDRI (fotos panorámicas completas); selección y búsqueda como en la pestaña **Material**, categorías p. ej. Estudio, Exterior, Interior. Un clic establece el HDRI; se refleja e ilumina la escena. | (sin HDRI) |
| **Más HDRIs …** | Abre el cuadro de diálogo **Descargar entornos HDRI** (Poly Haven). | |
| **Rotación:** | Gira el HDRI alrededor de la vertical a la página. Solo con HDRI. | −360 a 360° (0°) |
| **Intensidad:** | Brillo del HDRI. Solo con HDRI. | 0 a 1000 % (100 %) |
| **Sin HDRI:** | **Estudio fotográfico** o **Cielo (posición del sol)**; la posición del sol la da el primer sol de la lista de luces. Solo sin HDRI. | Estudio fotográfico, Cielo (posición del sol) (Estudio fotográfico) |
| **Bruma:** | Solo con el cielo: 2 = despejado, 10 = brumoso. | 2,0 a 10,0 (3,0) |
| **Nubosidad:** | Solo con el cielo. | 0 a 100 % (0 %) |
| **Paredes:** | Solo con el estudio fotográfico: color de las paredes. | muestra de color (#70747e, gris) |
| **Suelo:** | Solo con el estudio fotográfico: color del suelo. | muestra de color (#e2e5ec, gris claro) |
| **Grupo «Página»** | La página está como un suelo bajo el punto más bajo de los cuerpos. | |
| **Proyectar sombra sobre la página** | Los cuerpos proyectan una sombra sobre la página. | activado/desactivado (activado) |
| **Opacidad:** | Opacidad de esta sombra. Solo si el campo de arriba está activado. | 0 a 100 % (55 %) |
| **Distancia a la página:** | La página está tantos mm por debajo del punto más bajo. Solo si **Proyectar sombra sobre la página** está activado. | 0 a 1000 mm (0 mm) |
| **Grupo «Renderizado»** | | |
| **Calidad:** | **Borrador**: 1 muestra por píxel, 3 rebotes de luz, sin oclusión ambiental. **Normal**: 16 muestras, 6 rebotes de luz. **Alta**: 64 muestras, 10 rebotes de luz. En la vista, TANGENTA calcula cuatro veces más muestras y va afinando la imagen paso a paso. | Borrador, Normal, Alta (Normal) |
| **Grupo «Impresión y exportación»** | Consulte también [3D en impresión y exportación](#print-3d). | |
| **Salida:** | **Ráster de alta resolución**: la imagen calculada con la resolución de salida. **Vectorial simplificado**: superficies planas sombreadas según la luz en lugar de una imagen, la sombra en escalones; solo para escenas opacas y sin reflejos, sin vidrio, fuego ni profundidad de campo; si no, se emite la imagen. | Ráster de alta resolución, Vectorial simplificado (Ráster de alta resolución) |
| **Resolución máxima:** | PDF, SVG y EPS calculan la imagen 3D con esta resolución; las impresoras y las imágenes con menos dpi, con la suya. Con 600 dpi ya no se ven píxeles en la impresión. Solo con **Ráster de alta resolución**. | 72 a 2400 dpi, en pasos de 100 (600 dpi) |
| **Muestras:** | Muestras por píxel para impresión y exportación; más = sombras suaves y vidrio más limpios, pero más lento. 0 = **según la calidad**. Solo con **Ráster de alta resolución**. | 0 a 4096, en pasos de 16 (según la calidad) |
| **Bordes como trazado vectorial (nítidos con cualquier ampliación)** | En PDF, SVG y en la impresión, los cuerpos se recortan con su contorno como trazado vectorial; la sombra sobre la página y el resplandor siguen siendo suaves. Solo con **Ráster de alta resolución**. | activado/desactivado (activado) |

Debajo de la pestaña aparece el aviso: el método de cálculo (tarjeta gráfica o CPU) se elige en **Herramientas > Opciones > Global > 3D**.

Más información: [3D en impresión y exportación](#print-3d), [Descargar materiales y entornos](#dlg-material-download), [3D real](#docker-3d).

### Descargar materiales y entornos {#dlg-material-download}

En la biblioteca de materiales de la ventana acoplable **3D**, **Más materiales …** o **Más HDRIs …** (en los entornos) obtienen superficies adicionales de Internet. El cuadro de diálogo se llama **Descargar materiales** o **Descargar entornos HDRI**.

| Campo | Efecto |
|---|---|
| **Origen:** | **ambientCG** (solo materiales) o **Poly Haven**; todo el contenido es de uso libre (CC0) |
| Campo de búsqueda y **Buscar** | término de búsqueda en inglés, p. ej. wood, marble, metal o studio, sunset, forest |
| Lista | los resultados con miniatura; marque uno o varios |
| **Cargar más** | obtiene más resultados |
| **Resolución:** | **1K**, **2K** o **4K**: 1K basta para la mayoría de los objetos de la página; 4K, para superficies grandes en impresión |
| **Descargar** | descarga las entradas marcadas y las guarda en la biblioteca |

Una barra muestra el progreso y debajo aparece el resultado. En el menú contextual de la biblioteca, **Quitar de la biblioteca** vuelve a quitar una entrada descargada; el origen figura en la información sobre herramientas.

### 3D en impresión y exportación {#print-3d}

En la pantalla, el objeto 3D se ve con la resolución de la pantalla. Al imprimir y al exportar como PDF, SVG, EPS o imagen, TANGENTA lo vuelve a calcular con la finura que necesita la salida: en la impresión no se ven píxeles.

- **PDF, SVG y EPS** reciben la imagen con la **resolución máxima** de la escena (predeterminada: 600 dpi). Las **impresoras** y las **imágenes** (PNG, JPEG, TIFF …) reciben su propia resolución, como máximo la de la escena.
- **Bordes como trazado vectorial**: en PDF, SVG, EPS y en la impresión, los cuerpos se recortan con su contorno como trazado vectorial. Por eso el borde frente a la página se mantiene nítido con cualquier ampliación. La sombra sobre la página, el resplandor y las llamas no forman parte del contorno: siguen siendo suaves y no se recortan. Con profundidad de campo (apertura), los bordes están desenfocados a propósito; en ese caso no hay recorte.
- Las imágenes grandes se calculan en mosaicos y se escriben en el PDF como varias imágenes; así la memoria de trabajo sigue siendo reducida, incluso con 1200 dpi o más. Los objetos muy grandes se limitan a 400 megapíxeles como máximo.
- Durante el cálculo, una ventana muestra el progreso; **Cancelar** termina la impresión o la exportación sin escribir un archivo a medias.
- El resultado se recuerda: una segunda exportación de la misma escena con la misma resolución no vuelve a calcular.

Encontrará los ajustes en la ventana acoplable **3D**, pestaña **Escena**, grupo **Impresión y exportación**:

| Campo | Efecto |
|---|---|
| **Salida** | **Ráster de alta resolución**: la imagen calculada como se describe arriba. **Vectorial simplificado**: solo superficies vectoriales, véase más abajo |
| **Resolución máxima** | resolución de la imagen 3D en PDF, SVG y EPS, límite superior para impresoras e imágenes (de 72 a 2400 dpi) |
| **Muestras** | muestras por píxel para impresión y exportación; **según la calidad** usa el nivel de calidad de la escena. Más muestras suavizan las sombras difusas y el vidrio, pero tardan más. |
| **Bordes como trazado vectorial** | recortar los cuerpos con su contorno (desactivado: la imagen 3D se emite sin cambios) |

Consejo: para carteles e impresiones grandes suelen bastar 600 dpi; el borde nítido viene del trazado vectorial, no de la resolución.

**Vectorial simplificado** emite el objeto 3D sin ninguna imagen: los cuerpos se descomponen en superficies de igual orientación, cada superficie se sombrea con un solo color según las luces de la escena y las superficies vecinas del mismo color se agrupan. Así, cada lado plano se convierte en una superficie y las curvaturas, en bandas. La sombra sobre la página se convierte en tres niveles semitransparentes. Esto es adecuado para plóteres de corte, serigrafía, logotipos y archivos que deben ser pequeños. Faltan los reflejos, los brillos especulares, el detalle de los patrones y las sombras que los cuerpos proyectan unos sobre otros. Las escenas con vidrio, reflejos, fuego o profundidad de campo no se pueden emitir como vectores; se siguen emitiendo como imagen. En la pantalla se mantiene la vista calculada.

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

## Bisel {#dlg-bevel}

**Efectos > Bisel …** da a la superficie seleccionada un borde iluminado en relieve.

| Campo | Efecto |
|---|---|
| **Estilo:** | **Ninguno**, **Borde suave** o **Relieve** |
| **Desplazamiento:** | **Hasta el centro** o una **Distancia:** fija en mm desde el borde |
| **Intensidad:** | intensidad de la luz y la sombra |
| **Dirección de la luz:** | dirección de la que procede la luz (de 0 a 360°) |
| **Elevación de la luz:** | altura de la luz (de 1 a 89°) |

## SuperClip {#superclip}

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

## Factura QR suiza {#dlg-qrbill}

**Edición > Factura QR suiza …** coloca la parte de pago con el resguardo en el borde inferior de la página: 210 × 105 mm, resguardo de 62 mm, parte de pago de 148 mm, Swiss QR Code de 46 × 46 mm con la cruz suiza, tamaños de letra y títulos exactamente según las especificaciones de SIX (Implementation Guidelines 2.4, Style Guide 1.1). Todo es vectorial: el código QR se mantiene nítido al imprimir y en el PDF los textos son texto real que se puede buscar. Un doble clic en la factura QR o **Editar factura QR …** en la barra de propiedades vuelve a abrir el cuadro de diálogo.

| Pestaña | Contenido |
|---|---|
| **Beneficiario** | interruptor **Beneficiario de las opciones** con los botones **Introducir en las opciones …**, **Tomar de las opciones** y **Guardar en las opciones** (véase más abajo); grupo **Cuenta y dirección**: **IBAN:** (IBAN o QR-IBAN de Suiza o Liechtenstein), nombre, calle y número, código postal y localidad, país, tal como figura la cuenta en el banco |
| **Pagador** | grupo **Pagadero por**: dirección del pagador; si se deja vacía, se obtiene un campo para rellenar a mano |
| **Importe y referencia** | grupo **Importe y moneda**: **Moneda:** CHF o EUR, **Importe:** (déjelo vacío si el pagador lo introduce él mismo); grupo **Referencia**: **Tipo de referencia:** y **Referencia:** |
| **Mensaje** | **Mensaje:** (p. ej. el número de factura), **Info. factura:** (información de facturación para la contabilidad, empieza por `//`); grupo **Procedimientos alternativos**: hasta dos (p. ej. eBill) |
| **Apariencia** | **Idioma:**, **Fuente:** (Arial, Helvetica, Frutiger o Liberation Sans), **Líneas de separación:**, fondo blanco |

A la derecha, el cuadro de diálogo muestra la vista previa de la parte de pago y, debajo, lo que todavía falta o no es correcto. Cada campo se comprueba ya mientras escribe: un campo incorrecto o que falta tiene un marco rojo y, al final, un signo rojo cuya información sobre herramientas indica el motivo; un IBAN válido recibe una marca de verificación verde. Si la factura QR es válida, el cuadro de diálogo indica la versión y el tamaño del código QR.

### Beneficiario de las opciones

Lo mejor es introducir una sola vez la cuenta y la dirección de su empresa en **Herramientas > Opciones > Global > Factura QR** (véase [Opciones](13-anpassen.md#dlg-options-qrbill)). Una factura QR con **Beneficiario de las opciones** muestra e imprime entonces esos datos; en el cuadro de diálogo, los campos aparecen en azul y bloqueados. Si cambia las opciones más adelante (dirección nueva, otra cuenta), todas esas facturas QR se actualizan de inmediato.

- Las facturas QR recién insertadas tienen el interruptor activado en cuanto hay una cuenta o una dirección en las opciones. La plantilla de factura incluida también usa los datos de las opciones.
- Si las opciones están vacías, la factura QR muestra en lugar del código QR «Falta el beneficiario – Herramientas › Opciones › Global › Factura QR». La barra de estado indica lo mismo después de abrir el documento y mientras la factura QR está seleccionada. En el cuadro de diálogo, **Introducir en las opciones …** abre directamente la página correcta; después, el cuadro de diálogo muestra los datos nuevos.
- Las imágenes de vista previa de las plantillas incluidas se generan sin sus datos: en el lugar del código QR aparece una **Muestra** gris.
- **Tomar de las opciones** inserta los datos de las opciones como datos fijos de esta factura QR concreta. El interruptor sigue desactivado y los cambios posteriores en las opciones no se aplican a ella.
- **Guardar en las opciones** guarda la cuenta y la dirección de esta factura QR en las opciones y activa el interruptor. El botón queda en gris mientras el interruptor está activado, mientras los datos estén incompletos o no sean válidos («Introduzca primero datos válidos») y cuando exactamente estos datos ya figuran en las opciones («Las opciones ya contienen estos datos»); la información sobre herramientas del botón indica en cada caso el motivo. Del mismo modo, **Tomar de las opciones** queda en gris mientras no haya nada en las opciones.
- Desactivar el interruptor: la factura QR vuelve a usar sus propios datos; si no tenía, los de las opciones se quedan como propios. El interruptor también está en la barra de propiedades.

**Compartir documentos:** al guardar, TANGENTA escribe en el archivo una copia de los datos utilizados; el PDF y la impresión los contienen de todos modos, tanto en la parte de pago como en el código QR. Si alguien abre el archivo `.vek` en otro equipo, se aplica lo siguiente:

| En el otro equipo | La factura QR muestra |
|---|---|
| interruptor activado, hay datos en las opciones | los datos de las opciones de **ese** equipo, que tienen prioridad |
| interruptor activado, las opciones están vacías | la copia guardada con el documento, es decir, la misma factura que en el remitente |
| interruptor desactivado | siempre los datos propios de la factura QR; las opciones no cuentan |

Si una factura debe quedarse exactamente igual en el destinatario (por ejemplo, para una contabilidad que también emite facturas QR), desactive **Beneficiario de las opciones** antes de compartirla.

### Importe desde una tabla {#dlg-qrbill-cell}

Junto a cada campo hay un símbolo de tabla (**Desde tabla …**). Abre una vista general de las tablas del documento; haga clic en la celda cuyo valor debe pasar a la factura QR. Para el importe ya está elegido el último número de la columna derecha, normalmente el total. El campo muestra entonces en azul de qué tabla y celda procede el valor.

El cuadro de diálogo **Valor desde tabla** muestra arriba, en **Tabla:**, las tablas del documento y, debajo, las celdas de la tabla elegida. Haga clic en la celda; debajo de la tabla aparecen su dirección y su valor, por ejemplo «Celda D7: …». **OK** o un doble clic la acepta. Si el documento no contiene ninguna tabla, el cuadro de diálogo lo indica y **OK** queda en gris.

Si después cambia una cantidad o un precio en la tabla, la tabla vuelve a calcular el total, y el importe y el código QR se actualizan de inmediato. El símbolo junto a un campo vinculado deshace de nuevo el vínculo. Si se elimina la tabla, la factura QR muestra un aviso en lugar del código QR.

### Combinar correspondencia y campos de fecha

Todos los campos pueden contener campos de combinación como `{Nombre}` o `{Importe}`. **Archivo > Combinar correspondencia …** inserta los valores de cada registro: así cada factura obtiene su propio código QR con el importe y el pagador correctos. Sin registro, la factura QR muestra qué campos aún no tienen valor. TANGENTA rellena los campos de fecha como `[YY][MM][DD]` al abrir una plantilla, también en la factura QR.

### Reglas que comprueba TANGENTA

- El IBAN debe empezar por CH o LI, tener 21 caracteres y el dígito de control correcto.
- Un **QR-IBAN** (entidad 30000–31999) solo funciona con la **referencia QR** (QRR, 27 cifras con dígito de control) y solo en CHF. Un IBAN normal funciona con la **Creditor Reference** (SCOR, empieza por RF) o **sin referencia** (NON). **Añadir dígito de control** completa un número de factura hasta formar una referencia válida.
- Las direcciones son estructuradas: el nombre, el código postal, la localidad y el país son obligatorios (nombre como máximo 70 caracteres, localidad como máximo 35).
- Mensaje e información de facturación juntos, como máximo 140 caracteres; se admiten letras latinas con acentos, cifras y los signos de puntuación habituales, pero no las comillas tipográficas ni las rayas.
- El importe está entre 0.01 y 999 999 999.99; 0.00 solo junto con el mensaje «DO NOT USE FOR PAYMENT».

Una factura QR no válida muestra en lugar del código QR un marco rojo con los motivos, tanto en pantalla como en la impresión. **Compartir como PDF** la indica como problema en la comprobación previa, al igual que una factura QR escalada: debe imprimirse a tamaño original.

### Apariencia

| Ajuste | Efecto |
|---|---|
| **Idioma:** | **Idioma de la página** adopta el idioma del documento o de la versión de idioma de la página (si no, el de la interfaz); o fijo alemán, francés, italiano, inglés, romanche |
| **Líneas de separación:** | **Sin líneas de separación** para papel preperforado; **con tijeras** o **con la indicación «Separar antes de pagar»** si la factura se envía como PDF |
| **Fondo blanco** | tapa los colores y las imágenes que hay debajo de la parte de pago |

El idioma, la moneda, las líneas de separación, la fuente y el fondo también se pueden cambiar directamente en la barra de propiedades, al igual que un importe fijo.

> **Consejo:** La plantilla incluida **Invoice and quotation (Swiss QR bill)** (Archivo > Nuevo desde plantilla …, categoría Office) contiene una factura QR cuyo importe está vinculado al total de la tabla de posiciones. La cuenta y la dirección proceden de las opciones; el pagador es un ejemplo.

### Paso a paso: factura con parte de pago QR {#qrbill-steps}

1. **Rellenar las opciones:** **Herramientas > Opciones …**, página **Global > Factura QR**. Introduzca la cuenta (IBAN o QR-IBAN), el nombre, la calle, el número, el código postal, la localidad y el país, exactamente como figura la cuenta en el banco. TANGENTA comprueba cada campo de inmediato; «✔ Completo y válido» significa que todo es correcto. Guarde con **OK**. Solo hace falta hacerlo una vez.
2. **Elegir la plantilla:** **Archivo > Nuevo desde plantilla …**, categoría **Office**, plantilla **Invoice and quotation (Swiss QR bill)**. La parte de pago, abajo en la factura, ya muestra su cuenta y su dirección. El membrete, la línea del remitente y el pie de página son texto normal: sustituya allí el ejemplo por sus datos.
3. **Pagador e importe:** un doble clic en la parte de pago abre el cuadro de diálogo. En la pestaña **Pagador**, introduzca la dirección del cliente y, en **Mensaje**, el número de factura. El importe está vinculado al total de la tabla de posiciones: si cambia cantidades o precios en la tabla, el importe y el código QR se actualizan. Con un QR-IBAN, elija en **Importe y referencia** el tipo de referencia **Referencia QR** y convierta el número de factura en una referencia válida con **Añadir dígito de control**.
4. **Comprobar:** debajo de la vista previa debe aparecer «La factura QR es válida». Los campos rojos y el signo rojo al final del campo indican lo que todavía falta o no es correcto.
5. **PDF o impresión:** **Archivo > Compartir como PDF …** para enviarla por correo electrónico, **Archivo > Imprimir …** para papel. La comprobación previa avisa de una factura QR no válida o escalada.

> **Atención:**
>
> - **Perforación:** para papel preperforado, elija en **Apariencia** «Sin líneas de separación». En los PDF y en las impresiones en papel normal, las líneas de separación son necesarias («con tijeras» o «con indicación») para que el pagador pueda separar limpiamente la parte de pago.
> - **Papel e impresora:** imprima siempre a tamaño original (100 %, no «Ajustar a la página») en papel A4 blanco; la parte de pago está en el borde inferior de la página y no se debe desplazar ni escalar.
> - **QR-IBAN solo con referencia QR:** un QR-IBAN (entidad 30000–31999) solo funciona con la referencia QR y solo en CHF; un IBAN normal, con la Creditor Reference o sin referencia.

## Fotomosaico y puntillismo {#dlg-mosaic}

**Efectos > Fotomosaico …** reconstruye una imagen seleccionada a partir de las imágenes de una carpeta, y **Efectos > Puntillismo …** la reconstruye como una cuadrícula vectorial de círculos, cuadrados o una segunda forma seleccionada. Los efectos de **Efectos > Ajustar** y **Efectos > Corrección** actúan sobre imágenes; los describe el capítulo [Mapas de bits](08-bitmaps.md#dlg-color-corrections).

### Fotomosaico {#dlg-photo-mosaic}

**Efectos > Fotomosaico …** (con una imagen seleccionada):

| Campo | Efecto |
|---|---|
| **Biblioteca de imágenes:** | carpeta con las imágenes para las teselas (**Examinar …**); debajo se indica cuántas imágenes se han encontrado |
| **Columnas:**, **Filas:** | número de teselas; **Automático** en las filas da celdas cuadradas a partir de la relación de aspecto |
| **Ajuste de color:** | acerca las teselas al color del original |
| **Repeticiones:** | cuántas veces como máximo aparece la misma imagen (**Ilimitadas** = sin límite) |
| **Sin imágenes iguales contiguas** | evita que teselas iguales queden una junto a otra |
| **Salida:** | **Grupo de imágenes** (cada tesela es una imagen propia) o **Imagen única** |
| **Resolución de mosaico:** | anchura de una tesela en píxeles |
| **Reemplazar original** | la imagen de partida se sustituye por el mosaico |

La vista previa muestra el mosaico; crece con la ventana. Cuantas más imágenes y de colores más variados contenga la carpeta, mejor se ajusta el mosaico al original.

### Puntillismo {#dlg-pointillize}

**Efectos > Puntillismo …** (con una imagen seleccionada; para **Forma personalizada**, además un segundo objeto):

| Campo | Efecto |
|---|---|
| **Forma:** | **Círculo**, **Cuadrado** o **Forma personalizada** (seleccione un segundo objeto junto con la imagen; se usa su forma) |
| **Método:** | **Color**, **Tamaño según el brillo** o **Color y tamaño** |
| **Separación de cuadrícula:** | distancia entre los puntos de la cuadrícula (densidad) |
| **Escala:**, **Tamaño mínimo:** | tamaño de las formas en % de la separación de cuadrícula, o la forma más pequeña en la modulación de tamaño |
| **Ángulo de cuadrícula:**, **Rotación de las formas:** | ángulo de la cuadrícula y de cada una de las formas |
| **Desplazamiento aleatorio:** | desplazamiento aleatorio de los puntos en % de la separación de cuadrícula |
| **Limitar colores:** | número de colores (**Todos** = sin límite) |
| **Color:** | color de las formas con el método **Tamaño según el brillo** |
| **Formas grandes en zonas claras** | invierte la modulación de tamaño (no con el método **Color**) |
| **Resultado:** | **Objetos individuales**, **Un grupo por color** o **Un objeto por color** |
| **Conservar original** | la imagen queda debajo de la cuadrícula |
