# Paso a paso

Algunas tareas requieren varios comandos en el orden correcto: imprimir un cuadernillo, crear un PDF para la imprenta, publicar un documento en varios idiomas. Este capítulo le guía por estos procedimientos de principio a fin. Cada procedimiento indica el objetivo, los pasos con los comandos de menú exactos y los errores habituales; las secciones enlazadas explican los ajustes en detalle.

## Resumen {#workflows}

| Quiere … | Procedimiento |
|---|---|
| imprimir un documento en su impresora | [Imprimir en su propia impresora](#workflow-print) |
| enviar un PDF a una imprenta | [PDF listo para la imprenta](#workflow-print-pdf) |
| distribuir páginas en hojas más grandes para imprimirlas | [Imposición: qué disposición para qué](#workflow-imposition) |
| imprimir un cuadernillo grapado o un folleto | [Cuadernillo con grapado a caballete](#workflow-booklet) |
| colocar ocho páginas en una hoja y plegarla | [Pliego de 8 páginas](#workflow-signature) |
| imprimir tarjetas de visita o etiquetas | [Tarjetas de visita y etiquetas en una hoja](#workflow-step-repeat) |
| publicar un documento en varios idiomas | [Documentos multilingües](#workflow-languages) |
| imprimir cartas, tarjetas o rótulos con nombres variables | [Combinar correspondencia](#workflow-print-merge) |
| crear una plantilla para usted o para la empresa | [Crear y compartir una plantilla](#workflow-template) |
| diseñar un libro, un informe o una revista | [Libros y documentos largos](#workflow-book) |
| quitar el fondo de una foto | [Recortar una imagen](#workflow-cutout) |
| convertir en vectores un logotipo escaneado | [Vectorizar un logotipo o un boceto](#workflow-trace) |
| reunir todos los archivos para la imprenta o para colegas | [Recopilar archivos para entregarlos](#workflow-collect) |
| crear imágenes para un sitio web o para las redes sociales | [Exportar para la web y las redes sociales](#workflow-web) |
| diseñar rápidamente un folleto, sin tantas herramientas | [Diseñar un folleto en «Sencillo»](#workflow-flyer-simple) |
| dar más nitidez a fotos demasiado pequeñas para la impresión | [Aumentar la resolución de las imágenes para imprimir](#workflow-upscale) |
| mostrar como gráfico números de Excel o Calc | [Gráfico a partir de una tabla de Excel o Calc](#workflow-chart) |

## Imprimir en su propia impresora {#workflow-print}

Quiere imprimir un documento en la impresora de su oficina o de su casa, entero o solo algunas páginas, a una o a dos caras.

1. Revise las páginas con **Archivo > Vista previa de impresión …**. La vista previa muestra cada página tal como quedará en el papel.
2. Elija **Archivo > Imprimir …** (`Ctrl+P`). Se abre el cuadro de diálogo de impresión de su sistema.
3. Elija la impresora y, en el intervalo de páginas, **todas las páginas**, la **página actual** o un intervalo de … a ….
4. **A doble cara:** active la impresión a doble cara en la configuración de la impresora (en el cuadro de diálogo de impresión, normalmente en «Propiedades» o «Preferencias»). Para páginas en vertical, voltee por el borde largo; para páginas en horizontal, por el borde corto.
5. Haga clic en **Imprimir**.

**Papel y tamaño de página:** sin más ajustes, TANGENTA centra cada página en el papel y la reduce si no cabe; nunca la amplía. Si el papel debe seguir el tamaño de página (por ejemplo, páginas A3 en una impresora A3), active la opción **La impresora puede ajustar los tamaños de página del documento** en **Herramientas > Opciones … > Global > Imprimir > Compatibilidad del controlador**. Si normalmente solo quiere imprimir la página actual, marque **Imprimir solo la página actual de forma predeterminada** en **Global > Imprimir**.

**Colores:** TANGENTA pasa los colores del documento (RGB) al controlador de la impresora; los ajustes de color, como el modo de ahorro o la escala de grises, se configuran en el controlador. Los colores luminosos de la pantalla suelen verse más apagados en papel.

**Etiquetas y tarjetas plegadas:** si en **Herramientas > Opciones … > Documento > Etiqueta** hay elegida una hoja de etiquetas, cada página va a la siguiente etiqueta. Un diseño de **Documento > Diseño** (**Libro**, **Folleto**, **Tarjeta de mesa**, **Plegado lateral**, **Plegado superior**, **Plegado paralelo**) reparte varias páginas en una hoja. Consulte [Etiquetas](12-dateien.md#labels).

Más información: [Imprimir](12-dateien.md#dlg-print).

## PDF listo para la imprenta {#workflow-print-pdf}

Quiere encargar la impresión profesional de un cartel, un folleto o un calendario. Las imprentas suelen pedir un PDF en el **formato final más sangrado**: lo que debe llegar hasta el borde se imprime unos milímetros más grande por todos los lados y después se corta. Así no queda ningún filete blanco en el borde.

**Preparar el documento**

1. Cree el documento directamente en el **formato final** (por ejemplo, A4 u 85 x 55 mm), con **Archivo > Nuevo** o en la barra de propiedades sin ningún objeto seleccionado.
2. Pregunte a la imprenta por el **sangrado** (a menudo 2 o 3 mm). Introdúzcalo en **Herramientas > Opciones … > Documento > Tamaño de página**, en **Sangrado:**, y active **Mostrar área de sangrado**: una línea roja discontinua muestra ahora hasta dónde deben sobrepasar el borde de la página las imágenes y las superficies.
3. Arrastre las imágenes de fondo y las superficies de color que deben llegar hasta el borde **hasta la línea discontinua**. Los textos y los logotipos importantes, en cambio, deben quedar a unos milímetros del borde de la página.
4. Compruebe las imágenes: para la impresión necesitan unos 300 ppp en el tamaño impreso. Una imagen muy ampliada se ve borrosa. Aumente la resolución de las imágenes demasiado pequeñas con [Aumentar la resolución de las imágenes para imprimir](#workflow-upscale).

**Escribir el PDF**

Hay dos maneras; pregunte a la imprenta qué necesita.

- **Formato final + sangrado** (imposición; en CMYK o como PDF/X si hace falta):
    1. Abra **Archivo > Imposición …** y, en **Disposición:**, elija **Preparar para imprenta (formato final + sangrado)**.
    2. Ajuste el **Sangrado:** (sugerencia: 2 mm) y deje **Tamaño:** en **Tamaño original (100 %)** si el documento está creado en el formato final.
    3. Deje activada **Completar el sangrado que falta (reflejar el borde de la página)**: donde una imagen o una superficie termina exactamente en el borde de la página, TANGENTA refleja el borde exterior en el sangrado.
    4. **Guardar como PDF …**; el nombre propuesto es «… – listo-para-imprimir.pdf». Cada página se convierte en una hoja de PDF propia con el formato final (TrimBox) y el sangrado (BleedBox), sin marcas de corte. Si la imprenta pide CMYK o PDF/X, elija en la ventana de guardar **Preimpresión** o **PDF/X-3** en **Valor preest. de PDF:**; **Configuración …** abre el resto de la configuración de PDF.
- **CMYK o PDF/X** (si la imprenta lo pide expresamente):
    1. **Archivo > Compartir como PDF …**, en **Valor preest. de PDF:** elija **Preimpresión**, **PDF/X-1a** o **PDF/X-3** y abra **Configuración …**.
    2. Pestaña **Preimpresión**: active **Límite de sangrado:** e introduzca el sangrado; **Marcas de corte** y las demás **Marcas de impresora**, solo si la imprenta las quiere.
    3. Pestaña **Color**: **Generar colores como:** **CMYK**.
    4. Pestaña **Objetos**: deje activada **Incrustar fuentes en el documento** (o **Exportar todo el texto como curvas** si la imprenta no quiere fuentes).
    5. Última pestaña (**Sin problemas** o **Problemas**): la comprobación previa indica, por ejemplo, imágenes de menos de 150 ppp, líneas finísimas de menos de 0.1 mm, la conversión de RGB a CMYK o que falta Ghostscript. Corrija lo que pueda corregir y haga clic en **OK**.

> **Atención:** CMYK, PDF/X, los marcadores y las contraseñas requieren Ghostscript. Si falta, TANGENTA escribe igualmente el PDF, pero sin esas partes; la comprobación previa se lo indica de antemano.

**Comprobar antes de enviar**

- Abra el PDF en un programa de PDF y revise cada página: ¿llegan las imágenes hasta el sangrado? ¿Hay algo importante demasiado cerca del borde?
- ¿Son correctos el número de páginas y el orden? Las imprentas quieren páginas individuales, no un cuadernillo ya impuesto, salvo que se acuerde otra cosa.
- Si más adelante vuelve a necesitar el archivo abierto o si otra persona va a seguir trabajando con él, reúna todo en una carpeta con [Recopilar archivos para entregarlos](#workflow-collect).

Más información: [Preparar para la impresión](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Imposición: qué disposición para qué {#workflow-imposition}

Imponer significa distribuir las páginas en hojas de impresión más grandes de modo que, después de imprimir, plegar y cortar, se obtenga el producto deseado. Todo se hace en **Archivo > Imposición …**; el documento en sí no cambia.

| Disposición | Para qué | Procedimiento |
|---|---|---|
| **Preparar para imprenta (formato final + sangrado)** | PDF para la imprenta, cada página por separado | [PDF listo para la imprenta](#workflow-print-pdf) |
| **Cuadernillo – encuadernación a caballete (2 páginas por cara del pliego)** | cuadernillo, folleto, programa de mano: colocar las hojas unas dentro de otras, plegarlas por el centro y graparlas | [Cuadernillo](#workflow-booklet) |
| **Pliego de 8 páginas – plegado en cruz (4 páginas por cara del pliego)** | formatos pequeños (A6 a partir de A4, A5 a partir de A3): una hoja se pliega dos veces | [Pliego](#workflow-signature) |
| **Varias por pliego (páginas en orden)** | varias páginas distintas en una hoja, p. ej. cuatro tarjetas A6 en A4 | elegir columnas y filas, imprimir, cortar |
| **Repetir el diseño (p. ej., tarjetas de visita)** | la misma página tantas veces como quepa en una hoja | [Tarjetas de visita](#workflow-step-repeat) |
| **Páginas individuales (con sangrado y marcas)** | cada página en una hoja más grande con marcas de corte, para cortarla uno mismo | elegir un papel más grande que la página |

Para todas las disposiciones:

1. **Papel:** el formato de hoja de la impresora (por ejemplo, **A4** o **SRA3**). TANGENTA elige por sí mismo la orientación vertical u horizontal.
2. **Páginas:** de … **a** …: qué páginas del documento.
3. **Tamaño:** **Tamaño original (100 %)**, **Ajustar al papel**, un formato de destino como **A A5 (148 x 210 mm)** o **Personalizado**. Si las páginas no caben, TANGENTA ofrece un botón para reducirlas.
4. La vista previa de la derecha muestra cada hoja; **Atrás** y **Siguiente** (o `Page Up`/`Page Down`) pasan de una a otra, en las disposiciones a doble cara con anverso y reverso. Debajo se indica cuántas hojas resultan y cómo terminarlas.
5. **Imprimir …** envía las hojas a la impresora; **Guardar como PDF …** las escribe en un archivo.

> **Consejo:** Imprima una hoja de prueba en papel normal, pliéguela y compruebe el orden y la posición antes de imprimir toda la tirada.

Más información: [Imposición](12-dateien.md#dlg-imposition).

## Cuadernillo con grapado a caballete {#workflow-booklet}

Quiere imprimir un cuadernillo grapado, por ejemplo un programa de mano A5 en papel A4: cuatro páginas por hoja, las hojas colocadas unas dentro de otras, plegadas por el centro y grapadas.

1. **Número de páginas:** un cuadernillo tiene siempre un múltiplo de 4 páginas (4, 8, 12 …), porque cada hoja lleva cuatro páginas. Si faltan páginas, TANGENTA añade páginas en blanco al final; es mejor que planifique usted mismo dónde deben ir las páginas en blanco (por ejemplo, en el interior de la cubierta).
2. **Formato:** cree las páginas en el formato final, aquí A5. Un documento A4 ya terminado también se puede reducir (paso 5). Con la [vista de libro](11-seiten-ebenen.md#book-view) ve las dobles páginas como en el cuadernillo terminado.
3. Abra **Archivo > Imposición …** y, en **Disposición:**, elija **Cuadernillo – encuadernación a caballete (2 páginas por cara del pliego)**.
4. **Papel:** **A4 (210 x 297 mm)**. TANGENTA coloca las dos páginas A5 una junto a otra en A4 horizontal.
5. **Tamaño:** **Tamaño original (100 %)** para páginas A5; para páginas A4, elija **A A5 (148 x 210 mm)**.
6. **Volteo dúplex:** **por el borde corto**: así voltea la impresora una hoja A4 horizontal en la impresión a doble cara. TANGENTA configura la impresora en consecuencia al imprimir.
7. **Compensación de lomo:** en los cuadernillos gruesos (muchas hojas o papel grueso), las hojas interiores sobresalen hacia fuera después de plegarlas. Una compensación de lomo de unas décimas de milímetro desplaza hacia el lomo las páginas de las hojas interiores. En los cuadernillos delgados se deja en 0.
8. Revise en la vista previa el anverso y el reverso de cada hoja. Debajo de la vista previa aparece, por ejemplo, «2 pliegos, a doble cara» y las instrucciones para juntarlos.
9. **Imprimir …** (a doble cara) o **Guardar como PDF …**.
10. Después de imprimir, **coloque las hojas unas dentro de otras en el orden de impresión**, pliéguelas por el centro y grápelas en el pliegue.

> **Atención:** Si su impresora no puede imprimir a doble cara, guarde las hojas como PDF. En el PDF, cada anverso va seguido de su reverso; desde un programa de PDF, imprima primero las páginas impares, vuelva a colocar la pila dada la vuelta e imprima las pares. Pruebe primero a dar la vuelta con una sola hoja.

> **Consejo:** A una imprenta no le envíe un cuadernillo impuesto, sino un [PDF listo para la imprenta](#workflow-print-pdf) con páginas individuales; la imposición la hace la imprenta.

## Pliego de 8 páginas {#workflow-signature}

Quiere imprimir páginas pequeñas de forma económica, por ejemplo un librito A6 en A4 o un cuadernillo A5 en A3: una hoja lleva cuatro páginas en cada cara y se pliega dos veces (plegado en cruz).

1. Cree el documento en el formato final; el número de páginas es un múltiplo de 8 (TANGENTA completa con páginas en blanco las que falten).
2. **Archivo > Imposición …**, **Disposición:** **Pliego de 8 páginas – plegado en cruz (4 páginas por cara del pliego)**, **Papel:** por ejemplo **A4 (210 x 297 mm)** para páginas A6.
3. **Pliegos:** **intercalados (grapado a caballete)** si se insertan varios pliegos unos dentro de otros y se grapan, o **apilados (encuadernación en rústica)** si se apilan y se encuadernan.
4. **Espaciado:** en el pliego es el corte de cabeza, que se elimina después de plegar.
5. **Volteo dúplex:** según cómo voltee la hoja su impresora; **Compensación de lomo** como en el cuadernillo.
6. **Imprimir …** o **Guardar como PDF …**.
7. Pliegue cada hoja primero a lo ancho (cabezas una sobre otra) y después a lo largo. Según lo elegido, inserte varios pliegos unos dentro de otros y grápelos, o apílelos en orden y encuadérnelos; después, corte por la cabeza y por el borde delantero.

> **Atención:** Algunas páginas aparecen cabeza abajo en la hoja; es correcto. No cambie la rotación; compruebe el orden con una hoja de prueba plegada.

## Tarjetas de visita y etiquetas en una hoja {#workflow-step-repeat}

Quiere imprimir varias veces en una hoja una tarjeta de visita, un identificador con nombre o una etiqueta.

**En papel normal o cartulina, y cortar después**

1. Cree el documento en el formato final, por ejemplo 85 x 55 mm. Para un reverso, cree una segunda página.
2. **Archivo > Imposición …**, **Disposición:** **Repetir el diseño (p. ej., tarjetas de visita)**.
3. **Papel:** por ejemplo **A4 (210 x 297 mm)** o **SRA3**. **Columnas / filas:** con **auto**, TANGENTA coloca tantas tarjetas como sea posible; si no, introduzca usted el número.
4. **Espaciado:** entre las tarjetas; **Sangrado:** si la tarjeta tiene color hasta el borde.
5. **Marcas:** las **Marcas de corte** indican dónde se corta.
6. Cada página llena una hoja propia: la hoja 1 es el anverso y la hoja 2, el reverso. Imprima el reverso en la cara posterior de la misma hoja y compruebe primero la posición con una impresión de prueba a contraluz.
7. **Imprimir …** o **Guardar como PDF …** y, después, corte por las marcas de corte.

**En una hoja de etiquetas**

1. En **Herramientas > Opciones … > Documento > Etiqueta**, elija **Etiquetas** y, en la lista **Tipos de etiqueta**, su hoja; si no está, introduzca las medidas con **Personalizar etiqueta …**. Con **OK**, las páginas adquieren el tamaño de una etiqueta.
2. Diseñe una página por etiqueta. Si todas las etiquetas deben ser iguales, duplique la página terminada (**Diseño > Duplicar página …**) hasta llenar la hoja.
3. **Archivo > Imprimir …**: cada página va a la siguiente etiqueta de la hoja.

> **Atención:** Imprima primero en papel normal y colóquelo a contraluz sobre una hoja de etiquetas. Si la impresora imprime desplazado, corrija **Margen izquierdo (mm):** y **Margen superior (mm):** en **Personalizar etiqueta …**.

Más información: [Etiquetas](12-dateien.md#labels), [Imposición](12-dateien.md#dlg-imposition).

## Documentos multilingües {#workflow-languages}

Quiere publicar un folleto, una carta de menú o unas instrucciones en varios idiomas, con una maquetación común y un PDF por idioma.

1. **Terminar el original:** diseñe primero el documento completo en el idioma original. Los estilos de párrafo y los marcos de texto enlazados ayudan, porque los textos traducidos suelen ser más largos.
2. **Añadir un idioma:** **Diseño > Idiomas > Nuevo idioma …**. La primera vez, elija en **Idioma del documento:** el idioma del original y, después, en **Nuevo idioma:**, el idioma de destino.
3. **Traducir:** con **Traducir ahora todas las páginas con IA**, TANGENTA traduce de inmediato todas las páginas; para ello hace falta un acceso a IA en **Herramientas > Opciones … > Global > IA**. Sin la marca se crean copias del original, que puede traducir usted mismo o más tarde con **Traducir página** o **Traducir todas las páginas** (en la barra de idiomas sobre la regla o en **Diseño > Idiomas**).
4. **Comprobar:** cambie de idioma con las pestañas de la barra de idiomas. Un punto verde significa traducida; gris, todavía sin traducir; naranja, desactualizada. **Idiomas lado a lado** muestra el original y la traducción uno junto a otro. Fíjese en los marcos de texto desbordados, la separación silábica y los saltos de línea; corrija directamente en la página del idioma correspondiente.
5. **Cambios posteriores:** si después cambia el original, la traducción se marca como desactualizada y los puntos modificados aparecen enmarcados. **Traducir los cambios** toma solo esos puntos; sus correcciones en la traducción se mantienen.
6. **Publicar:** en los documentos multilingües, **Archivo > Compartir como PDF …** pregunta: **Todos los idiomas (un PDF cada uno)** escribe, por ejemplo, `brochure-de-CH.pdf` y `brochure-en-US.pdf`; **Solo …**, solo el idioma mostrado. La impresión y la exportación usan el idioma mostrado.

> **Atención:** Las páginas nuevas, eliminadas y movidas se aplican a todos los idiomas, al igual que la página maestra y el tamaño de página. Por eso, deje terminada la estructura de páginas antes de traducir.

> **Consejo:** Pida a alguien que conozca bien el idioma que revise la traducción de la IA, sobre todo en los textos publicitarios y los términos técnicos.

Más información: [Documentos multilingües](11-seiten-ebenen.md#languages).

## Combinar correspondencia {#workflow-print-merge}

Quiere imprimir el mismo documento varias veces con datos variables, por ejemplo invitaciones con nombre, identificadores con nombre o vales numerados.

1. **Preparar los datos:** cree una tabla en una hoja de cálculo: en la primera fila, los nombres de campo (por ejemplo, Nombre, Apellido, Empresa) y, debajo, un registro por fila. Guárdela como **archivo CSV**.
2. **Insertar marcadores:** escriba en los textos del documento los nombres de campo entre llaves, por ejemplo «Estimado {Nombre} {Apellido}». La escritura debe coincidir exactamente con la primera fila de la tabla.
3. Abra **Archivo > Combinar correspondencia …** y elija **Abrir tabla de datos …**.
4. **Comprobar:** el cuadro de diálogo enumera los marcadores del documento e indica los que no tienen columna. Con **Vista previa del registro:** o un clic en la tabla, ve un registro en el área de dibujo; fíjese en los nombres largos que no caben en el marco. **Mostrar marcadores** vuelve a mostrar los campos.
5. **Selección:** en **Registros:** puede limitar la salida si es necesario, por ejemplo «1-3, 7»; vacío significa todos.
6. **Salida:** **Guardar como PDF …** escribe todos los registros en un PDF (cada registro con todas las páginas); **Imprimir …** los envía a la impresora.

> **Atención:** La combinación de correspondencia imprime cada página en una hoja propia. Para varios identificadores en una hoja, guarde los registros como PDF e imprímalo con varias páginas por hoja desde un programa de PDF, o diseñe los identificadores con [Etiquetas](12-dateien.md#labels).

Más información: [Combinar correspondencia](12-dateien.md#dlg-print-merge).

## Crear y compartir una plantilla {#workflow-template}

Quiere usar una y otra vez un papel con membrete, un folleto o una factura, para usted o para toda la empresa.

1. **Diseñar:** cree el documento tal como debe empezar cada documento nuevo: tamaño de página, página maestra (logotipo, pie de página), estilos, textos de ejemplo.
2. **Campos de fecha:** donde deba aparecer la fecha actual, escriba campos entre corchetes, por ejemplo «Berna, [D] de [MMM] de [YYYY]». TANGENTA inserta la fecha de hoy al abrir la plantilla.
3. **Guardar:** **Archivo > Guardar como plantilla …** propone su carpeta de plantillas propia. Si coloca la plantilla en una subcarpeta, aparece en el cuadro de diálogo de plantillas en esa categoría (por ejemplo, «Cartas»). TANGENTA guarda también una imagen de vista previa de la primera página; el documento abierto conserva su nombre.
4. **Probar:** **Archivo > Nuevo desde plantilla …** abre el cuadro de diálogo de plantillas. Un doble clic crea un documento nuevo sin título; la plantilla no cambia.
5. **Para toda la empresa:** copie el archivo `.vte` en la **carpeta global de plantillas** (la carpeta indicada en **Herramientas > Opciones … > Global > Plantillas**; en Windows, de forma predeterminada `C:\ProgramData\Tangenta\Vorlagen`; allí solo los administradores tienen permiso de escritura). Si su cuenta puede escribir allí, el cuadro de diálogo de guardar de **Guardar como plantilla …** indica la carpeta en su título y usted guarda directamente en ella. En su lugar, el departamento de TI puede establecer una carpeta de red para todos los equipos; consulte [Carpetas de plantillas](12-dateien.md#template-folders).
6. **Idiomas:** en la carpeta global hay carpetas de idioma para las plantillas incluidas (`de`, `en`, `fr`, `it`); una subcarpeta dentro de ellas solo aparece con ese idioma de la interfaz. Una carpeta de categoría situada directamente en la carpeta de plantillas aparece con todos los idiomas.
7. **Modificar:** cree un documento a partir de la plantilla, ajústelo y guárdelo con **Guardar como plantilla …** con el mismo nombre.

> **Atención:** Un documento creado a partir de una plantilla es un documento nuevo. Por eso, **Archivo > Guardar** pide un nombre y escribe un archivo `.vek` normal; la plantilla en sí solo cambia con **Guardar como plantilla …**.

Más información: [Plantillas](12-dateien.md#templates).

## Libros y documentos largos {#workflow-book}

Quiere diseñar un informe, una revista o un libro con muchas páginas, con números de página, encabezados e índice.

1. **Crear:** **Archivo > Nuevo** con el cuadro de diálogo «Crear un documento nuevo» (si es necesario, active «Mostrar el cuadro de diálogo 'Nuevo documento'» en **Herramientas > Opciones … > Espacio de trabajo > General**): formato de página, **Número de páginas:** y **Vista de páginas:** **Vista de libro (libro, folleto)**. Para un cuadernillo grapado, elija un número de páginas divisible por 4.
2. **Estilos:** en la ventana acoplable **Estilos** (**Ventana > Ventanas acoplables > Estilos**), cree estilos de párrafo, por ejemplo «Título 1», «Título 2» y «Texto principal». Quien usa estilos puede cambiar después todo el diseño en un solo lugar.
3. **Página maestra:** coloque en la página lo que debe aparecer en cada página (encabezado, logotipo, marco) y muévalo a la página maestra con **Organizar > Mover a página maestra**.
4. **Números de página:** **Diseño > Insertar número de página > En todas las páginas** coloca un número de página correlativo. Un titulillo (el título del capítulo actual) se coloca como variable en la página maestra con **Texto > Insertar**.
5. **Texto continuo:** los textos largos fluyen de página en página por marcos de texto de párrafo enlazados (véase [Enlazar marcos de texto de párrafo](06-text.md)); una **cuadrícula de línea base** mantiene a la misma altura las líneas de columnas contiguas.
6. **Índice:** en la página deseada, elija **Diseño > Índice …**, marque los estilos de párrafo de los títulos y elija los niveles. Los números de página se mantienen actualizados por sí solos; después de cambiar títulos, **Diseño > Actualizar índices** recoge los textos nuevos.
7. **Referencias:** «véase la página 12» se inserta con **Texto > Insertar > Referencia cruzada …**; el número de página sigue al destino.
8. **Revisar:** **Ver > Vista de libro** muestra las dobles páginas como en el libro impreso, y la [revisión ortográfica](06-text.md#dlg-spell) revisa todo el documento.
9. **Publicar:** como [PDF listo para la imprenta](#workflow-print-pdf) o, si lo imprime usted mismo, como [cuadernillo](#workflow-booklet).

> **Consejo:** En la vista de libro, los objetos pueden sobrepasar el lomo (el centro), por ejemplo una imagen que ocupa dos páginas. Si un texto cruza el lomo, deje un pequeño espacio en el centro.

Más información: [Vista de libro](11-seiten-ebenen.md#book-view), [Variables de texto](11-seiten-ebenen.md#text-variables), [Índice](11-seiten-ebenen.md#toc), [Estilos](06-text.md#docker-styles).

## Recortar una imagen {#workflow-cutout}

Quiere separar de una foto a una persona o un objeto para que desaparezca el fondo, por ejemplo para un folleto.

1. Seleccione la imagen y abra **Mapas de bits > Asistente de recorte …**.
2. **Con IA:** elija arriba el **Método** (**Local, al píxel (sin conexión)** en su equipo, o mediante OpenAI) y haga clic en **Recortar con IA**. La primera vez que recorta en local, TANGENTA descarga el modelo una sola vez.
3. **Comprobar:** en **Fondo**, cambie entre un fondo claro y uno oscuro y acérquese a los bordes con el zoom. El pelo y los bordes finos muestran mejor los errores sobre **Negro** y **Blanco**.
4. **Retocar:** si falta algo o ha quedado fondo, pinte con **Dibujar borde** una franja sobre el borde, quite lo que sobra con el **Borrador** y vuelva a rellenar con **Relleno**. Sin IA se procede igual: una franja sobre todo el borde, rellenar el interior, **Vista previa**.
5. **Bordes:** **Eliminar halo de color** contra los restos del fondo anterior en el pelo, **Desplazar borde** contra los halos claros u oscuros.
6. **Resultado:** **Recorte** sustituye la imagen por el motivo; **Recorte e imagen original** coloca el motivo sobre la foto sin cambios. **OK**.

> **Atención:** Si el borde pintado tiene un hueco, **Relleno** rellena casi toda la imagen. Deshaga el paso (`Ctrl+Z`), cierre el hueco y vuelva a rellenar.

Más información: [Asistente de recorte](08-bitmaps.md#dlg-cutout-assistant).

## Vectorizar un logotipo o un boceto {#workflow-trace}

Tiene un logotipo solo como imagen (escaneado, foto, archivo PNG pequeño) o un boceto a mano y quiere convertirlo en vectores que se puedan ampliar y editar a voluntad.

1. **Importe la imagen** (**Archivo > Importar …**) y selecciónela. Cuanto más grande y limpio sea el escaneado, mejor será el resultado; una hoja escaneada torcida se endereza antes con **Mapas de bits > Enderezar imagen …**.
2. **Superficies (logotipo):** **Mapas de bits > Calco de contorno > Logotipo …** (para detalles finos, **Logotipo detallado …**). En el cuadro de diálogo **SuperTrace**:
    - Active **Quitar fondo** para que el fondo blanco no se convierta en una superficie.
    - Con **Detalle** y **Suavizado**, busque el equilibrio entre precisión y formas tranquilas; en la pestaña **Colores**, ajuste el **Número de colores** a los colores del logotipo y una los colores parecidos con **Fusionar**.
    - **Agrupar objetos por color** facilita cambiar los colores más adelante.
    - **OK** crea las curvas como grupo.
3. **Líneas (boceto, plano, firma):** **Mapas de bits > Vectorizar por línea central …** convierte los trazos en líneas abiertas con la anchura de trazo medida; en el cuadro de diálogo **SuperTrace** también existe para ello el **Tipo de calco** **Línea central (trazos)**.
4. **Rápido, sin cuadro de diálogo:** **Mapas de bits > Calco rápido** usa el valor preestablecido de **Herramientas > Opciones … > Espacio de trabajo > SuperTrace**.
5. **Retocar:** coloque el resultado junto al original y compárelos. Las curvas individuales se editan con la herramienta [Forma](04-objekte.md); elimine la imagen si ya no la necesita (o active **Eliminar imagen original** en el cuadro de diálogo).

> **Consejo:** Para plotters de corte y láseres, elija como **Tipo de calco** **Líneas de contorno (solo contornos)**.

Más información: [SuperTrace](08-bitmaps.md#dlg-trace), [Vectorizar por línea central](08-bitmaps.md#trace-centerline).

## Recopilar archivos para entregarlos {#workflow-collect}

Quiere pasar un documento a una imprenta, a una agencia o a otro equipo, con todo lo que necesita.

1. Guarde el documento.
2. Elija **Archivo > Recopilar para salida …** y una carpeta de destino. TANGENTA crea en ella la carpeta «‹Nombre› – Salida».
3. Esta contiene: una copia del documento (`.vek`), un PDF de todas las páginas, las carpetas «Fuentes» (todos los archivos de fuente utilizados) e «Imágenes» (las imágenes en su forma original), la carpeta «Documentos vinculados» si hay páginas colocadas y el informe «Info-salida.txt».
4. Lea el mensaje final: indica las fuentes cuyo archivo no se ha encontrado y las imágenes de baja resolución (menos de 200 ppp). Sustituya esas imágenes, aumente su resolución con [Aumentar la resolución de las imágenes para imprimir](#workflow-upscale) o aclárelo con el destinatario.
5. Comprima la carpeta (por ejemplo, como ZIP) y envíela.

> **Atención:** Compruebe la licencia de las fuentes antes de pasar a otros sus archivos de fuente. A menudo basta un PDF sin archivos de fuente: en el [PDF listo para la imprenta](#workflow-print-pdf), las fuentes están incrustadas.

Más información: [Recopilar para salida](12-dateien.md#collect-output).

## Exportar para la web y las redes sociales {#workflow-web}

Quiere crear un gráfico, una publicación o un banner como imagen para un sitio web o para las redes sociales.

1. **Crear el formato:** cree la página con la relación de aspecto que pide la plataforma, por ejemplo cuadrada para una imagen de 1080 x 1080 píxeles. En la barra de propiedades (sin nada seleccionado), en **Unidades:** también se puede elegir **Píxeles**.
2. **Diseñar:** mantenga los textos importantes algo alejados del borde; algunas plataformas recortan los bordes o colocan botones encima.
3. **Exportar:** **Archivo > Exportar …** (`Ctrl+E`), elija el tipo de archivo:
    - **PNG** para gráficos, logotipos y textos, también con **Fondo transparente**;
    - **JPEG** para fotos, **Calidad** entre el 80 y el 90 %;
    - **WebP** para sitios web (archivos pequeños, también con transparencia);
    - **SVG** para logotipos y símbolos de sitios web que deben escalarse con nitidez.
4. En el cuadro de diálogo **Exportar – …**, introduzca en **Anchura** el número de píxeles pedido; **Altura** y **Resolución** se ajustan y la relación de aspecto se mantiene. **Solo objetos seleccionados** genera solo la selección, por ejemplo un único logotipo.
5. **Modo de color:** **Color RGB (24 bits)** para pantallas.

> **Consejo:** **Archivo > Publicar en la web: HTML …** escribe varias páginas como un pequeño sitio web.

> **Consejo:** En «Sencillo» es más rápido: **Cambiar tamaño …** convierte, por ejemplo, un cartel en una publicación de Instagram (1080 × 1350 px), y **Descargar > Imagen PNG** genera cada página exactamente con esos píxeles. Consulte [Cambiar tamaño](21-einfach.md#simple-resize) y [Descargar](21-einfach.md#simple-download).

Más información: [Exportar](12-dateien.md#dlg-export).

## Diseñar un folleto en «Sencillo» {#workflow-flyer-simple}

Quiere diseñar rápidamente un folleto, por ejemplo para la fiesta de una asociación, y enviarlo como PDF a la imprenta. Para ello solo necesita la perspectiva «Sencillo».

1. **Empezar:** haga clic, arriba a la derecha junto a los menús, en el botón con la perspectiva actual y elija **Sencillo**. Si no hay ningún documento abierto, verá la página de inicio; si no, ábrala con **Inicio** en la barra superior.
2. **Elegir una plantilla o un formato:** escriba «folleto» en el campo de búsqueda de la página de inicio. Haga clic en una plantilla que le guste o en el formato **Folleto A5** para una página vacía. Si TANGENTA pregunta cómo desea trabajar, haga clic en **Sencillo**.
3. **Llevar una plantilla a una página vacía (si empezó en blanco):** abra la pestaña **Plantillas** de la izquierda, haga clic en una plantilla y elija **Aplicar a esta página**.
4. **Cambiar los textos:** haga doble clic en un texto de la plantilla y escriba el suyo. La fuente, el tamaño, el color y la alineación se cambian arriba, en la barra contextual. Otro texto se inserta desde la pestaña **Texto** o con la tecla `T`.
5. **Colocar fotos:** abra la pestaña **Fotos**, busque un motivo y arrastre la foto sobre un marco de foto de la plantilla o a un lugar libre. Sus propias fotos se arrastran desde el Explorador de archivos a la página o se insertan con **Insertar imagen …**. Un doble clic en el marco selecciona la foto que contiene; muévala o amplíela hasta que el encuadre sea el correcto.
6. **Decorar (si lo desea):** en la pestaña **Elementos** encontrará pegatinas como «Nuevo» o «Inauguración», iconos y fondos. Un clic los inserta; el color se cambia en la barra contextual.
7. **Comprobar el sangrado:** haga clic en un lugar vacío junto a la página para que no haya nada seleccionado. La barra contextual muestra **Sangrado:**; introduzca el valor de la imprenta (normalmente 3 mm). Los fondos y las fotos que llegan hasta el borde deben sobrepasar el borde de la página.
8. **Descargar:** haga clic en **Descargar**, arriba a la derecha, y luego en **PDF para la imprenta**. Deje elegidas **Todas** las páginas y haga clic en **Descargar**. Guarde el archivo; TANGENTA propone «Nombre – listo-para-imprimir.pdf».
9. **Guardar:** guarde además el folleto con **Archivo > Guardar** (`Ctrl+S`) como archivo `.vek`. Solo así podrá modificarlo más adelante.

> **Atención:** Los textos y los logotipos importantes deben quedar a unos milímetros del borde de la página; si no, la imprenta podría cortarlos.

> **Atención:** Para la impresión, las fotos necesitan unos 300 ppp en el tamaño impreso. Aumente la resolución de las fotos demasiado pequeñas con [Aumentar la resolución de las imágenes para imprimir](#workflow-upscale). Muchas fotos libres exigen citar al autor: escriba el crédito en pequeño en el folleto.

Más información: [Trabajar de forma sencilla](21-einfach.md), [La página de inicio](21-einfach.md#simple-start), [Descargar](21-einfach.md#simple-download), [PDF listo para la imprenta](#workflow-print-pdf).

## Aumentar la resolución de las imágenes para imprimir {#workflow-upscale}

Quiere encargar la impresión de un documento, pero algunas fotos tienen muy pocos píxeles para su tamaño en la página. Al imprimirlas, se verían borrosas. Con la IA aumenta de una vez la resolución de todas las fotos demasiado pequeñas, sin que cambie la maquetación.

1. **Encontrar las imágenes demasiado pequeñas:** elija **Archivo > Compartir como PDF …**, en **Valor preest. de PDF:** elija **Preimpresión** y haga clic en **Configuración …**. La última pestaña (**Sin problemas** o **Problemas**) indica, por ejemplo, «2 mapas de bits con menos de 150 dpi» y la resolución más baja. **Archivo > Recopilar para salida …** indica en el informe las imágenes por debajo de 200 ppp. El cuadro de diálogo del paso siguiente da la visión de conjunto exacta.
2. **Abrir el cuadro de diálogo:** seleccione cualquier foto del documento y abra **Mapas de bits > Aumentar resolución con IA …**. En «Sencillo», haga clic en **Aumentar resolución** en la barra contextual.
3. **Elegir el objetivo:** deje **Para imprimir: 300 dpi**. Para impresiones grandes que se miran de cerca, elija **Para impresiones grandes: 400 dpi**.
4. **Todas las imágenes demasiado pequeñas:** en **Imágenes:**, elija **Todas las imágenes por debajo de 300 dpi**. El cuadro de diálogo indica cuántas imágenes son (todas las páginas, la página maestra y los idiomas) y qué tamaño tendrán aproximadamente los archivos después.
5. **Elegir la calidad:** con una tarjeta gráfica dedicada, está preseleccionada **Máxima calidad (fotos)**; si no, **Rápido**. La línea de debajo indica la duración aproximada. Observe en la vista previa de la izquierda lo que hace la IA con el centro de la imagen (a la izquierda sin IA, a la derecha con IA).
6. **Iniciar:** haga clic en **Aumentar resolución**. Si faltan los modelos, descárguelos antes con **Descargar modelos** (una sola vez). Mientras TANGENTA calcula, una ventana muestra el estado; **Cancelar** deja todas las imágenes como estaban.
7. **Comprobar y guardar:** haga zoom al 100 % y compruebe las fotos, sobre todo las caras y el texto dentro de la imagen. Si algo no le gusta, `Ctrl+Z` deshace todas las imágenes en un solo paso. Guarde el documento y genere el PDF para la imprenta (consulte [PDF listo para la imprenta](#workflow-print-pdf)); la comprobación previa ya no indica esas imágenes.

> **Atención:** Si tiene las fotos con mejor resolución (por ejemplo, el original de la cámara en lugar de una imagen reducida de un correo), utilice primero esas. La IA añade detalles que inventa; una foto realmente más grande siempre es mejor.

> **Consejo:** En el procesador, «Máxima calidad» tarda mucho con fotos grandes. Calcule primero con **Rápido** y compruebe el resultado; basta para la mayoría de los impresos. La tarjeta gráfica se configura en [Tarjeta gráfica para los modelos de IA](09-ki.md#ai-gpu).

Más información: [Aumentar resolución con IA](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Recopilar para salida](12-dateien.md#collect-output).

## Gráfico a partir de una tabla de Excel o Calc {#workflow-chart}

Tiene números en Microsoft Excel o LibreOffice Calc, por ejemplo la facturación por trimestre, y quiere convertirlos en un gráfico para un informe o un cartel.

1. **Preparar la tabla:** escriba en la primera fila los nombres de las series (por ejemplo «2025», «2026») y en la primera columna las categorías (por ejemplo de «T1» a «T4»). En las celdas solo debe haber números, sin unidades como «CHF».
2. **Copiar:** en Excel o Calc, seleccione toda la tabla junto con la primera fila y la primera columna y cópiela (`Ctrl+C`).
3. **Abrir el cuadro de diálogo:** en TANGENTA, elija **Edición > Gráfico > Gráfico …**. En «Sencillo», inserte un tipo desde la pestaña **Elementos**, en **Gráficos**, y haga clic después en **Editar datos …** en la barra contextual.
4. **Elegir el tipo:** haga clic arriba en el tipo, por ejemplo **Gráfico de columnas**.
5. **Pegar:** haga clic en la tabla del cuadro de diálogo y pulse `Ctrl+V` (o el botón **Tomar la tabla del portapapeles (Excel, LibreOffice Calc)**). La vista previa muestra el gráfico al instante. Debajo de la tabla se indica cuántas categorías y series se han reconocido. Las celdas rojas no contienen ningún número.
6. **En lugar de copiar, leer un archivo:** **Importar tabla (CSV, Excel, Calc) …** lee directamente un archivo `.xlsx`, `.ods` o `.csv`.
7. **Diseñar:** en la pestaña **Apariencia**, introduzca el **Título:**, elija la **Leyenda:** y active **Mostrar valores**; en **Unidad:**, elija por ejemplo CHF o %. En la pestaña **Colores y fuente**, elija la **Gama de colores:**; si hay un paquete de CI vinculado, ahí están los colores corporativos.
8. **Insertar:** haga clic en **Insertar** (o en **Aceptar**). Mueva y escale el gráfico como cualquier objeto.

> **Atención:** El gráfico toma los números, pero no queda vinculado al archivo de Excel o Calc. Si los números cambian, haga doble clic en el gráfico y vuelva a pegar la tabla.

> **Atención:** Los gráficos circular y de anillos solo muestran la primera serie. Para comparar varios años, use columnas o barras.

> **Consejo:** Si el documento también debe abrirse con una versión anterior de TANGENTA (hasta la 0.95) o si quiere diseñar libremente cada columna, convierta al final el gráfico en formas y textos con **Organizar > Convertir en curvas** (`Ctrl+Q`).

Más información: [Gráficos](04-objekte.md#charts), [Datos del gráfico](04-objekte.md#dlg-chart).

## Otros procedimientos {#workflow-more}

- **Crear una factura QR:** cómo crear una factura con parte de pago QR suiza y vincularla con una tabla se describe en [Factura QR suiza](07-effekte.md#dlg-qrbill).
- **CI y proyectos:** cómo definir los colores, las fuentes y los logotipos de una empresa como CI y usarlos en los documentos se describe en el capítulo [Proyectos CI](17-ci-projekte.md).
