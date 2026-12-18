# Preguntas frecuentes

Aquí encontrará respuestas a preguntas habituales y ayuda cuando algo no funciona como se esperaba.

## Instalación e inicio

### Windows muestra «Windows protegió su PC»

Los paquetes de instalación de TANGENTA aún no están firmados. Por eso, Windows SmartScreen muestra una advertencia la primera vez que ejecuta el programa de instalación.

1. En el mensaje, haga clic en **Más información**.
2. Haga clic en **Ejecutar de todas formas**.

Descargue TANGENTA solo de https://tangenta.ch o de la página de GitHub del proyecto. Puede usar el archivo `SHA256SUMS-<version>.txt` para comprobar que el archivo descargado no se ha modificado.

### macOS no abre TANGENTA

La versión para Mac aún no ha sido notarizada por Apple. Por eso, macOS rechaza el primer inicio.

1. Abra **Ajustes del Sistema > Privacidad y seguridad**.
2. Desplácese hacia abajo y haga clic en **Abrir igualmente**, junto al aviso sobre TANGENTA.

Como alternativa, elimine el atributo de cuarentena en el Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Después, TANGENTA se inicia con normalidad. La instalación se describe en el capítulo [Primeros pasos](01-erste-schritte.md).

### La interfaz aparece en un idioma incorrecto

TANGENTA sigue el idioma de su sistema; si no admite ese idioma, aparece en inglés. Elija el idioma en **Ver > Idioma** (en alemán: Ansicht > Sprache). El cambio se aplica la próxima vez que inicie el programa. Consulte [Personalizar](13-anpassen.md).

### Los iconos y las barras son demasiado pequeños o demasiado grandes

Establezca otro nivel en **Ver > Tamaño de la interfaz** (70% a 200%) o elija «Ajustar al tamaño de pantalla». El cambio se aplica después de reiniciar.

### ¿Cómo me entero de las nuevas versiones?

