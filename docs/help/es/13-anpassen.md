# Personalizar

Puede adaptar TANGENTA a su forma de trabajar: ajustes en el cuadro de diálogo Opciones, barras de herramientas propias, atajos de teclado propios, el idioma de la interfaz, un esquema de colores claro u oscuro y el tamaño de los iconos y las barras.

## El cuadro de diálogo Opciones {#dlg-options}

Cada página del cuadro de diálogo, con todos sus campos, se describe en el capítulo [Opciones en detalle](20-optionen.md); `F1` y **?** saltan allí.

Abra **Herramientas > Opciones …** (`Ctrl+J`). A la izquierda hay un árbol de páginas; a la derecha, la página seleccionada con un título azul. En la parte inferior están los botones OK, Cancelar y Ayuda.

- **OK** aplica todos los cambios; **Cancelar** los descarta.
- Los campos atenuados corresponden a funciones que TANGENTA aún no tiene. Su información sobre herramientas dice «Disponible en una versión posterior de TANGENTA».
- Muchos puntos del programa abren las opciones directamente en la página correspondiente, por ejemplo **Ver > Ajustar a > Configuración …**, un doble clic en la esquina entre las reglas o el botón ⚙ de la ventana de IA.

<!-- Imagen: cuadro de diálogo Opciones con el árbol expandido, página Espacio de trabajo > General -->

El árbol tiene tres áreas principales.

### Espacio de trabajo

Ajustes que se aplican a su trabajo con TANGENTA, independientemente del documento.

