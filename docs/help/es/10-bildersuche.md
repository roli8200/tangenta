# Búsqueda de imágenes

Con la búsqueda de imágenes encontrará fotos e iconos gratuitos en varios archivos en línea y los insertará directamente en el documento, con el autor y la licencia en el nombre del objeto.

## Búsqueda de imágenes {#dlg-image-search}

Abra la búsqueda con **Insertar > Imagen desde la búsqueda …** o **Mapas de bits > Búsqueda de imágenes …**.

<!-- Imagen: búsqueda de imágenes con mosaicos, autor y licencia debajo de las imágenes -->

### Buscar

1. Describa en el campo de búsqueda el motivo, no la finalidad. Bastan dos o tres palabras, por ejemplo «server rack». Los términos en inglés suelen dar más resultados.
2. Elija si busca **Fotos e iconos**, **Solo fotos** o **Solo iconos**.
3. Marque los archivos que desea consultar.
4. Haga clic en **Buscar** o pulse `Enter`. **Cargar más** obtiene más resultados.

Si **solo de uso libre** está marcado, solo aparecen las imágenes que puede insertar. Sin la marca de verificación, la búsqueda muestra también vistas previas de Getty, iStock, Adobe Stock y resultados premium: le ayudan a encontrar un motivo, pero no puede insertarlas.

Tras una búsqueda en varios archivos, puede limitar la visualización a archivos concretos en **Mostrar**; **Todos** vuelve a mostrarlo todo. La búsqueda en sí no cambia.

### Ver los resultados

- Al hacer clic en un mosaico se muestran debajo el título, el archivo, el **Autor**, la **Licencia**, el tamaño y las condiciones de la licencia, así como un enlace **Página en el proveedor**.
- Al hacer doble clic se abre una vista más grande; consulte más abajo.

### Vista ampliada {#dlg-image-viewer}

Un doble clic en un mosaico abre la imagen en una ventana propia; la imagen se adapta al tamaño de la ventana. Debajo aparecen los mismos datos que bajo los mosaicos (título, archivo, autor, licencia).

| Botón | Efecto |
|---|---|
| **◀**, **▶** | resultado anterior o siguiente (también con las teclas de flecha izquierda y derecha) |
| **Abrir en el navegador** | muestra la página de la imagen en el proveedor |
| **Insertar** | inserta la imagen en el documento, como **Insertar** en la búsqueda de imágenes |
| **Cerrar** | cierra la vista (también `Esc`) |

### Insertar y resolución

1. Elija un mosaico.
2. En **Resolución**, elija qué versión se inserta. El original es la mejor, pero también el archivo más grande; según el archivo, hay niveles más pequeños disponibles. Algunos iconos están disponibles como **SVG (vectorial)**: estos llegan al documento como curvas editables.
3. Haga clic en **Insertar**.

### Créditos en el nombre del objeto

TANGENTA escribe los créditos en el nombre del objeto insertado, por ejemplo «Matterhorn by Max Muster (Wikimedia Commons, CC BY-SA 4.0)». Los encontrará en el Administrador de objetos. Después de insertar, la barra de estado muestra también las condiciones de la licencia.

> **Atención:** Muchas licencias libres exigen la atribución. Incluya los créditos en su trabajo terminado tal como exige la licencia.

[Vídeo: Búsqueda de imágenes: encontrar fotos e iconos gratuitos, configurar claves de API](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Archivos y claves

Algunos archivos funcionan sin clave; para los demás, introduzca una clave de API para cada uno en **Herramientas > Opciones > Global > Búsqueda de imágenes**. El botón **Claves …** del cuadro de diálogo de búsqueda le lleva allí directamente. Los archivos sin clave aparecen atenuados en el cuadro de diálogo de búsqueda; la información sobre herramientas le indica dónde obtener la clave.

| Archivo | Clave | Nota |
|---|---|---|
| **Wikimedia Commons** | no necesaria | imágenes libres, normalmente con atribución obligatoria |
| **Openverse** | no necesaria | reúne imágenes libres de muchos archivos, incluido Flickr; sin clave, 20 búsquedas por minuto y 200 al día |
| **Icons8** | opcional | sin clave, solo PNG pequeños (100 píxeles) con un enlace obligatorio a icons8.com; con clave (developers.icons8.com), en SVG |
| **Flaticon** | clave de Magnific | funciona a través de la interfaz de Magnific; iconos gratuitos en SVG con atribución |
| **Magnific (antes Freepik)** | magnific.com/developers/dashboard | el catálogo más grande; la interfaz se factura aparte de la suscripción |
| **Pixabay** | en su cuenta de Pixabay, en «Documentation → API» | |
| **Unsplash** | «Access Key» de una aplicación de unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | solo vistas previas con marca de agua |
| **Getty Images** | developers.gettyimages.com | solo vistas previas con marca de agua |
| **iStock** | clave propia, misma interfaz que Getty | solo vistas previas con marca de agua |

Junto a cada campo de clave, **Probar** comprueba la clave con una pequeña búsqueda de prueba sin descargar nada. Un campo vacío significa que no se consulta el archivo. Las claves permanecen en local en su configuración y se ocultan incluso mientras escribe.

> **Consejo:** El [Asistente de IA](09-ki.md#docker-ai) también utiliza la búsqueda de imágenes cuando le pide una foto.
