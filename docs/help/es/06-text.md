# Texto

TANGENTA tiene dos tipos de texto: el texto artístico, para títulos, rótulos y etiquetas cortas, y el texto de párrafo, para textos más largos dentro de marcos. Este capítulo muestra cómo escribir texto, darle formato, adaptarlo a un trayecto, hacerlo fluir por varios marcos, alinearlo con la cuadrícula de línea base y revisar su ortografía.

## Escribir texto

Elija la herramienta **Texto** (`F8`); véase también [Herramientas](03-werkzeuge.md#tool-text).

- **Texto artístico**: haga clic en el área de dibujo y empiece a escribir. La línea base de la primera línea queda en el punto del clic. El texto artístico no tiene marco; cada nueva línea se empieza con `Enter`.
- **Texto de párrafo**: trace un marco y escriba. El texto salta de línea automáticamente en el borde del marco.

Para editar un texto existente, haga clic en él con la herramienta Texto. `Esc` termina la edición. Un texto del que ha borrado todos los caracteres desaparece al terminar la edición.

Mientras escribe, se aplican estas teclas:

| Tecla | Efecto |
|---|---|
| `Enter` | párrafo nuevo |
| `Tab` | insertar una tabulación |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | una palabra hacia atrás / hacia delante |
| `Home` / `End` | inicio de línea / final de línea |
| `Ctrl+Home` / `Ctrl+End` | inicio del texto / final del texto |
| `Ctrl+Backspace` / `Ctrl+Del` | borrar la palabra a la izquierda / a la derecha |
| `Shift`+clic o arrastrar | seleccionar texto |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | negrita / cursiva / subrayado |
| `Esc` | terminar la edición |

> **Consejo:** Mientras escribe, todas las teclas pertenecen al texto. Los atajos de una letra como `F` o `T` no cambian entonces de herramienta.

### Cuadros de texto con altura automática {#text-autoheight}

Los textos que inserta en «Sencillo» son **cuadros de texto**: marcos de texto de párrafo cuya altura sigue al texto. El texto salta de línea en la anchura del marco; si escribe más, el marco se hace más alto, y si borra texto, más bajo. Así el texto nunca se desborda y no queda espacio vacío debajo del texto.

- Los tiradores de la izquierda y de la derecha cambian la anchura; el marco conserva su altura automática.
- Si en «Avanzado» arrastra el tirador superior o el inferior, el cuadro de texto se convierte en un marco de texto de párrafo normal con esa altura fija.
- Si enlaza un cuadro de texto con otro marco, se aplican las alturas fijas de la cadena.

Las versiones anteriores de TANGENTA leen un cuadro de texto como un marco de texto de párrafo con la altura que tenía al guardarlo. Más información sobre el trabajo con cuadros de texto en «Sencillo»: [El cuadro de texto](21-einfach.md#simple-textfeld).

<!-- Imagen: texto artístico y texto de párrafo con un marco discontinuo, uno junto a otro -->

## Dar formato a caracteres y párrafos

Con la herramienta Texto y con un texto seleccionado, la barra de propiedades muestra:

| Campo | Efecto |
|---|---|
| **Fuente** | elegir o buscar una fuente (véase más abajo) |
| **Tamaño de fuente** | tamaño en puntos |
| **Negrita**, **Cursiva**, **Subrayado** | estilo de los caracteres seleccionados |
| **Alinear a la izquierda**, **Centrado**, **Alinear a la derecha**, **Justificado** | alineación de los párrafos |
| **Usar separación silábica** | solo texto de párrafo: divide las palabras al final de la línea |
| **Ajustar a la cuadrícula de línea base** | solo texto de párrafo; véase [Cuadrícula de línea base](#baseline-grid) |

Mientras escribe, la fuente, el tamaño y el estilo se aplican a los caracteres seleccionados o a lo que escriba a continuación. Si el objeto de texto solo está seleccionado (no en edición), los ajustes se aplican a todo el texto.

En el **texto artístico**, la alineación decide además qué punto permanece fijo cuando el texto se alarga o se acorta: alineado a la izquierda, el borde izquierdo; **centrado, el centro**; **alineado a la derecha, el borde derecho**. Por eso, un texto artístico alineado a la derecha crece hacia la izquierda al escribir, y uno centrado hacia ambos lados. Esto también se aplica cuando cambia la fuente o el tamaño, o cuando se rellena un campo de fecha de una plantilla. Cambiar solo la alineación no mueve el texto.

El **color del texto** se elige como en cualquier objeto: clic izquierdo en un color de la paleta para rellenar las letras, clic derecho para darles un contorno. Más información en [Relleno y contorno](05-fuellung-kontur.md).

### Buscar una fuente

En el campo **Fuente**, escriba parte del nombre, p. ej. `pop`. La lista muestra todas las fuentes que contienen ese texto en cualquier parte de su nombre; las mayúsculas y minúsculas no importan. Si coinciden varias fuentes, la lista de coincidencias permanece abierta y usted elige una. Si escribe un nombre completo y pulsa `Enter`, se selecciona esa fuente. Las fuentes usadas recientemente aparecen al principio de la lista.

Qué fuentes muestra la lista se ajusta en **Herramientas > Opciones … > Espacio de trabajo > Texto > Fuentes**.

### Tabulaciones

Al editar texto de párrafo, la regla superior resalta el marco.

- Haga clic en la regla encima del marco para colocar una tabulación.
- Arrastre una tabulación hacia un lado para moverla.
- Arrástrela hacia abajo, fuera de la regla, para quitarla.

`Tab` lleva el texto a la siguiente posición de tabulación.

### Viñetas y letras capitulares

En el menú **Texto** se activan y desactivan dos formatos de párrafo:

- **Texto > Viñetas**: coloca una viñeta delante del párrafo.
- **Texto > Letra capitular**: amplía la primera letra del párrafo a lo largo de tres líneas.

Las listas numeradas (1., 2., 3. …), el tachado y las mayúsculas y minúsculas se establecen en «Sencillo» en la barra contextual; véase [Dar formato al texto](21-einfach.md#simple-context-text). Se conservan en «Avanzado».

Mientras escribe, ambos comandos se aplican al párrafo que contiene el cursor o a todos los párrafos seleccionados; si un objeto de texto solo está seleccionado, se aplican a todo el texto.

<!-- Imagen: párrafo con una letra capitular de tres líneas y una lista con viñetas -->

### Separar texto artístico y convertirlo en curvas

- **Organizar > Separar** (`Ctrl+K`) divide el texto artístico: un texto de varias líneas en líneas, una línea en palabras, una palabra en caracteres individuales. Las partes siguen siendo texto y permanecen en el mismo lugar.
- **Organizar > Convertir en curvas** (`Ctrl+Q`) convierte el texto en curvas. Después ya no puede editar el texto, pero puede remodelar cada letra con la herramienta Forma.

### Buscar y reemplazar texto {#dlg-replace-text}

- **Edición > Seleccionar todo > Texto** selecciona todos los objetos de texto.
- **Edición > Buscar y reemplazar > Reemplazar texto …** reemplaza un texto en todo el documento. En el cuadro de diálogo, introduzca **Buscar:** y **Reemplazar por:**; **Distinguir mayúsculas y minúsculas** y **Solo palabras completas** limitan la búsqueda. **Reemplazar todo** reemplaza cada coincidencia y la barra de estado indica cuántas. Un solo `Ctrl+Z` lo deshace todo.

[Vídeo: Diseñar un folleto inmobiliario completo – marcos de foto, SuperClip y tipografía](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Ventana acoplable Propiedades de texto: espaciado, sangrías y columnas {#docker-text}

La ventana acoplable **Propiedades de texto** (**Ventana > Ventanas acoplables > Propiedades de texto**) ajusta el espaciado de caracteres, el párrafo, las columnas y el ajuste de texto. Mientras edita con la herramienta Texto, actúa sobre los caracteres seleccionados o los párrafos que contienen el cursor; en caso contrario, actúa sobre los textos seleccionados completos.

| Ajuste | Efecto |
|---|---|
| **Carácter** – **Espaciado de caracteres:** | espacio entre letras en milésimas del tamaño de fuente (‰ em); los valores negativos juntan las letras |
| **Párrafo** – **Interlineado:** | distancia entre líneas en % de la altura de línea normal |
| **Espacio antes:** / **Espacio después:** | espacio antes o después del párrafo en puntos (no se añade espacio antes del primer párrafo de un marco) |
| **Sangría izquierda:** / **Sangría derecha:** | distancia del párrafo al borde del marco en mm |
| **Primera línea:** | sangría adicional de la primera línea; los valores negativos dan una sangría francesa |
| **Cuadrícula base:** | cómo sigue el párrafo la [cuadrícula de línea base](#baseline-grid) del documento: **Todas las líneas**, **Solo la primera línea** o **No alinear** |
| **Evitar viudas y huérfanas** / **Al menos:** | cuando un párrafo pasa a la columna siguiente o al marco enlazado, al menos este número de líneas permanecen juntas al principio y al final (de 2 a 5). Una **huérfana** (primera línea sola abajo) hace pasar todo el párrafo; contra una **viuda** (última línea sola arriba) pasan más líneas. También se evita una **palabra sola en la última línea** de un párrafo: TANGENTA baja a la última línea la palabra anterior. El texto de párrafo nuevo tiene el ajuste activado con 2 líneas; también forma parte de los estilos de párrafo. |
| **Última tabulación alineada a la derecha en el borde** / **Carácter de relleno:** | la última tabulación del párrafo salta, alineada a la derecha, al borde del marco; puntos, una línea o guiones rellenan el hueco (índice, lista de precios: «Café ....... 4.50») |
| **Marco** – **Columnas:** / **Medianil:** | divide un marco de texto de párrafo en columnas de igual anchura; el texto fluye de columna en columna y después a los marcos enlazados |

### Ajuste de texto

El texto de párrafo puede fluir alrededor de otros objetos. Seleccione el objeto (imagen, forma, curva) y ajuste el área **Ajuste de texto** de la ventana acoplable:

- **Ajuste:** **Ninguno**, **Contorno** (el texto sigue la forma del objeto) o **Rectángulo** (el texto evita el rectángulo que lo rodea).
- **Distancia:** espacio entre el objeto y el texto en mm.

El ajuste afecta a todo el texto de párrafo de la misma página; los objetos de la página maestra afectan a todas las páginas. Cuando mueve el objeto, el texto se recoloca de inmediato. Una línea ocupa el primer espacio libre junto al objeto que sea lo bastante ancho.

## Estilos {#docker-styles}

Los estilos guardan un formato con un nombre. Cuando cambia un estilo, cambian también todos los objetos que lo usan. La ventana acoplable **Estilos** (**Ventana > Ventanas acoplables > Estilos**) gestiona cuatro tipos:

- **Estilos de párrafo**: fuente, alineación, espaciado y sangrías de un párrafo.
- **Estilos de carácter**: fuente, tamaño, estilo, color e interletraje de caracteres individuales. Un estilo de carácter tiene prioridad sobre el estilo de párrafo.
- **Estilos de objeto**: relleno y contorno de una forma.
- **Estilos de color**: un color con nombre para el relleno o el contorno.

Los **estilos de párrafo y de carácter** se crean con **Nuevo …** y se modifican con **Editar …** en el [cuadro de diálogo de estilo](#dlg-style).

Para los estilos de objeto y de color:

1. Dé a un objeto o a un texto el aspecto que debe tener el estilo y selecciónelo.
2. Elija el tipo en la parte superior y haga clic en **Nuevo …**. Introduzca un nombre. El estilo se crea y se aplica de inmediato al objeto seleccionado.
3. Aplique el estilo a otros objetos con un doble clic en la lista o con **Aplicar**. En la herramienta Texto, esto solo afecta a los caracteres o párrafos seleccionados.
4. Para cambiar un estilo, vuelva a dar formato a un objeto que lo use, selecciónelo y haga clic en **Redefinir**. Todos los objetos con este estilo lo siguen.

En los estilos de color, **Nuevo …** define el color en el diálogo de color; **Como relleno** y **Como contorno** lo aplican, y **Cambiar color …** lo cambia para todos los objetos. **Cambiar nombre …** y **Eliminar** existen para todos los tipos; tras eliminar un estilo, los objetos conservan su aspecto, pero ya no están vinculados al estilo. Los estilos se guardan en el documento y cada cambio se puede deshacer.

### Cuadro de diálogo de estilo {#dlg-style}

**Nuevo …** o **Editar …** en la ventana acoplable **Estilos** abre el cuadro de diálogo **Nuevo estilo de párrafo** / **Modificar estilo de párrafo** o **Nuevo estilo de carácter** / **Modificar estilo de carácter**. Si hay un texto seleccionado o en edición cuando crea el estilo, el cuadro de diálogo toma su formato y asigna el nuevo estilo de inmediato. Si modifica un estilo, todos los textos con ese estilo lo siguen.

**Propiedades**

| Campo | Efecto |
|---|---|
| **Nombre:** | nombre del estilo, p. ej. «Título 1» o «Énfasis» |
| **Basado en:** | toma los valores de un estilo existente como punto de partida; **(ninguno – valores abajo)** |
| **Estilo del párrafo siguiente:** | solo estilos de párrafo: tras pulsar Intro al final de un párrafo con este estilo, se sigue escribiendo con este estilo, p. ej. «Texto normal» después de «Título 1»; **(mismo estilo)** |

**Formato**

| Campo | Efecto |
|---|---|
| Fuente y **Tamaño de fuente** | tipo de letra (lista con búsqueda) y tamaño en puntos |
| **Negrita**, **Cursiva**, **Subrayado** | estilo de la fuente y subrayado |
| **Color de fuente** | **Elegir color …** o **Color del objeto**: sin color propio, el texto toma el relleno del objeto de texto |
| Alineación | solo estilos de párrafo: **Izquierda**, **Centrado**, **Derecha**, **Justificado** |
| Interlineado | solo estilos de párrafo: **Interlineado sencillo**, **Interlineado 1,5**, **Interlineado doble** |
| Espaciado y sangrías | solo estilos de párrafo: botones **Aumentar espacio arriba (+6 pt)** / **Reducir espacio arriba (−6 pt)** y **Aumentar sangría (+5 mm)** / **Reducir sangría (−5 mm)** |

Debajo están las pestañas (los estilos de párrafo, todas; los estilos de carácter, solo **Caracteres**):

| Pestaña | Campos |
|---|---|
| **Espaciado y sangrías** | **Espacio arriba:** y **Espacio abajo:** (espacio hasta el texto u objeto anterior o siguiente, en puntos), **Interlineado:** (en % de la altura normal de línea), **Izquierda:**, **Derecha:** y **Primera línea:** (sangrías en mm; un valor negativo en la primera línea da una sangría francesa), **Cuadrícula base:** (**Todas las líneas** para el texto continuo, **Solo la primera línea** para los títulos, **No alinear** para pies de foto, notas y citas) e **Interlineado = cuadrícula** (cada línea mide exactamente un paso de la cuadrícula) |
| **Flujo del texto** | **Evitar viudas y huérfanas** con **Al menos:** … líneas; **Última tabulación alineada a la derecha en el borde** con **Carácter de relleno:** **Ninguno**, **Puntos ……**, **Línea ____** o **Guiones – – –** |
| **Viñetas y letra capital** | **Viñeta**; **Letra capital de:** … líneas (**ninguna**) |
| **Caracteres** | **Interletraje:** en milésimas del tamaño de fuente |

Una vista previa muestra el estilo entre un párrafo anterior y uno siguiente, y una línea debajo enumera todos los valores en palabras. Si el estilo está bloqueado por un [CI](17-ci-projekte.md#ci-rules), el cuadro de diálogo muestra un aviso arriba y solo se puede consultar (**Cerrar**).

## Enlazar marcos de texto de párrafo

Si un texto no cabe en su marco, hágalo fluir a marcos adicionales. Los marcos enlazados forman una cadena; el texto pasa de un marco al siguiente.

**Con la pestaña del marco:**

1. Edite el texto de párrafo con la herramienta Texto.
2. Haga clic en la pestaña del borde inferior del marco.
3. Trace un marco nuevo, o haga clic en un marco de texto de párrafo existente. Un clic en una zona vacía crea un marco nuevo del tamaño del actual.

**Con el menú:**

1. Seleccione los marcos en el orden deseado (primero el primero, los demás con `Shift`+clic).
2. Elija **Texto > Marcos de texto de párrafo > Vincular**.

**Texto > Marcos de texto de párrafo > Desvincular** rompe la cadena; cada marco conserva el texto que contiene en ese momento.

En **Herramientas > Opciones … > Espacio de trabajo > Texto > Marcos de texto de párrafo** se activan o desactivan **Mostrar vínculos entre marcos de texto** y **Mostrar marcos de texto**.

<!-- Imagen: dos marcos de texto de párrafo enlazados con una flecha de conexión -->

## Texto en un trayecto

El texto puede seguir una línea o el contorno de un objeto, como un círculo.

1. Seleccione el texto y el trayecto (`Shift`+clic) y elija **Texto > Adaptar texto a trayecto**.
2. Como alternativa: seleccione solo el texto, elija **Texto > Adaptar texto a trayecto** y haga clic en el objeto cuyo contorno debe seguir el texto.

Cuando hay un texto en un trayecto seleccionado, la barra de propiedades muestra:

| Campo | Efecto |
|---|---|
| **Distancia al trayecto** | separa el texto del trayecto (en mm) |
| **Desplazamiento a lo largo del trayecto** | mueve el inicio del texto a lo largo del trayecto |
| **Reflejar lado (texto al otro lado)** | coloca el texto al otro lado del trayecto |
| **Enderezar texto** | vuelve a separar el texto del trayecto |
| **Convertir en curvas (Ctrl+Q)** | convierte el texto en curvas |

**Texto > Enderezar texto** también separa el texto del trayecto.

<!-- Imagen: rótulo que rodea la parte superior de un círculo -->

## Revisar la ortografía {#dlg-spell}

### Mientras escribe

Si la revisión automática está activada, TANGENTA subraya en rojo las palabras desconocidas. La palabra situada justo antes del cursor solo se revisa cuando sigue escribiendo.

Haga clic con el botón derecho en una palabra subrayada en rojo:

- Una sugerencia (en negrita) sustituye la palabra.
- **Ignorar todo** omite la palabra en todo el documento.
- **Añadir al diccionario** añade la palabra a su diccionario propio.

### Revisar todo el documento

**Texto > Revisión ortográfica …** (`Ctrl+F12`) revisa todos los textos uno tras otro. Si hay un texto seleccionado, la revisión empieza allí.

| Campo / botón | Efecto |
|---|---|
| **No está en el diccionario:** | la palabra encontrada, en su contexto |
| **Reemplazar por:** | el reemplazo; un clic en una sugerencia de la lista la coloca aquí, un doble clic reemplaza de inmediato |
| **Reemplazar** | reemplaza la palabra y sigue buscando |
| **Ignorar** | omite esta aparición |
| **Ignorar todo** | omite la palabra en todas partes |
| **Añadir** | añade la palabra a su diccionario propio |

Cuando la revisión ya no encuentra nada más, indica «Revisión ortográfica finalizada.».

### Ajustes

En **Herramientas > Opciones … > Espacio de trabajo > Texto > Revisión ortográfica**:

- **Revisar la ortografía automáticamente**
- **Visibilidad de errores:** en todos los marcos de texto o solo en el seleccionado
- **Mostrar (sugerencias ortográficas):** número de sugerencias en el menú contextual
- **Añadir correcciones a Corrección rápida**: cuando elige una sugerencia en el menú contextual, la corrección se añade a Corrección rápida como texto de reemplazo y, a partir de entonces, se aplica automáticamente al escribir.
- **Mostrar errores ignorados**

El diccionario sigue el idioma que haya ajustado en **Corrección rápida**.

## Corrección rápida

Corrección rápida mejora el texto mientras escribe. Se configura en **Herramientas > Opciones … > Espacio de trabajo > Texto > Corrección rápida**:

| Ajuste | Efecto |
|---|---|
| **Poner en mayúscula la primera letra de las oraciones** | pone en mayúscula la primera letra después del final de una oración |
| **Corregir dos mayúsculas iniciales consecutivas** | «TAngenta» se convierte en «Tangenta» |
| **Escribir en mayúscula los nombres de los días** | los días de la semana empiezan por mayúscula |
| **Idioma:** | Alemán (Suiza), Alemán (Alemania), Inglés o Francés; determina también el diccionario de la revisión ortográfica |
| **Cambiar las comillas rectas por comillas tipográficas** | al escribir, sustituye `"` y `'` por los caracteres de **Simples: apertura** / **cierre** y **Dobles: apertura** / **cierre** |
| **Usar comillas rectas después de números** | mantiene rectas las marcas de pulgadas y minutos después de números |
| **Reemplazar texto al escribir** | sustituye abreviaturas por el texto de reemplazo |
| **Texto de reemplazo:** | entradas con la forma `old=new`, separadas por punto y coma o saltos de línea, p. ej. `eg=e.g.;br=Best regards` |

## Instalar las fuentes incluidas {#dlg-fonts}

TANGENTA incluye 226 familias de fuentes libres (licencias OFL, Apache y similares). Las fuentes instaladas están disponibles en todos los programas, por ejemplo también en Word.

**Windows:** las fuentes se eligen ya en el instalador, que las instala directamente en Windows: en la instalación típica, todas; en la personalizada, las elegidas (pestaña **Fuentes**; véase [Instalación](01-erste-schritte.md#setup-custom)). Más adelante, la selección se cambia en **Configuración > Aplicaciones > TANGENTA > Modificar**, pestaña **Fuentes**. **Herramientas > Instalar fuentes …** explica este camino; si el instalador guardó una copia de sí mismo, **Abrir el programa de instalación** lo abre directamente en **Cambiar**.

El diálogo **Instalar fuentes** solo aparece si las fuentes están en la carpeta del programa, por ejemplo en una instalación creada por una versión anterior de TANGENTA:

| Parte | Para qué sirve |
|---|---|
| Lista a la izquierda | fuentes por grupos (sin serifa, con serifa, para títulos, manuscritas, técnicas, decorativas, históricas); para cada familia, el número de estilos, la licencia y el estado |
| **Buscar** | muestra solo las familias cuyo nombre, grupo o licencia contiene el texto buscado |
| Vista previa a la derecha | todos los estilos de la familia seleccionada con un texto de prueba propio y en un tamaño a elegir; la vista previa procede directamente del archivo de fuente, no se instala nada para ello |
| **Todas**, **Ninguna**, **Recomendadas**, **Como instalado** | marca todas las casillas, las desmarca todas, elige unas 30 familias populares de todas las categorías o restablece el estado actual |
| **Para todos los usuarios de este equipo** | instala en `C:\Windows\Fonts`; Windows solicita derechos de administrador |
| **Solo para mí** | instala solo para el usuario que ha iniciado sesión, sin derechos de administrador |

Una casilla marcada significa: instalar o mantener instalada. Si desmarca una familia instalada, **Aplicar** la vuelve a quitar. La columna **Estado** muestra de antemano lo que ocurrirá («se instalará», «se quitará»), y la línea inferior, el total. Las familias que ya existen en el equipo por otra vía aparecen en la lista como «ya está en el sistema»; TANGENTA no las modifica.

Si las fuentes están en la carpeta del programa, las plantillas y los documentos con fuentes incluidas se ven correctamente en TANGENTA incluso sin instalarlas: al abrirlos, TANGENTA carga las fuentes que faltan para su propio uso. Si una fuente falta por completo (en Windows: no se eligió en el instalador), TANGENTA muestra una parecida. Solo necesita instalarlas si también las necesita en otros programas o si quiere verlas siempre en la lista de fuentes.

En macOS, las fuentes se eligen en el instalador (**Personalizar**); en Linux, con el paquete `tangenta-fonts`.

<!-- Imagen: diálogo Instalar fuentes con vista previa de Barlow -->

## Sustitución de fuentes al abrir {#dlg-font-match}

Cuando abre o importa un archivo de otro programa (p. ej., CDR o PDF) cuyas fuentes no están instaladas en su equipo, aparece el diálogo **Sustitución de fuentes**. Para cada fuente que falta, muestra:

| Columna | Contenido |
|---|---|
| **Fuente en el archivo** | nombre y estilo (negrita, cursiva), y si los contornos están incrustados en el archivo |
| **Como en el archivo** | muestra de texto tal como se ve en el archivo (si está incrustada) |
| **Reemplazar por** | la fuente sustituta |
| **Tras la importación** | muestra de texto con la fuente sustituta seleccionada |

En **Reemplazar por** puede elegir:

- fuentes instaladas parecidas, con un porcentaje que indica cuánto se parecen. El texto sigue siendo editable.
- **Como curvas: exactamente como en el archivo**: solo con contornos incrustados. El texto se ve exactamente como el original, pero ya no se puede editar como texto.
- **Otra fuente …**: cualquier fuente instalada.

**Obtener fuente** abre la fuente en Google Fonts (si está disponible allí), alternativas gratuitas o una búsqueda web del nombre. Si mientras tanto ha instalado una fuente, haga clic en **Volver a cargar fuentes**: TANGENTA carga las fuentes nuevas y vuelve a comparar.

Haga clic en **Importar** para abrir el archivo con estas sustituciones, o en **Cancelar**.

<!-- Imagen: diálogo Sustitución de fuentes con dos fuentes que faltan -->

## Cuadrícula de línea base {#baseline-grid}

La cuadrícula de línea base es un conjunto de líneas horizontales equidistantes que recorren la página. El texto de párrafo puede colocar sus líneas sobre ella, de modo que las líneas de columnas y marcos contiguos quedan exactamente a la misma altura.

### Mostrar y configurar

- **Ver > Cuadrícula de línea base** muestra y oculta la cuadrícula.
- **Ver > Ajustar a > Cuadrícula de línea base** hace que los objetos se ajusten a las líneas al moverlos.
- Los valores se ajustan en **Herramientas > Opciones … > Documento > Cuadrícula**, en la sección **Cuadrícula de línea base**:

| Ajuste | Efecto |
|---|---|
| **Línea superior (desde arriba):** | distancia de la primera línea al borde superior de la página |
| **Espaciado de líneas:** | distancia de línea a línea (en mm) |
| **Línea inferior (desde abajo):** | distancia mínima de la última línea al borde inferior de la página |
| **Color:** | color de las líneas |
| **Ajustar a cuadrícula** | ajuste a las líneas (como en el menú **Ver > Ajustar a**) |
| **Mostrar cuadrícula** | cuadrícula visible (como con **Ver > Cuadrícula de línea base**) |
| **Ajustar texto de párrafo a la cuadrícula** | permite que el texto de párrafo coloque sus líneas sobre la cuadrícula |
| **Restablecer líneas movidas (n)** | devuelve a su sitio todas las líneas movidas individualmente |

### Alinear texto de párrafo con la cuadrícula

1. En **Herramientas > Opciones … > Documento > Cuadrícula**, active **Ajustar texto de párrafo a la cuadrícula**.
2. Seleccione un marco de texto de párrafo o edítelo con la herramienta Texto.
3. En la barra de propiedades, haga clic en **Ajustar a la cuadrícula de línea base**.

Las líneas del marco quedan ahora sobre las líneas de la cuadrícula. En los marcos enlazados, el ajuste se aplica a toda la cadena. El botón solo está activo para el texto de párrafo y solo si el documento permite el ajuste a la cuadrícula.

La cuadrícula pertenece al **documento**: todos los marcos de todas las páginas se alinean con las mismas líneas, de modo que las líneas de columnas y marcos vecinos quedan a la misma altura. El botón del marco solo excluye un marco completo.

### Estilos de párrafo y cuadrícula de línea base {#grid-per-paragraph}

Hasta qué punto un párrafo sigue la cuadrícula se define en el **estilo de párrafo** (diálogo de estilo, pestaña **Espaciado y sangrías**, o ventana acoplable **Propiedades de texto**), campo **Cuadrícula base:**

| Ajuste | típico para | Efecto |
|---|---|---|
| **Todas las líneas** | texto normal (predeterminado) | cada línea queda sobre una línea de la cuadrícula |
| **Solo la primera línea** | títulos | la primera línea queda sobre la cuadrícula; las siguientes usan su propio interlineado, más ajustado |
| **No alinear** | pies de foto, notas al pie, citas en letra pequeña | interlineado propio, independiente de la cuadrícula |

El siguiente párrafo con **Todas las líneas** siempre vuelve a ajustarse, de modo que el texto normal continúa sobre la cuadrícula después de un título o un pie de foto.

- El **espacio arriba/abajo** se redondea hacia arriba a líneas enteras de la cuadrícula. El diálogo de estilo muestra debajo cuántas líneas de cuadrícula resultan del espaciado.
- **Interlineado = cuadrícula** elige el interlineado de modo que cada línea mida exactamente un paso de la cuadrícula (dos o más pasos para letra grande). Recomendado para el texto normal: así no quedan huecos.


### Editar líneas con el ratón

Cuando la cuadrícula está visible, aparecen tiradores en las líneas junto a la página. Arrástrelos con la herramienta Selección:

| Tirador | Efecto |
|---|---|
| arrastrar la primera o la última línea | estira o comprime la cuadrícula; la otra línea extrema permanece fija |
| arrastrar cualquier otra línea | mueve solo esa línea, p. ej. para títulos y subtítulos |
| `Ctrl`+arrastrar | mueve solo la línea arrastrada (también la primera o la última) |
| `Shift`+arrastrar | mueve toda la cuadrícula |
| doble clic en un tirador | restablece una línea movida |
| clic derecho en un tirador | menú con **Restablecer línea base**, **Restablecer todas las líneas base** y **Configurar cuadrícula de línea base …** |

Una línea movida conserva su desplazamiento aunque después cambie el espaciado o la línea superior de la cuadrícula.

<!-- Imagen: página con cuadrícula de línea base, tiradores en el borde de la página, dos columnas de texto de párrafo sobre las líneas -->
