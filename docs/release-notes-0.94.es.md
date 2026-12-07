## TANGENTA 0.94

TANGENTA 0.94 está dedicada a los **documentos de más de una página**: **documentos multilingües** con traducción por
IA, una **vista de libro** que muestra su folleto como un cuadernillo sobre la mesa, todo lo necesario para **documentos
largos** (índice, notas al pie, referencias cruzadas, encabezados, composición tipográfica cuidada), **156 plantillas**
con campos de fecha y un nuevo **diálogo de estilo**. Los trazos artísticos ahora **observan antes de dibujar**, la IA
puede **ampliar imágenes** y **dibujar por usted**, los documentos de **ThurWiki, SharePoint o WebDAV** se abren y se
guardan de vuelta, y TANGENTA se instala como lo desean los departamentos de TI en **Windows, macOS y Linux**, ahora
también como **RPM** y con la **ayuda en siete idiomas**.

### Novedad: documentos multilingües
- **Versiones de idioma por página**: añada idiomas a un documento; cada página existe una vez por idioma y comparte
  imágenes y maquetación con el original.
- **Traducir con IA**: una página o todo el documento, conservando fuentes, estilos y maquetación.
- **Qué ha cambiado en el original**: el texto modificado se marca (comparación de palabras con flechas) y solo se
  vuelven a traducir las partes modificadas.
- **Idiomas lado a lado** en pantalla y en la vista de libro; PDF e impresión de un idioma o de todos.
- Selector de idioma en la parte inferior de la ventana: una píldora con código y nombre; la lista muestra el estado de
  cada idioma.

### Novedad: vista de libro
- El documento como un **cuadernillo sobre la mesa**: portada a la derecha, pase las páginas con la **esquina doblada**,
  dobles páginas como un todo, objetos que cruzan el lomo.
- La **mesa es un escritorio**: los bocetos y las notas junto al cuadernillo permanecen visibles, nunca se imprimen y se
  quedan donde están al pasar la página.
- **Preparar para imprenta**: el cuadernillo como pliegos de imprenta para encuadernación a caballete, con sangrado y
  marcas de corte.

### Novedad: documentos largos
- **Variables de texto**: número de página, número de páginas («página 3 de 12»), **encabezados** a partir de un estilo
  de párrafo, fecha y nombre de archivo; se actualizan solos.
- **Índice** a partir de estilos de párrafo, con niveles, **puntos de relleno** y números de página que se mantienen al
  día; última tabulación alineada a la derecha en el borde con caracteres de relleno (listas de precios, menús).
- **Notas al pie** en la parte inferior del marco de texto, con numeración continua, y **referencias cruzadas** («véase
  la página 12»).
- Se evitan las **viudas y huérfanas**, también una sola palabra en la última línea de un párrafo.
- **Cuadrícula de línea base por estilo de párrafo** como en InDesign; **Texto > Insertar** y el menú contextual mientras
  escribe ofrecen campos, notas al pie y referencias cruzadas.
- Nuevo **diálogo de estilo** para estilos de párrafo y de carácter, con «Estilo del párrafo siguiente», inspirado en
  Word: pestañas para fuente y para espaciado y sangrías, interlineado 1/1,5/2 con un solo clic.

### Novedad: plantillas
- Las **plantillas (.vte)** funcionan como las plantillas de Word: al abrir una se obtiene un documento nuevo sin título;
  al guardar nunca se sobrescribe la plantilla.
- **156 plantillas** en 15 categorías (folletos, invitaciones, tarjetas de visita, calendarios, catálogos, cartas, menús,
  vales y certificados, carteles, etiquetas, redes sociales y más) con imágenes de vista previa y **226 familias
  tipográficas libres**.
- **Elegir fuentes** (Windows): el instalador coloca las fuentes incluidas en la carpeta del programa y al final abre
  una selección por grupos con vista previa de todos los estilos; se instalan para todos los usuarios o solo para
  usted. Más adelante en **Herramientas > Instalar fuentes**, también para quitarlas. Las plantillas se ven
  correctamente en TANGENTA aunque sus fuentes no estén instaladas.
- Los **campos de fecha** como `[DD]. [MMM] [YYYY]` o `[YYYY+1]` se rellenan con la fecha de hoy al abrir una plantilla,
  en el idioma de la página.