| Página | Contenido |
|---|---|
| General | comportamiento al iniciar, cuadro de diálogo 'Nuevo documento', número de niveles de deshacer, idioma (Language), esquema de colores (claro u oscuro), centrar los cuadros de diálogo, buscar nuevas versiones al iniciar |
| Visualización | información sobre herramientas, vista previa a pantalla completa con borde de página, acción predeterminada de la rueda del ratón (zoom o desplazamiento) |
| Edición | ángulo de restricción (predeterminado 15 grados), editar mapas de bits con doble clic, comportamiento de los nuevos marcos SuperClip |
| Ajustar a objetos | activar y desactivar el ajuste (`Alt+Z`), radio de ajuste, marcadores, información en pantalla, ajustar a la página, modos de ajuste nodo, borde y centro |
| Guías dinámicas | activar y desactivar (`Alt+Shift+D`), marcas de graduación, espaciado, lista de ángulos |
| Guías de alineación | activar y desactivar (`Alt+Shift+A`), color, grupos u objetos individuales, márgenes |
| Advertencias | lista de mensajes de advertencia |
| Scripts | carpeta de scripts y límite de tiempo para los scripts (consulte [Scripts](14-skripte.md)) |
| Guardar | copia de seguridad automática e intervalo, carpeta para las copias de seguridad, copia de seguridad al guardar |
| SuperTrace | tipo de imagen para el calco rápido, rendimiento o calidad, fusionar colores (consulte [Mapas de bits](08-bitmaps.md#dlg-trace)) |
| Complementos | reservado para carpetas de complementos |
| Texto | marcos de texto de párrafo, fuentes, revisión ortográfica, Corrección rápida (consulte [Texto](06-text.md)) |
| Caja de herramientas | ajustes de las herramientas: Cota, Reconocimiento de formas, Mano alzada/Bézier, Herramienta Selección, Herramienta Elipse, Herramienta Borrador, Herramienta Rectángulo, Herramienta Tabla, Herramienta Conector, Relleno de malla, Cuchillo, Papel milimetrado, Espiral, Cota angular, Zoom/Desplazamiento |
| Personalización | Barras de comandos, Comandos (atajos de teclado), Paleta de colores, Aplicación |

> **Consejo:** En **Caja de herramientas > Herramienta Selección** puede elegir cómo actúan `Ctrl` y `Shift` al arrastrar: «Clásico» (Ctrl = restringir, Shift = desde el centro) o «Estándar de Windows» (Ctrl = duplicar el original, Shift = restringir).

### Documento

Ajustes que pertenecen al documento actual.

| Página | Contenido |
|---|---|
| General | rellenar curvas abiertas, modo de vista, distancia de duplicado |
| Tamaño de página | tamaño y orientación, borde de página, resolución de representación, sangrado |
| Diseño | Página completa, Libro, Folleto, Tarjeta de mesa, Plegado lateral o Plegado superior, Plegado paralelo; páginas enfrentadas |
| Etiqueta | papel normal u hoja de etiquetas (véase [Etiquetas](12-dateien.md#labels)) |
| Fondo | sin fondo, color sólido o mapa de bits |
| Líneas guía | mostrar las líneas guía y ajustar a ellas, colores; subpáginas Horizontal, Vertical, Líneas guía (inclinadas) y Valores preestablecidos |
| Cuadrícula | cuadrícula del documento, cuadrícula de línea base, cuadrícula de píxeles |
| Reglas | distancia de desplazamiento con las teclas de flecha (mayor con `Shift`, menor con `Ctrl`), unidades, origen, divisiones, escala de dibujo |
| Guardar | optimización del archivo guardado |
| Exportación HTML | ajustes para **Archivo > Publicar en la web: HTML …** |

Encontrará más información en los capítulos [Páginas y capas](11-seiten-ebenen.md) y [Archivos](12-dateien.md).

### Global

Ajustes para todo el programa.

| Página | Contenido |
|---|---|
| Imprimir | estilo de impresión predeterminado, imprimir solo la página actual; subpágina Compatibilidad del controlador |
| Efectos de mapa de bits | método de vista previa de los efectos de mapa de bits, últimos valores utilizados |
| Factura QR | beneficiario (cuenta y dirección) para la factura QR suiza, moneda e idioma de las nuevas facturas QR (véase [más abajo](#dlg-options-qrbill)) |
| Filtros | formatos de imagen admitidos; subpágina Asociar (asociar tipos de archivo con TANGENTA, en Windows) |
| Color | colores planos (previsto) |
| Búsqueda de imágenes | claves de API para los archivos de imágenes, con prueba (consulte [Búsqueda de imágenes](10-bildersuche.md)) |
| IA | accesos a IA, valor predeterminado para «puede modificar», ruta a Claude Code (consulte [Asistente de IA](09-ki.md#dlg-ai-accounts)) |
| Búsqueda web | el servicio de búsqueda de la IA: SearXNG o Brave Search |

### Mi dirección {#opt-global-me}

La página **Global > Mi dirección** contiene su dirección de remitente (nombre o empresa, calle y número, CP y localidad). Aparece en las etiquetas de remitente en «Sencillo» (consulte [Etiquetas](21-einfach.md#simple-labels)). Sin datos, se usa el beneficiario de la factura QR.

### Factura QR {#dlg-options-qrbill}

La página **Global > Factura QR** contiene los datos sobre usted como beneficiario que necesita una factura QR suiza. Se aplican a cada factura QR con **Beneficiario de las opciones**: las recién insertadas y las de plantillas como **Invoice and quotation (Swiss QR bill)**. Cómo funciona la factura QR en sí se describe en [Factura QR suiza](07-effekte.md#dlg-qrbill).

| Campo | Contenido |
|---|---|
| **Cuenta (IBAN o QR-IBAN):** | IBAN de Suiza o Liechtenstein, 21 caracteres; se puede escribir con o sin espacios y, al salir del campo, aparece en bloques de cuatro |
| **Nombre:** | titular de la cuenta (empresa o nombre), como máximo 70 caracteres |
| **Calle y número:** | por separado, como es obligatorio desde noviembre de 2025 (dirección estructurada) |
| **Código postal y localidad:** | código postal sin indicativo de país (8000, no CH-8000), localidad como máximo 35 caracteres |
| **País:** | código de dos letras, p. ej. CH, LI o DE (predeterminado CH) |
| **Moneda:** | CHF o EUR para las facturas QR recién insertadas |
| **Idioma de la parte de pago:** | **Idioma de la página** o, de forma fija, alemán, francés, italiano, inglés o romanche, para las facturas QR recién insertadas |

TANGENTA comprueba mientras escribe, con las mismas reglas que la factura QR: un campo incorrecto o que falta recibe un marco rojo y los motivos aparecen debajo (por ejemplo, «El dígito de control del IBAN no es correcto»). «✔ Completo y válido» significa que todo es correcto. Con un **QR-IBAN** aparece una nota: las facturas con él necesitan una referencia QR y la moneda CHF; por eso, las nuevas facturas QR ajustan directamente el tipo de referencia a referencia QR.

- Los datos solo se aplican con **OK**. A partir de entonces, todas las facturas QR con **Beneficiario de las opciones** los siguen de inmediato, también en los documentos abiertos.
- Se quedan en local con su usuario. Los documentos guardados contienen una copia para que otro equipo sin datos propios muestre la misma factura; si tiene datos propios, allí se aplican estos.
- Las facturas QR existentes conservan su moneda e idioma; estos dos valores predeterminados solo se aplican al insertar.
- El botón **Guardar en las opciones** del cuadro de diálogo de la factura QR también rellena esta página.

## Barras de herramientas propias {#dlg-customize-toolbars}

Coloque los comandos que usa con frecuencia en sus propias barras de herramientas. Cualquier comando de menú se puede colocar allí, incluidas las herramientas.

[Vídeo: Fundamentos de TANGENTA para principiantes: todas las herramientas importantes en un curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Crear una barra de herramientas

1. Abra **Herramientas > Opciones > Espacio de trabajo > Personalización > Barras de comandos**.
2. En el área «Barras de herramientas propias», haga clic en **Nuevo …**.
3. Introduzca un nombre y confirme con OK.

La nueva barra aparece en la parte superior de la ventana principal, en su propia fila. Mientras está vacía, muestra la indicación «Arrastre aquí los comandos».

En el área «Barras de herramientas propias» también puede:

- mostrar u ocultar una barra con su casilla de verificación
- cambiar el nombre de una barra con **Cambiar nombre …**
- quitar una barra con **Eliminar** (con confirmación)

### Añadir comandos

1. Con las opciones abiertas, cambie a la página **Espacio de trabajo > Personalización > Comandos**.
2. Arriba a la izquierda, elija el grupo: un menú como «Archivo» u «Organizar», «Caja de herramientas» para las herramientas o «Desplazamiento» para los comandos de las teclas de flecha.
3. Arrastre un comando de la lista a su barra de herramientas. Una línea negra muestra dónde se insertará.

Un comando aparece como máximo una vez en la misma barra. Si lo arrastra una segunda vez, TANGENTA simplemente lo mueve.

![Opciones, página Comandos, un comando arrastrado a una barra de herramientas propia](img/dlg-options-commands.png)

### Organizar, separadores, quitar

Mientras el cuadro de diálogo Opciones está abierto, las barras de herramientas propias están en modo de edición y rodeadas por un borde azul discontinuo. El resto de la ventana principal queda bloqueado durante ese tiempo.

- **Mover**: arrastre un botón a otra posición de la misma barra o a otra barra propia.
- **Quitar**: arrastre el botón fuera de la barra y suéltelo en cualquier lugar.
- **Clic derecho en un botón**: «Insertar separador antes» o «Quitar de la barra».
- **Clic derecho en una zona vacía de la barra**: «Añadir separador».

Cuando las opciones no están abiertas, los botones funcionan con normalidad. Mantenga pulsada `Alt` para mover un botón o sacarlo de la barra.

### Mover barras

Cada barra de herramientas propia tiene un tirador al principio. Arrastre el tirador para acoplar la barra a otro borde de la ventana o para dejarla flotando libremente. TANGENTA recuerda el contenido y la posición de las barras.

## Cambiar los atajos de teclado {#dlg-shortcuts}

Cada comando de menú, cada herramienta y los comandos de desplazamiento de las teclas de flecha pueden tener su propio atajo de teclado. Las asignaciones predeterminadas se enumeran en el capítulo [Atajos de teclado](15-tastenkuerzel.md).

1. Abra **Herramientas > Opciones > Espacio de trabajo > Personalización > Comandos**.
2. Arriba a la izquierda, elija el grupo y, después, el comando de la lista.
3. A la derecha, cambie a la pestaña **Métodos abreviados de teclado**.
4. Haga clic en el campo «Nuevo método abreviado:» y pulse la combinación de teclas que desee.
5. En «Asignado actualmente a:» puede ver si el atajo ya pertenece a otro comando.
6. Haga clic en **Asignar**.
7. Cierre las opciones con OK.

Un atajo pertenece siempre a un solo comando. Si asigna un atajo que ya está en uso, el comando anterior lo pierde.

Otros botones de la pestaña Métodos abreviados de teclado:

- **Eliminar** quita el atajo del comando seleccionado. La lista «Métodos abreviados actuales:» muestra el atajo actual.
- **Restablecer todo** restablece todos los atajos a sus valores predeterminados.

Las demás pestañas:

- **General** muestra la descripción breve del comando («Ayuda de información sobre herramientas:») y dónde se encuentra («Disponible actualmente en:»), incluidas sus barras de herramientas propias.
- **Aspecto** muestra el título y el icono del comando.

> **Atención:** Los atajos del área de dibujo, como `Space` y las teclas de flecha, solo funcionan cuando el área de dibujo tiene el foco. En los campos y las listas de las ventanas acoplables, estas teclas conservan su significado normal.

## Idioma de la interfaz

TANGENTA habla Deutsch, English, Français, Italiano, Español, Português y 简体中文 (chino simplificado). Si no elige otra cosa, sigue el idioma de su sistema; si TANGENTA no admite ese idioma, aparece en inglés.

1. Elija **Ver > Idioma**. En todos los idiomas, el nombre del menú incluye además «(Language)» para que pueda encontrarlo incluso en un idioma que no conozca.
2. Elija un idioma o «Como el sistema».
3. El nuevo idioma se aplica la próxima vez que inicie el programa. TANGENTA pregunta si debe reiniciarse inmediatamente. Si hay cambios sin guardar, pregunta antes de reiniciar.

Encontrará la misma opción en **Herramientas > Opciones > Espacio de trabajo > General**, en el campo «Idioma (Language):».

> **Consejo:** El idioma de la revisión ortográfica es independiente de este. Se establece en **Herramientas > Opciones > Espacio de trabajo > Texto > Corrección rápida**, en el campo «Idioma:».

## Esquema de colores: claro u oscuro {#color-scheme}

TANGENTA puede mostrar su interfaz clara (como hasta ahora) u oscura. El esquema oscuro cansa menos la vista con poca luz y hace que el dibujo destaque más.

1. Abra **Herramientas > Opciones > Espacio de trabajo > General**.
2. En el campo «Esquema de colores:», elija una de las opciones:

| Entrada | Efecto |
|---|---|
| Como el sistema | sigue el ajuste del sistema operativo (en Windows: **Configuración > Personalización > Colores > Elige el modo de aplicación predeterminado**) y cambia con él cuando usted lo modifica |
| Claro | interfaz clara (predeterminado) |
| Oscuro | menús, barras, ventanas acoplables, cuadros de diálogo, ayuda y barras de título oscuros; la superficie alrededor de la página pasa a gris oscuro |

3. Haga clic en OK. El esquema de colores cambia de inmediato, sin reiniciar.

En el esquema oscuro, la página y todo lo que dibuja conservan sus colores reales: una página blanca sigue siendo blanca y las vistas previas de los cuadros de diálogo muestran el dibujo como en el papel. En el esquema oscuro, los iconos se dibujan claros para que se vean bien sobre las barras oscuras. En ambos esquemas, el texto tiene suficiente contraste con su fondo (al menos 4.5:1).

## Tamaño de la interfaz

Si los iconos, las barras y el texto son demasiado pequeños o demasiado grandes, establezca el tamaño en **Ver > Tamaño de la interfaz**:

| Entrada | Efecto |
|---|---|
| 70% a 200% | amplía o reduce toda la interfaz por pasos (70, 75, 80, 90, 100, 110, 125, 150, 175, 200%) |
| Ajustar al tamaño de pantalla (ahora …%) | los iconos, las barras y la paleta de colores tienen el mismo tamaño en todas las pantallas, independientemente del escalado del sistema |

El valor predeterminado es 100% sin ajuste al tamaño de pantalla; TANGENTA sigue entonces el escalado del sistema como otros programas. Si la interfaz ocupa demasiado espacio en una pantalla 4K con un escalado del sistema alto, elija 90%, 80% o 75%: la página y el área de dibujo obtienen más espacio y el texto sigue siendo nítido. El nuevo tamaño se aplica la próxima vez que inicie el programa; TANGENTA ofrece reiniciarlo inmediatamente.

## Otras personalizaciones

- **Mostrar y ocultar barras**: **Herramientas > Opciones > Espacio de trabajo > Personalización > Barras de comandos**: Barra de menús, Barra de estado, Estándar, Barra de propiedades, Caja de herramientas, Reglas.
- **Ventanas acoplables**: se muestran y se ocultan mediante **Ventana > Ventanas acoplables** y se mueven por su barra de título (consulte [La interfaz](02-oberflaeche.md)).
- **Posiciones de las ventanas**: al salir, TANGENTA recuerda el tamaño y la posición de la ventana principal, de las ventanas acoplables y de las barras de herramientas propias.
- **Reglas calibradas**: en **Herramientas > Opciones > Espacio de trabajo > Caja de herramientas > Zoom/Desplazamiento**, **Calibrar reglas …** adapta la regla de la pantalla a una regla real para que el zoom al 100% corresponda al tamaño real.
