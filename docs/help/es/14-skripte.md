# Scripts en JavaScript

Con scripts en JavaScript puede automatizar tareas repetitivas: crear formas en cuadrículas, cambiar muchos objetos a la vez, calcular valores. Este capítulo muestra la ventana acoplable Scripts, la carpeta de scripts y la interfaz de scripts.

## Ventana acoplable Scripts {#docker-script}

Abra la ventana acoplable con **Herramientas > Scripts > Editor de scripts** o mediante **Ventana > Ventanas acoplables > Scripts**.

<!-- Imagen: ventana acoplable Scripts con un script de ejemplo y su salida -->

| Área | Función |
|---|---|
| Lista desplegable en la parte superior | **(Nuevo script)** o un script de la carpeta de scripts; al seleccionarlo se carga en el editor |
| Botón **Ejecutar** | ejecuta el script del editor; también `Ctrl+Enter` en el editor |
| Botón **Guardar en la carpeta de scripts** | pide un nombre y lo guarda como archivo `.js` |
| Botón **Abrir carpeta de scripts** | abre la carpeta en el administrador de archivos |
| Editor | el código fuente; la primera vez que lo abre contiene un script de ejemplo |
| Salida | lo que el script genera con `console.log`; los mensajes de error aparecen en rojo |

### Escribir y ejecutar un script

1. Elija **(Nuevo script)** o un script guardado.
2. Escriba o modifique el código en el editor.
3. Pulse `Ctrl+Enter` o haga clic en **Ejecutar**.
4. Si no le gusta el resultado, `Ctrl+Z` deshace toda la ejecución.

Conviene saber:

- Una ejecución es **un** solo paso de deshacer.
- Si se produce un error, el documento no cambia; el mensaje de error aparece en la salida.
- Si un script tarda más que el límite de tiempo (predeterminado 30 segundos), se cancela.
- Los scripts no tienen acceso a archivos, a la red ni a otros programas.

## Carpeta de scripts y menú Scripts

Los scripts guardados se almacenan como archivos `.js` en la carpeta de scripts. El menú **Herramientas > Scripts** contiene:

- **Editor de scripts**: abre la ventana acoplable.
- **Ejecutar script …**: permite elegir cualquier archivo `.js` y lo ejecuta.
- todos los scripts de la carpeta de scripts, listos para ejecutarse directamente
- **Abrir carpeta de scripts**

Si falla un script ejecutado desde el menú, se abre la ventana acoplable con el mensaje de error.

En **Herramientas > Opciones > Espacio de trabajo > Scripts** se establece:

| Ajuste | Significado |
|---|---|
| **Carpeta de scripts:** | carpeta para los scripts; vacío = carpeta `Skripte` en la carpeta de datos del programa (en Windows `%APPDATA%\Tangenta\Tangenta\Skripte`) |
| **Cancelar script tras:** | límite de tiempo en segundos (1–3600) |

> **Consejo:** Guarde en la carpeta de scripts los scripts que usa con frecuencia. Así aparecerán directamente en el menú **Herramientas > Scripts**.

## Fundamentos de la interfaz

Los scripts son JavaScript (ECMAScript 7) y trabajan con el documento a través del objeto `tg`.

- Medidas en **milímetros**, coordenadas de página: (0,0) es la esquina superior izquierda, y aumenta hacia abajo.
- Colores como `"#rrggbb"`, `"#rrggbbaa"` o nombres como `"orange"` o `"royalblue"`; `null` significa sin color.
- Los objetos nuevos reciben el relleno y el contorno predeterminados. Después de la ejecución, queda seleccionado el último objeto creado (o lo que haya establecido `tg.select`).

## El objeto tg

| Propiedad / función | Significado |
|---|---|
| `tg.pageCount` | número de páginas |
| `tg.currentPage` | página actual (empezando por 1), se puede establecer |
| `tg.pageWidth`, `tg.pageHeight` | tamaño de la página actual en mm |
| `tg.version` | versión de la interfaz de scripts |
| `tg.rectangle(x, y, w, h, radius?)` | rectángulo, opcionalmente con esquinas redondeadas |
| `tg.ellipse(x, y, w, h)` | elipse |
| `tg.polygon(x, y, w, h, corners?, star?)` | polígono o estrella (predeterminado 5 esquinas) |
| `tg.line(x1, y1, x2, y2)` | línea |
| `tg.polyline([[x, y], …], closed?)` | polilínea |
| `tg.text(x, y, text, pt?, font?)` | texto artístico (predeterminado 24 pt) |
| `tg.selection()` | objetos seleccionados |
| `tg.select(obj)` o `tg.select([obj, …])` | establecer la selección |
| `tg.objects()` | todos los objetos de la página actual |
| `tg.find(id)` | objeto según su número |
| `console.log(…)`, `tg.print(…)` | salida en la ventana acoplable |

## Objetos

Las funciones de `tg` devuelven objetos con estas propiedades y funciones:

| Propiedad / función | Significado |
|---|---|
| `id`, `type` | número y tipo (`rectangle`, `ellipse`, `polygon`, `curve`, `text`, `table`, `image` …) |
| `x`, `y`, `width`, `height` | rectángulo delimitador; al establecerlos se mueve o escala el objeto |
| `fill`, `stroke`, `strokeWidth` | color de relleno, color de contorno, grosor de contorno en mm |
| `text` | contenido de un objeto de texto |
| `name` | nombre en el Administrador de objetos |
| `move(dx, dy)`, `moveTo(x, y)` | mover, de forma relativa o a una posición |
| `rotate(degrees, cx?, cy?)` | girar en sentido antihorario; sin centro, alrededor del centro del objeto |
| `scale(sx, sy?)` | escalar alrededor del centro |
| `duplicate(dx?, dy?)` | copiar; devuelve el objeto nuevo |
| `remove()` | eliminar |
| `properties()`, `get(name)`, `set(name, value)` | leer y establecer valores de la barra de propiedades, p. ej. `points` en un polígono, `rows`/`columns` en una tabla |

## Ejemplos

Cuadrícula de círculos, color por columna:

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

Mover todos los objetos seleccionados 5 mm a la derecha y darles un contorno rojo:

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

Mostrar información de la página:

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **Consejo:** El [Asistente de IA](09-ki.md#docker-ai) dibuja por sí mismo formas sencillas mediante scripts como estos.