- **Carpetas de plantillas globales y propias**: el departamento de TI puede definir una carpeta compartida (también una
  unidad de red) en Windows (registro/GPO), Linux (`/etc/tangenta/tangenta.ini`) y macOS (perfil de configuración) y
  bloquearla si lo desea.
- **Miniaturas en el Explorador** para archivos .vek y .vte en Windows.

### Novedad: dibujo, imágenes e IA
- **Los trazos artísticos observan antes de dibujar**: un modelo de profundidad y el motivo deciden qué se dibuja con
  detalle y qué solo se insinúa. **Lápiz y carboncillo** adoptan la textura de dibujos reales mediante transferencia de
  estilo; el **impresionismo de Monet** pinta a la manera de «Impression, soleil levant» con los colores de su foto.
- **Dibujar con IA** como segunda opinión junto a los trazos artísticos, con controles deslizantes por estilo.
- **Ampliar la imagen con IA**: rellenar un marco, ampliar hasta el borde de la página incluido el sangrado, a una
  relación de aspecto elegida o libremente; el resultado se alinea con el original y las uniones se igualan.
- **Imágenes como máscaras**: las imágenes recortadas recortan o perforan otros objetos con su motivo, no con el
  rectángulo de la imagen; **Recortar e Intersección con margen** (p. ej. texto sobre una forma con 2 mm de aire
  alrededor de las letras).
- **Ventana acoplable Ajustes** para color y tono, que actúa sobre todos los objetos seleccionados en un solo paso de
  deshacer; **paleta del documento** en la parte inferior con sus propios colores.
- **Pegar celdas de Excel o Calc**: se reconocen como tabla; en tablas con formato, solo los valores.
- Marcadores de posición de **combinar correspondencia** entre llaves: `{Name}`.
- Las sombras en perspectiva de las imágenes recortadas empiezan en los pies.

### Novedad: trabajar con documentos
- **Edite documentos de ThurWiki, SharePoint o WebDAV** y guárdelos de vuelta, con bloqueo, para que dos personas no
  se sobrescriban mutuamente.
- **Trabajar sin documento**, un indicador de carga en lugar de una página vacía y el progreso de cada tarea larga.
- El **texto artístico** conserva su anclaje: el texto centrado crece hacia ambos lados al escribir, el texto alineado a
  la derecha hacia la izquierda.
- **Ajuste**: al escalar proporcionalmente desde una esquina, la esquina se ajusta a las líneas guía; la herramienta
  Forma ajusta nodos, puntos de control y marcos de imagen; con Ctrl (solo horizontal/vertical), la dirección libre se
  sigue ajustando.
- **Edición > Deseleccionar**; tamaño de la interfaz del 70 % y del 75 % para pantallas 4K con un escalado del sistema
  elevado.

### Idiomas
- La **ayuda** está ahora disponible en alemán, inglés, francés, italiano, español, portugués (Brasil) y chino
  (simplificado), con 17 capítulos cada una y los mismos nombres de menús y diálogos que el programa.
- Todos los mensajes del programa están traducidos, incluidas las descripciones que recibe el asistente de IA para sus
  herramientas; el portugués es siempre portugués de Brasil.

### Instalación y distribución
- **Windows**: nuevo instalador en siete idiomas, como instalador en línea (descarga los modelos de IA) e instalador
  sin conexión (modelos incluidos). El **MSI** contiene los modelos de IA y acepta `MODELS=All|None|Drawing|Matting` y
  `FONTS=Default|All|None|Ask|Sans,Serif,Display,Script,Mono,Decorative,Historic`.
- **macOS**: además de la imagen de disco, un **paquete de instalación (.pkg)** en el que usted elige plantillas, fuentes
  y modelos de IA; instalación silenciosa para TI con `installer`.
- **Linux**: paquetes para Debian y Ubuntu, ahora también **RPM** para Fedora 43, AlmaLinux/Rocky Linux/RHEL 9 y 10 y
  openSUSE Tumbleweed y Leap 16. Las plantillas, las fuentes y los modelos de IA se entregan como paquetes separados
  (`tangenta-templates`, `tangenta-fonts`, `tangenta-models`) que se instalan junto con el programa de forma
  predeterminada.
