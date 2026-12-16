# CI y proyectos

Un CI (Corporate Identity, imagen corporativa) define el aspecto de los impresos de un cliente: colores corporativos, fuentes, estilos de párrafo, logotipos, textos fijos y el formato de página. TANGENTA guarda el CI en un archivo propio, el **paquete de CI**, y vincula los documentos a él. Los proyectos reúnen los documentos de un encargo en una carpeta con un CI propio.

## De qué se trata {#ci-overview}

Imagine el CI como un manual de normas que el departamento de diseño gráfico (en las empresas grandes, el departamento «Intake») crea una vez y mantiene. Quien después diseña un folleto, una tarjeta de visita o un anuncio vincula su documento a ese manual. TANGENTA toma de él los estilos y los colores y vela por que se cumplan las normas.

- **Paquete de CI** (extensión **.vci**): un archivo con colores, estilos de párrafo y de carácter, fuentes permitidas, logotipos, variables de texto (por ejemplo, un aviso legal), formato de página con caja tipográfica y cuadrícula y, si se desea, una página maestra y referencias a plantillas. Cada elemento tiene un nombre o una función, por ejemplo el color «Rojo corporativo», el estilo de párrafo «Título» o el logotipo «Logotipo principal en color».
- **Tres niveles**: Cliente → Proyecto → Publicación. El CI del cliente se aplica a todo; un CI de proyecto completa o cambia elementos concretos para una campaña; una publicación (por ejemplo, la tarjeta de visita) puede volver a desviarse.
- **Bloqueos**: un elemento bloqueado no se puede cambiar ni en un nivel inferior ni en el documento.
- **Vinculado en lugar de copiado**: el documento recuerda con qué paquete y en qué versión trabaja. Si Intake cambia el CI, TANGENTA pregunta la próxima vez que se abre: «CI actualizado – ¿aplicar?».
- El documento conserva por sí mismo el estado aplicado: sigue siendo utilizable aunque no haya acceso al paquete, y los bloqueos siguen vigentes.

## Niveles y cascada {#ci-cascade}

Cada paquete de CI pertenece a un nivel y remite a su CI superior. Para un documento, TANGENTA combina los niveles de arriba abajo:

| Caso | Resultado |
|---|---|
| Un nivel inferior tiene un elemento que no existe arriba | El elemento se añade (completar). |
| Un nivel inferior tiene un elemento del mismo tipo con el mismo nombre | Sustituye al de arriba (redefinir). |
| El elemento de arriba está bloqueado | Se queda como está. La variación de abajo no se aplica; el Editor de CI la muestra en rojo con «bloqueado en … – no se aplica». |
| Un nivel prohíbe colores o fuentes ajenos al CI | La prohibición se aplica también a todos los niveles inferiores. |

Junto a cada elemento figura su **Origen**, por ejemplo «Cliente Rösterei Talwind, bloqueado» o «Proyecto Campaña de otoño (redefine Cliente)». El formato de página que recibe un documento es el del nivel más bajo.

TANGENTA busca el CI superior primero en la ubicación guardada (relativa al paquete), después en la carpeta global de CI por el nombre de archivo y, por último, por el identificador del paquete. Si falta, o si dos paquetes remiten uno a otro en círculo, TANGENTA lo indica en lugar de usar un CI a medias.

## Bloqueos y reglas {#ci-rules}

Los elementos bloqueados llevan en el documento un **candado** y no se pueden cambiar ni eliminar:

- En la ventana acoplable **Estilos**, **Redefinir**, **Cambiar nombre …** y **Eliminar** aparecen atenuados, y la información sobre herramientas indica el motivo: «Bloqueado por el CI «Nombre»». **Editar …** abre el estilo solo para consultarlo.
- En la **Paleta del documento**, los colores bloqueados llevan un pequeño candado; **Editar color …** y **Quitar de la paleta** aparecen atenuados.
- En la **barra de propiedades** (sin selección), el tamaño de papel, la anchura, la altura y la orientación vertical y horizontal aparecen atenuados si el CI bloquea el formato de página.

Lo que se intente de todos modos (por ejemplo, mediante un script) lo rechaza TANGENTA y lo indica en la barra de estado.