**Ayuda > Buscar nueva versión …** consulta en GitHub (`api.github.com`) la versión más reciente. Si la opción «Buscar nuevas versiones al iniciar» de **Herramientas > Opciones > Espacio de trabajo > General** está activada, TANGENTA lo comprueba cada vez que se inicia. Solo se envía la versión del programa; como en cualquier consulta, GitHub ve su dirección IP. Si TANGENTA busca por sí mismo se elige en el instalador; sin esta elección, TANGENTA pregunta una vez tras el primer inicio (véase [Nuevas versiones](01-erste-schritte.md#setup-updatecheck)). **Ayuda > Acerca de TANGENTA …** muestra la versión instalada.

### ¿Cómo cambio más adelante las fuentes, las plantillas o los modelos de IA? (Windows)

Abra **Configuración > Aplicaciones > TANGENTA > Modificar** y elija **Cambiar** en el instalador. Las pestañas **Modelos IA**, **Fuentes** y **Plantillas** muestran lo que está instalado; marque o desmarque las casillas y haga clic en **Aplicar**. Si el instalador no guardó ninguna copia de sí mismo, pide el instalador de la versión instalada o lo descarga. Consulte [Cambiar, reparar o quitar más adelante](01-erste-schritte.md#setup-maintenance).

## IA

### El campo de acceso a IA aparece atenuado

Esto afecta al cuadro de diálogo **Mapas de bits > Optimizar imagen con IA …**. La selección del acceso y el botón de solicitud aparecen atenuados, y debajo pone «Aún no hay un acceso IA adecuado.».

Causa: solo ha configurado el acceso «Claude (suscripción mediante Claude Code)». Este acceso funciona con el Asistente de IA, pero no puede transmitir imágenes. La edición de imágenes requiere un acceso con su propia clave de API:

- Para «La IA edita la imagen», un acceso a OpenAI o Google Gemini.
- Para «La IA sugiere valores para los controles», cualquier acceso con clave de API (por ejemplo Claude, OpenAI, Gemini u Ollama).

Para configurar uno:

1. En el cuadro de diálogo, haga clic en **Configurar …**. Se abre **Herramientas > Opciones > Global > IA**.
2. Haga clic en **Nuevo …**, elija el proveedor e introduzca su clave de API.
3. Compruebe el acceso con **Probar** y cierre las opciones con OK.

El proveedor le factura según el uso. Encontrará los detalles en los capítulos [Asistente de IA](09-ki.md#dlg-ai-accounts) y [Mapas de bits](08-bitmaps.md#dlg-ai-image).

> **Consejo:** El recorte local en el **Asistente de recorte** (**Recortar con IA**, «Local, al píxel (sin conexión)») no requiere ningún acceso a IA.

### El Asistente de IA indica que Claude Code no está instalado o que no se ha iniciado sesión

El acceso «Claude (suscripción mediante Claude Code)» utiliza el programa Claude Code con su suscripción a Claude (Pro o Max).

1. Instale Claude Code (claude.com/claude-code).
2. Abra **Herramientas > Opciones > Global > IA**, seleccione el acceso y haga clic en **Iniciar sesión**. El inicio de sesión se realiza en una ventana aparte y en el navegador.
3. A continuación, haga clic en **Probar**.

Si TANGENTA no encuentra Claude Code, introduzca la ruta en el campo «Ruta de Claude Code:». Si el campo está vacío, TANGENTA la busca por sí mismo (PATH, npm, `~/.local/bin`).

[Vídeo: Configurar y usar la IA en TANGENTA: logotipo, texto y foto a petición](https://www.youtube.com/watch?v=38FLp_RBsBg)

### ¿Puedo deshacer lo que ha cambiado la IA?

Sí. Un solo `Ctrl+Z` deshace todo lo que el Asistente de IA cambia en una respuesta. Si no quiere que haga cambios, desmarque la casilla «puede modificar» en la ventana de IA. El valor predeterminado para ello se encuentra en **Herramientas > Opciones > Global > IA**: «La IA puede modificar el documento (valor predeterminado en la ventana de IA)».

## Imágenes

### El recorte local indica «No se encontró ONNX Runtime»

El recorte local requiere la biblioteca ONNX Runtime (versión 1.16 o posterior). A partir de la versión 0.93, está incluida en los paquetes para Windows, Linux (.deb y Flatpak) y Mac con Apple silicon. Si aun así falta, TANGENTA indica: «No se encontró ONNX Runtime.». Esto afecta a:

- **Mac con procesador Intel**: el paquete oficial de ONNX Runtime no incluye una compilación para ellos. Instale ONNX Runtime usted mismo, por ejemplo mediante Homebrew, de modo que se pueda encontrar `libonnxruntime.dylib`.
- **Versiones compiladas por usted**: instale ONNX Runtime mediante su gestor de paquetes de modo que se pueda encontrar `libonnxruntime.so.1`.
- **Otra ubicación**: establezca la variable de entorno `VEK_ONNXRUNTIME` con la ruta completa de la biblioteca antes de iniciar TANGENTA.

El Asistente de recorte y la edición de imágenes con IA también funcionan sin ONNX Runtime.

La primera vez que utiliza el recorte local, TANGENTA descarga además una vez el modelo de recorte (unos 224 MB) y se lo pregunta antes. Consulte [Mapas de bits](08-bitmaps.md#dlg-cutout).

### No se pueden abrir archivos EPS o PostScript

Para los archivos EPS, PS y AI antiguos, TANGENTA utiliza el programa Ghostscript. Está incluido en los paquetes para Windows. En Linux y macOS, instale Ghostscript usted mismo, por ejemplo con `sudo apt install ghostscript` o mediante Homebrew. Si TANGENTA indica «No se pudo iniciar Ghostscript.», falta o no está en la ruta de búsqueda.

### Quitar el fondo o aumentar la resolución tarda mucho

Estos modelos de IA calculan en su equipo. En una tarjeta gráfica son muchas veces más rápidos que en el procesador. Compruebe en **Herramientas > Opciones > Global > IA** el campo **Tarjeta gráfica para los modelos de IA:**; **Automático** usa la tarjeta dedicada con más memoria (consulte [Tarjeta gráfica para los modelos de IA](09-ki.md#ai-gpu)). Si la barra de estado indica que un modelo sigue calculando en el procesador, la memoria de la tarjeta no basta para ese modelo. En **Aumentar resolución con IA**, sin tarjeta gráfica elija **Rápido**: es unas diez veces más rápido que **Máxima calidad (fotos)**.

### Una captura de pantalla pegada es más pequeña de lo esperado

TANGENTA reduce al tamaño de la página las imágenes grandes del portapapeles al pegarlas. Escale después la imagen al tamaño que desee. Consulte [Portapapeles](02-oberflaeche.md#clipboard).

## Manejo

### Una tecla como Space o las teclas de flecha no funciona

Estas teclas solo funcionan cuando el área de dibujo tiene el foco. Si el cursor está en un campo de la barra de propiedades o de una ventana acoplable, la tecla pertenece a ese campo. Haga clic una vez en el área de dibujo y vuelva a intentarlo.

Mientras escribe texto, las teclas también pertenecen a la herramienta Texto. Cambie primero a la herramienta Selección.

### Faltan menús, herramientas y ventanas acoplables

Probablemente está trabajando en la perspectiva «Sencillo». Solo muestra menús cortos, la barra lateral y la barra contextual. Haga clic en el botón **Sencillo**, arriba a la derecha junto a los menús, y elija **Avanzado**, o haga clic en un menú en **Todos los comandos: cambiar a «Avanzado»**. Su documento no cambia. Por cierto, los atajos de teclado funcionan en ambas perspectivas. Consulte [Trabajar de forma sencilla](21-einfach.md#simple-perspectives).

### Ha desaparecido una ventana acoplable

Vuelva a mostrarla mediante **Ventana > Ventanas acoplables**. Si hay varias ventanas acoplables apiladas como pestañas, haga clic en la pestaña vertical del borde derecho.

### Un campo de las opciones aparece atenuado

Los campos atenuados corresponden a funciones que TANGENTA aún no tiene. Su información sobre herramientas dice «Disponible en una versión posterior de TANGENTA».

### La ventana principal no responde mientras las opciones están abiertas

Es intencionado: mientras **Herramientas > Opciones** está abierto, solo se pueden usar las barras de herramientas propias, para que pueda arrastrar comandos a ellas. Cierre las opciones con OK o Cancelar.

### ¿Cuántos pasos puedo deshacer?

150 de forma predeterminada. El número se establece en **Herramientas > Opciones > Espacio de trabajo > General**, en el campo «Normal:».

## Archivos y configuración

### ¿Dónde encuentro mis copias de seguridad automáticas?

TANGENTA guarda una copia de seguridad de los documentos modificados cada 20 minutos como `AutoBackup_of_<name>.vek`, de forma predeterminada en la carpeta temporal de su usuario. Al guardar, coloca además la versión anterior junto al archivo como `Backup_of_<file name>`. Ambas cosas se establecen en **Herramientas > Opciones > Espacio de trabajo > Guardar**.

### ¿Dónde guarda TANGENTA su configuración?

La configuración (opciones, atajos de teclado, barras de herramientas propias, posiciones de las ventanas, idioma, tamaño de la interfaz, accesos a IA y claves de API) se guarda por usuario:

| Sistema | Ubicación |
|---|---|
| Windows | Registro, en `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

Otros archivos están en la carpeta de datos del usuario: la carpeta de scripts `Skripte`, el diccionario del usuario `benutzerwoerterbuch.txt`, los trazos propios para Medios artísticos y el historial del Asistente de IA.

| Sistema | Carpeta de datos |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

El modelo de recorte se guarda en la carpeta de datos local, en la subcarpeta `models` (en Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Atención:** Las claves de API se guardan en esta configuración. No comparta los archivos de configuración.

### ¿Cómo restablezco la configuración predeterminada de TANGENTA?

Salga de TANGENTA y elimine la entrada del registro o el archivo de configuración mencionados más arriba. La próxima vez que se inicie, TANGENTA empezará con la configuración predeterminada. Esto también elimina los atajos de teclado propios, las barras de herramientas y los accesos a IA.

Restablecer solo los atajos de teclado es más sencillo: **Herramientas > Opciones > Espacio de trabajo > Personalización > Comandos**, pestaña Métodos abreviados de teclado, **Restablecer todo**.

### ¿Los archivos .vek no se abren con doble clic?

En Windows, los tipos de archivo se asocian en **Herramientas > Opciones > Global > Filtros > Asociar**. Al marcar «VEK (TANGENTA)», TANGENTA se convierte en el programa predeterminado para los archivos `.vek`. SVG, NEF y PNG aparecen en el Explorador en «Abrir con» sin sustituir el programa predeterminado existente. En macOS y Linux, el paquete de la aplicación o el archivo de escritorio asigna los tipos de archivo.

### ¿El Explorador no muestra la vista previa de los archivos .vek?

En Windows, el setup configura las miniaturas y el panel de vista previa (en el Explorador, `Alt+P`) para los dibujos `.vek` y las plantillas `.vte`. Ambos muestran la imagen de vista previa que TANGENTA escribe en el archivo al guardar. Los archivos sin imagen de vista previa, como los generados por scripts, muestran en el panel de vista previa «No hay vista previa guardada»; ábralos y guárdelos una vez con TANGENTA.

### ¿Qué opciones de línea de comandos hay?

`tangenta --help` muestra las opciones sin abrir ninguna ventana:

| Llamada | Efecto |
|---|---|
| `tangenta archivo …` | abre los archivos (también los enlaces `tangenta:`) |
| `tangenta --mcp` o `--mcp=PORT` | activa la [interfaz MCP](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | herramienta para plantillas: recalcula la imagen de vista previa y escribe un informe; sin ventana |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | instalar o quitar fuentes (para el setup) |

Si recibe una opción desconocida, TANGENTA lo indica y se cierra, en lugar de tomarla como nombre de archivo.

### ¿Puedo abrir archivos de CorelDRAW?

Sí. **Archivo > Abrir …** lee los archivos CDR y CMX como curvas y texto editables. Consulte [Archivos](12-dateien.md#cdr).

## Más ayuda

- Vídeos tutoriales: https://tangenta.ch/tutorials.html
- Informar de errores y hacer sugerencias: **Ayuda > Enviar opinión …** (véase [Enviar opinión](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html o https://github.com/roli8200/tangenta/issues