- **Flatpak** en dos variantes: con plantillas, fuentes y transferencia de estilo, o además con todos los modelos de IA
  para equipos sin acceso a Internet.

### Correcciones
- **Texto en trayecto tras copiar**: los archivos con números de objeto duplicados (p. ej. procedentes de scripts)
  trasladaban el texto en trayecto a otro objeto, incluso en otra página. TANGENTA repara ahora estos archivos al
  abrirlos y lo notifica; las copias hechas con Duplicar, Pegar o Duplicar página siguen su propio trayecto, clon o
  conector copiado.
- **Pantallas 4K**: las fotos grandes se mostraban incompletas al hacer zoom (faltaba una franja abajo o en un lateral)
  y se cargaban con una resolución innecesariamente alta.
- Exportación PDF/A en Fedora y RHEL, el asistente de recorte con fuentes del sistema anchas, la negrita con fuentes
  variables, los nombres de fuente con un grosor («Sniglet ExtraBold»).
- Exportación PDF en el formato de página exacto; SuperTrace conserva el texto pequeño en su propio color.
- Muchas correcciones detectadas al grabar los vídeos tutoriales y en las pruebas automáticas de la versión, que ahora
  también se ejecutan en cada distribución de Linux compatible y en una pantalla 4K simulada.

### Paquetes
| Archivo | Sistema |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Windows 10/11, asistente de instalación, descarga los modelos de IA (`/quiet`, `/passive`) |
| `TANGENTA-0.94-x64-setup-offline.exe` | Windows 10/11, asistente de instalación con los modelos de IA incluidos |
| `TANGENTA-0.94-x64.msi` | Windows, distribución en red (`msiexec /i … /qn MODELS=… FONTS=…`) |
| `TANGENTA-0.94-macos.pkg` | macOS 13 o posterior, instalador con plantillas, fuentes y modelos de IA a elegir |
| `TANGENTA-0.94-macos.dmg` | macOS 13 o posterior, solo el programa |
| `tangenta_0.94-1.debian13_amd64.deb` etc. | Debian 12/13, Ubuntu 24.04/26.04, además `tangenta-templates`, `tangenta-fonts`, `tangenta-models` |
| `tangenta-0.94-1.fc43.x86_64.rpm` etc. | Fedora 43, AlmaLinux/Rocky/RHEL 9 y 10, openSUSE Tumbleweed/Leap 16, además los tres paquetes adicionales |
| `TANGENTA-0.94-x86_64.flatpak` | cualquier sistema Linux con Flatpak |
| `TANGENTA-0.94-x86_64-models.flatpak` | lo mismo con todos los modelos de IA |

Las **funciones de IA** requieren su propia clave de API (OpenAI o Google Gemini para editar y ampliar imágenes,
cualquier proveedor compatible para traducir) o una suscripción a Claude para el asistente; los costes los factura el
proveedor.

**macOS:** la versión para Mac aún no está notarizada por Apple. En el primer inicio, abra *Ajustes del Sistema →
Privacidad y seguridad* y haga clic en *Abrir igualmente*, o ejecute
`xattr -dr com.apple.quarantine /Applications/TANGENTA.app`.

**Windows:** los paquetes aún no están firmados. Si Windows muestra «Windows protegió su PC», haga clic en
*Más información* → *Ejecutar de todas formas*.

Sumas de verificación: `SHA256SUMS-0.94.txt` (`sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`).

### Una alternativa gratuita a CorelDRAW
¿Busca una **alternativa gratuita a CorelDRAW** para Windows, macOS o Linux? TANGENTA funciona como están acostumbrados
los usuarios de CorelDRAW (menús, atajos de teclado, ventanas acoplables, SuperClip al estilo de PowerClip, SuperTrace al
estilo de PowerTRACE), abre archivos **CDR y CMX** y va mucho más allá: documentos multilingües con traducción por IA,
una vista de libro, 3D real con trazado de rutas, un asistente de IA que dibuja vectores en su documento, edición de
imágenes con IA y eliminación local del fondo, tablas con importación desde Excel, y todo ello gratuito y de código
abierto bajo la GPL.

*CorelDRAW, PowerClip y PowerTRACE son marcas comerciales de Corel Corporation. TANGENTA es un proyecto independiente y
no está afiliado a Corel Corporation ni cuenta con su respaldo.*