Cada CI define en el Editor de CI si se permiten **colores ajenos al CI** y **fuentes ajenas al CI**. Si están prohibidos:

- la selección de colores solo ofrece los colores del CI (una ventana pequeña con las muestras de color y sus nombres),
- TANGENTA rechaza los colores ajenos de la paleta de colores,
- la lista de fuentes solo muestra las fuentes del CI y las fuentes de sus estilos.

Lo que entra en el documento por otra vía (pegado, importado) lo encuentra la [comprobación de CI](#dlg-ci-check).

### Textos y objetos nuevos en el documento con CI {#ci-defaults}

En un documento con CI, lo nuevo empieza directamente dentro del CI:

- El **texto nuevo** (herramienta Texto, número de página, texto pegado) recibe el **estilo base** del CI: la fuente, el tamaño y el color de ese estilo de párrafo, y el párrafo queda vinculado al estilo. Qué estilo de párrafo es lo define el CI en el Editor de CI (**Estilo base para texto nuevo**); si no se indica, TANGENTA toma un estilo de párrafo llamado «Grundtext», «Standard», «Fliesstext» o «Text» (busca exactamente estos nombres alemanes) y, si no hay ninguno, el primer estilo de párrafo del CI.
- Si el CI prohíbe los colores ajenos, las **formas nuevas** no reciben un relleno ajeno al CI y su contorno tiene el color más oscuro del CI en lugar de negro; el texto nuevo sin color de estilo propio toma también ese color.

### Colores como referencia {#ci-color-links}

Un estilo de párrafo o un logotipo del CI puede llevar su color como **referencia** a un color del CI, p. ej. «Título» en «Rojo Talwind». Si Intake cambia el color «Rojo Talwind», después de aplicar la actualización siguen el cambio el estilo de título, todos los textos con ese estilo y cada logotipo del documento, también los que ya están colocados. Las referencias se crean así:

- **Tomar del documento actual …** convierte en referencias los colores que corresponden a un estilo de color del documento (en estilos, logotipos y la página maestra).
- Un logotipo **desde la selección del documento** remite a los colores del CI cuyo valor lleva.
- En el cuadro de diálogo de estilo, el menú del botón del color de fuente ofrece los estilos de color («Estilo de color «Nombre»»); también un color que corresponde exactamente a un estilo de color se convierte en referencia. La descripción de abajo indica entonces «Color «Nombre» (#valor)».

Lo mismo se aplica en el propio documento: si cambia un estilo de color, todos los estilos y textos que remiten a él siguen el cambio. Si mientras escribe cambia a mano el color de un texto así, en ese punto se aplica el valor nuevo y deja de haber referencia.

### Selección de color con los colores del CI {#dlg-ci-colors}

Si el CI prohíbe los colores ajenos, cualquier selección de color (relleno, contorno, color de fuente …) abre, en lugar del cuadro de diálogo de color habitual, una ventana pequeña. Arriba dice «El CI «Nombre» solo permite sus propios colores.» y, debajo, hay un botón por cada color del CI con muestra de color, nombre y valor de color (p. ej. «Rojo corporativo  #c8102e»). El color actual aparece pulsado si pertenece al CI. Haga clic en un color y confirme con **OK**; sin un color elegido, la ventana sigue abierta. **Cancelar** lo deja todo como estaba.

## El Editor de CI {#dlg-ci-editor}

**Diseño > CI > Editor de CI …** (también **Editor de CI …** en la ventana acoplable Proyecto/CI) abre el editor con el que los diseñadores o Intake crean y mantienen los paquetes de CI. Arriba están los comandos:

| Comando | Efecto |
|---|---|
| **Nuevo** | CI vacío del nivel Cliente |
| **Abrir …** | abre un paquete de CI (.vci) |
| **Guardar**, **Guardar como …** | guarda el paquete; cada vez que se guarda, la **Versión** aumenta en uno |
| **Tomar del documento actual …** | lleva al CI los colores (estilos de color y paleta del documento), los estilos de párrafo y de carácter, las fuentes de los estilos, el formato de página con caja tipográfica y cuadrícula, la página maestra y la selección como logotipo; los elementos con el mismo nombre se reemplazan |
| **Guardar firmado …** | firma con la clave privada y guarda (consulte [Firmar](#ci-signing)) |
| **Generar par de claves …** | crea una clave nueva para Intake |

Debajo, una cabecera muestra el nombre, el nivel (campo de color), la versión, el estado de la firma y el CI superior.

**Pestaña General**: nombre, nivel (Cliente, Proyecto, Publicación), descripción e identificador; **CI superior** con **Elegir …** y **Ningún CI superior**; las reglas **Colores ajenos al CI permitidos** y **Fuentes ajenas al CI permitidas**, así como el **Estilo base para texto nuevo** (consulte [Textos y objetos nuevos](#ci-defaults)); la firma y las **Claves de confianza para los niveles inferiores**.

**Pestañas Colores, Estilos, Fuentes, Logotipos, Variables de texto y Página**: a la izquierda, la lista con **Nombre**, **Valor**, **Origen** y **Bloqueo**; a la derecha, una vista previa (muestra de color, muestra de fuente, logotipo, página con caja tipográfica). Los elementos propios aparecen en negro; los heredados, en gris con su origen.

- **Nuevo …** crea un elemento. Los colores reciben un nombre y un color, los estilos abren el cuadro de diálogo de estilo habitual, las fuentes una función (p. ej. «fuente corporativa») y una familia. Un logotipo se crea **desde la selección del documento** o **desde un archivo de imagen**; en la pestaña Página se elige entre **Página y caja tipográfica**, **Página maestra** (del documento actual) y **Plantilla** (un archivo .vte).
- **Editar …** (o doble clic) cambia un elemento propio.
- **Redefinir** toma un elemento heredado en este CI para que pueda cambiarlo aquí. En un elemento bloqueado arriba, el botón aparece atenuado.
- **Quitar** elimina un elemento propio; uno heredado vuelve a aparecer después con su origen.
- La marca de la columna **Bloqueo** bloquea un elemento para todos los niveles inferiores y para los documentos.

En la pestaña **Página**, todas las medidas están en milímetros; 0 significa «sin indicar». En el documento, los márgenes se convierten en líneas guía (caja tipográfica), y lo mismo las columnas con su medianil; la cuadrícula base y la cuadrícula del documento las ajusta TANGENTA en las opciones del documento.

### Fuente de CI {#dlg-ci-font}

**Nuevo …** o **Editar …** en la pestaña **Fuentes** del Editor de CI:

| Campo | Efecto |
|---|---|
| **Función:** | para qué sirve la fuente, p. ej. «fuente corporativa» o «resalte»; vacío = el nombre de la fuente |
| **Fuente:** | la familia tipográfica (lista con búsqueda, como en la barra de propiedades) |

Sin una fuente elegida, **OK** no crea nada.

### Variable de texto {#dlg-ci-variable}

**Nuevo …** o **Editar …** en la pestaña **Variables de texto**: un texto fijo que todos los documentos del CI usan igual.

| Campo | Efecto |
|---|---|
| **Nombre:** | nombre de la variable, p. ej. «Aviso legal», «Remitente» o «Eslogan»; sin nombre, **OK** no crea nada |
| **Texto:** | el texto, también en varias líneas |

### Página y caja tipográfica {#dlg-ci-page}

**Nuevo …** en la pestaña **Página** con la opción **Página y caja tipográfica** (o **Editar …** de una página de ese tipo). Todas las medidas en mm; 0 significa «sin indicar».

| Campo | Efecto |
|---|---|
| **Nombre:** | nombre del formato de página, p. ej. «Carta A4» |
| **Anchura:**, **Altura:** | tamaño de página (como mínimo 1 mm) |
| **Margen superior:**, **Margen inferior:** | caja tipográfica arriba y abajo |
| **Margen interior (izquierdo):**, **Margen exterior (derecho):** | caja tipográfica a la izquierda (interior) y a la derecha (exterior) |
| **Columnas:** | número de columnas de la caja tipográfica (de 1 a 12) |
| **Medianil:** | hueco entre las columnas |
| **Cuadrícula base:** | distancia entre las líneas base |
| **Primera línea base:** | dónde está la primera línea base |
| **Cuadrícula del documento:** | separación de la cuadrícula del documento |

En el documento, los márgenes y las columnas se convierten en líneas guía (caja tipográfica).

### Tomar del documento actual {#dlg-ci-take-over}

**Tomar del documento actual …**, en la barra del Editor de CI, lleva al CI elementos del documento que está abierto. Los elementos con el mismo nombre se reemplazan. Los números entre paréntesis indican cuántos contiene el documento.

| Campo | Efecto | Predeterminado |
|---|---|---|
| **Colores (estilos de color y paleta del documento, n)** | todos los estilos de color y los colores de la paleta del documento | activado si los hay |
| **Estilos de párrafo y de carácter (n)** | todos los estilos de párrafo y de carácter | activado si los hay |
| **Fuentes de los estilos** | las fuentes que usan estos estilos, como fuentes de CI | como los estilos |
| **Formato de página, caja tipográfica y cuadrícula** | formato de página, caja tipográfica y cuadrícula del documento | activado |
| **Página maestra** | los objetos de la página maestra | desactivado |
| **Selección como logotipo (n objeto(s))** y nombre (predeterminado «Logotipo principal») | los objetos seleccionados como logotipo; solo si hay algo seleccionado | desactivado |

**Aplicar** lleva al CI todo lo marcado de una vez. Los colores de los estilos, los logotipos y la página maestra que corresponden a un estilo de color del documento pasan al CI como [referencia](#ci-color-links) y siguen así cualquier cambio posterior del color.

## Firmar {#ci-signing}

Los bloqueos protegen contra los descuidos. Contra la intención solo protege la **firma**: Intake firma el paquete con una clave privada, y TANGENTA rechaza cualquier paquete firmado que se haya modificado después, ya sea un color, un estilo o un logotipo.

1. **Generar par de claves …**: introduzca un nombre para la firma (p. ej. «Intake Ejemplo S.A.») y guarde la **clave privada** como archivo (.vcikey). Este archivo se queda en Intake; nunca forma parte del paquete de CI ni va a una unidad de red compartida por todos. La **clave pública** queda después en el portapapeles, junto con su huella digital.
2. Intake entrega la clave pública a TI, que la introduce como `TrustedCiKeys` (consulte [Carpeta global de CI](#ci-global-folder)).
3. **Guardar firmado …** y elija el archivo de clave. Después, la pestaña General muestra «Firmado por … el …» con la huella digital y si la clave es conocida.

Si una agencia puede mantener ella misma el CI del proyecto, Intake introduce la clave pública de la agencia en el CI del cliente, en **Claves de confianza para los niveles inferiores**. Los paquetes inferiores firmados con esta clave se consideran entonces de confianza.

| Paquete | sin directiva | con `RequireSignedCi = 1` |
|---|---|---|
| sin firmar | permitido | rechazado |
| firmado, clave conocida | permitido | permitido |
| firmado, clave desconocida | permitido («clave desconocida») | rechazado |
| firmado y modificado después | **rechazado** | **rechazado** |

Quien modifica un paquete firmado y lo guarda sin clave elimina con ello la firma.

## Carpeta global de CI para TI {#ci-global-folder}

Lo mejor es tener los CI de los clientes en un lugar central, por ejemplo en una unidad de red en la que solo Intake pueda escribir. TANGENTA busca allí al vincular y al crear proyectos, y encuentra allí también los CI superiores cuya ruta guardada ya no es correcta. La carpeta se ajusta en **Herramientas > Opciones … > Global > Plantillas**, en la sección **Paquetes de CI para todos los usuarios (global)**; vacía, significa la carpeta `CI` junto a la carpeta global de plantillas, en Windows `C:\ProgramData\Tangenta\CI`.

TI puede fijar la carpeta y las reglas de firma en los mismos lugares que la [carpeta de plantillas](12-dateien.md#template-folders):

| Clave | Valor | Significado |
|---|---|---|
| `GlobalCiFolder` | texto | carpeta global de CI |
| `GlobalCiFolderHasPriority` | `1` | la carpeta se aplica siempre; el campo de las opciones queda bloqueado |
| `TrustedCiKeys` | texto | claves públicas de Intake, separadas por coma, punto y coma o espacio |
| `RequireSignedCi` | `1` | solo paquetes firmados con una clave conocida |

- **Windows**: en `HKLM\Software\TANGENTA` (directiva de grupo o archivo .reg); `GlobalCiFolderHasPriority` y `RequireSignedCi` como DWORD.
- **Linux**: en `/etc/tangenta/tangenta.ini`, en la sección `[Ci]`; si allí hay una carpeta, es obligatoria sin más indicaciones.
- **macOS**: en el perfil o en `ch.tangenta.Tangenta.plist`, claves en el nivel superior.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/firma/ci
TrustedCiKeys=Base64-Schlüssel-von-Intake
RequireSignedCi=1
```

## Proyectos {#ci-projects}

Un proyecto es una carpeta con el archivo `project.json`, un CI propio y las subcarpetas **Dokumente** (documentos), **Bilder** (imágenes) y **Ausgabe** (salida):

```
Campaña de otoño 2027/
  project.json
  CI/Campaña de otoño 2027.vci    CI del proyecto (hereda del CI del cliente)
  Dokumente/
  Bilder/
  Ausgabe/
```

### Nuevo proyecto {#dlg-new-project}

**Archivo > Nuevo proyecto …** pide el **Nombre**, la **Ubicación** (predeterminada: «TANGENTA-Projekte» en Documentos) y el **CI del cliente** (de la carpeta global de CI, «Otro archivo …» o «(sin CI del cliente)»). **Crear** crea la carpeta con todo su contenido y un CI de proyecto vacío que lo hereda todo del CI del cliente. **Archivo > Abrir proyecto …** abre un proyecto existente mediante su `project.json`.

Mientras haya un proyecto abierto:

- cada **documento nuevo** recibe el CI del proyecto, también un documento nuevo **desde una plantilla**;
- **Guardar como** propone la carpeta **Dokumente** del proyecto;
- la ventana acoplable Proyecto/CI muestra los documentos del proyecto.

**Archivo > Compartir como PDF …**, **Archivo > Exportar …** y **Archivo > Publicar en la web: HTML …** proponen, para un documento de la carpeta del proyecto, la carpeta **Ausgabe** (salidas) del proyecto con el nombre del documento (p. ej., «Folleto otoño.pdf»), aunque el proyecto no esté abierto en ese momento.

### Ventana acoplable Proyecto/CI {#docker-project-ci}

**Ventana > Ventanas acoplables > Proyecto/CI** (o **Diseño > CI > Ventana acoplable Proyecto/CI**):

- Arriba, el proyecto abierto con los botones **Nuevo proyecto …**, **Abrir proyecto …** y **Cerrar proyecto**; debajo, los documentos (un doble clic los abre), **Nuevo documento** y **Carpeta** (abre la carpeta del proyecto en el administrador de archivos).
- Debajo, el CI del documento activo con nombre, nivel, versión y la cadena («Rösterei Talwind → Campaña de otoño 2027»), con **Vincular …**, **Editor de CI …** y **Comprobar …**. Si el documento aún no está vinculado, aparece allí el CI del proyecto.
- Los elementos, ordenados por tipo, cada uno con vista previa, **Origen** y candado.

Un doble clic usa un elemento: un **color** rellena la selección, un **estilo** se asigna, una **fuente** se aplica al texto seleccionado, una **variable de texto** se inserta en el cursor (para ello, haga clic en el texto con la herramienta Texto), un **logotipo** se coloca en el centro de la página y una **plantilla** se abre como documento nuevo. Los logotipos y los colores también se pueden arrastrar al área de dibujo.

Un doble clic en un **estilo de párrafo o de carácter** mientras escribe con la herramienta Texto se aplica al párrafo que contiene el cursor o a los caracteres seleccionados; en caso contrario, a los textos seleccionados. Las variables de texto y los campos del párrafo siguen siendo variables. Después de cada doble clic, el área de dibujo vuelve a estar lista: siga escribiendo directamente.

Una variable de texto del CI sigue siendo una variable en el texto: si Intake cambia el aviso legal, este cambia en todos los documentos después de aplicar la actualización. Mientras escribe, en su lugar aparece su nombre entre comillas angulares, p. ej. «‹Aviso legal›»; la revisión ortográfica no comprueba estos marcadores de posición.

## Vincular un documento a un CI {#dlg-ci-link}

Sin proyecto, usted mismo vincula un documento: **Diseño > CI > Vincular CI …** muestra los paquetes de la carpeta global de CI con nivel, versión y ubicación; **Otro archivo …** elige un paquete de otro lugar. Debajo de la lista figura la cadena del paquete elegido con el número de elementos y de bloqueados. **Vincular** aplica el CI en un solo paso de deshacer:

- Los estilos de párrafo, de carácter y de color del CI sustituyen a los estilos del documento con el mismo nombre; los textos con estos estilos los siguen.
- Los colores del CI aparecen al principio de la paleta del documento.
- El formato de página se aplica a todas las páginas; los márgenes y las columnas se convierten en líneas guía y se ajusta la cuadrícula base.
- Una página maestra del CI pasa a ser la capa «CI: …» situada más abajo en la página maestra (bloqueada si el elemento está bloqueado en el CI).

La referencia al paquete se guarda de forma relativa al documento; así sigue siendo válida si mueve toda la carpeta del proyecto. **Diseño > CI > Desvincular CI** separa el documento del CI: los estilos y los colores se conservan como propios; los bloqueos y las actualizaciones desaparecen.

## Actualizar CI {#ci-update}

Al abrir un documento vinculado, TANGENTA vuelve a leer el paquete (y sus CI superiores). Si hay un estado más reciente, sobre el área de dibujo aparece la barra **CI actualizado – ¿aplicar?**. Indica el CI de la cadena que ha cambiado, con sus versiones, p. ej. «Rösterei Talwind (Cliente), versión 1 → 2», aunque el documento esté vinculado al CI del proyecto, y el número de cambios:

- **Aplicar** actualiza los estilos, los colores y el formato de página al nuevo estado (un paso de deshacer). Un color de CI que ya no existe en esa forma (p. ej., el antiguo Rojo Talwind) desaparece de los colores propios de la paleta del documento; si un objeto todavía lo usa, aparece entre los colores usados.
- **Cambios …** muestra el resumen: cada cambio como **Nuevo**, **Modificado** o **Eliminado**, con el valor anterior y el posterior.
- **Más tarde** oculta la barra; el documento conserva su estado. **Diseño > CI > Actualizar CI** vuelve a preguntar en cualquier momento.

### Resumen de los cambios {#dlg-ci-update}

**Cambios …** en la barra abre la ventana **CI actualizado**. Arriba figura «Modificado:» con cada CI modificado de la cadena y sus versiones (p. ej. «Rösterei Talwind (Cliente), versión 1 → 2»); debajo, el CI al que está vinculado el documento y el número de cambios. La lista muestra para cada cambio:

| Columna | Contenido |
|---|---|
| **Cambio** | **Nuevo**, **Modificado** o **Eliminado** |
| **Elemento** | qué color, qué estilo, qué fuente o qué formato de página |
| **Antes**, **Después** | el valor anterior y el nuevo |

**Aplicar** actualiza los estilos, los colores y el formato de página del documento al nuevo estado (un paso de deshacer); **Más tarde** cierra la ventana sin cambiar nada.

Si falta el paquete o TANGENTA lo rechaza (modificado, clave desconocida), la barra lo indica y el documento sigue trabajando con el estado guardado. Un elemento que se ha eliminado del CI se conserva en el documento como estilo propio.

## Comprobación de CI {#dlg-ci-check}

**Diseño > CI > Comprobación de CI …** (o **Comprobar …** en la ventana acoplable) enumera todos los colores y fuentes del documento que el CI prohíbe: colores de relleno, colores de contorno, colores de texto y fuentes, cada uno con página y objeto («Texto», «Curva», «Rectángulo» o el nombre del objeto). La ventana permanece abierta junto al documento: **Ir a** (o doble clic) cambia a la página y selecciona el objeto, usted lo corrige y hace clic en **Volver a comprobar**. TANGENTA no comprueba las imágenes; sus colores forman parte de la imagen.

Solo se indica lo que se ve. El relleno de un texto cuyos caracteres tienen todos un color propio, un texto vacío o un contorno de anchura 0 no aparecen en la lista.

Antes de **Archivo > Compartir como PDF …**, TANGENTA comprueba por sí mismo. Si hay infracciones, aparece la misma lista como advertencia: **Exportar de todos modos** escribe el PDF; **Cerrar** cancela. **Ir a** también cancela la exportación y selecciona el objeto («Exportación cancelada» en la barra de estado); después de corregir, vuelva a exportar.

## Paso a paso {#ci-howto}

### Si quiero poner el CI de la empresa a disposición de todos los empleados, procedo así {#ci-howto-company}

1. Abra un documento modelo con los colores corporativos (como estilos de color), los estilos de párrafo, el logotipo y el formato de página, y seleccione el logotipo.
2. **Diseño > CI > Editor de CI …**, **Tomar del documento actual …**, marque todo, **Selección como logotipo** con el nombre «Logotipo principal en color», **Aplicar**.
3. En la pestaña **General**, introduzca el nombre y el nivel **Cliente**; si hace falta, desactive **Colores ajenos al CI permitidos** y **Fuentes ajenas al CI permitidas**.
4. En las pestañas, bloquee los elementos obligatorios (logotipo, colores corporativos, estilo de título, aviso legal) con la marca **Bloqueo**.
5. **Generar par de claves …** (solo una vez) y después **Guardar firmado …** en la carpeta global de CI, por ejemplo `\\server\ci\Muster AG.vci`.
6. TI introduce `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (la clave pública del paso 5) y, si se desea, `RequireSignedCi = 1` (consulte [Carpeta global de CI](#ci-global-folder)).

### Si quiero crear un proyecto con el CI del cliente, procedo así {#ci-howto-project}

1. **Archivo > Nuevo proyecto …**, introduzca el nombre (p. ej. «Campaña de otoño 2027») y la ubicación, elija en **CI del cliente** el paquete del cliente, **Crear**.
2. La ventana acoplable **Proyecto/CI** se abre con el proyecto.
3. **Nuevo documento** en la ventana acoplable (o **Archivo > Nuevo**): el documento tiene de inmediato los estilos, los colores y el formato de página del cliente.
4. Guardar: TANGENTA propone la carpeta **Dokumente** del proyecto.

### Si una publicación debe desviarse del CI, procedo así {#ci-howto-publication}

1. **Diseño > CI > Editor de CI …**, **Nuevo**; en la pestaña **General**, el nombre (p. ej. «Tarjeta de visita») y en **CI superior** > **Elegir …** el CI del proyecto en la carpeta `CI` del proyecto. El nivel pasa a ser **Publicación**.
2. En la pestaña **Página**, **Nuevo …** > **Página y caja tipográfica …** con 85 × 55 mm; cambie un elemento heredado con **Redefinir** y añada uno nuevo con **Nuevo …**. Los elementos bloqueados del cliente no se pueden redefinir.
3. **Guardar como …** en la carpeta `CI` del proyecto.
4. En el documento, **Diseño > CI > Vincular CI …**, **Otro archivo …**, elija el paquete nuevo, **Vincular**.

Si el proyecto en su conjunto debe desviarse (por ejemplo, un color otoñal en lugar del color de acento), haga clic en **Editor de CI …** en la ventana acoplable: abre el CI al que está vinculado el documento o el CI del proyecto. Allí redefina el color de acento y guarde.

### Si quiero cambiar el CI y actualizar los documentos, procedo así {#ci-howto-update}

1. **Diseño > CI > Editor de CI …**, **Abrir …** el paquete, cambie, añada o quite elementos.
2. **Guardar** o **Guardar firmado …**: la versión aumenta en uno.
3. Cada documento que usa el CI muestra la próxima vez que se abre **CI actualizado – ¿aplicar?**. Con **Cambios …** verá qué es nuevo, qué ha cambiado o qué se ha eliminado; **Aplicar** actualiza el documento.
4. Después, **Diseño > CI > Comprobación de CI …** para ver si en el documento todavía hay colores o fuentes que el CI ya no permite.
