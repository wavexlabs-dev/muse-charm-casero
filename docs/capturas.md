# Capturas del montaje

La galería reúne imágenes de la sesión, láminas hechas a partir de los registros y una vista previa del avatar. Las capturas ocultan el token, el nombre de la red y el identificador del gadget. Puedes descargar los archivos de [la carpeta de capturas](../assets/capturas/) para editarlos en el video.

## 01 · Modelo de la placa

**Foto real.** La etiqueta confirma que es una Waveshare ESP32-S3-Touch-AMOLED-1.8 V2. Sirve para mostrar por qué importaba elegir el perfil correcto.

<img src="../assets/capturas/01-placa-v2.jpg" width="540" alt="Etiqueta de la Waveshare con el modelo V2 y sus especificaciones">

## 02 · Identificación y respaldo

**Extracto de los registros.** El Mac reconoció el ESP32-S3 y se leyó una copia completa de los 16 MB de flash antes de instalar Muse.

![Identificación por USB y respaldo de la flash](../assets/capturas/02-usb-y-respaldo.png)

## 03 · Token del SDK

**Captura real.** Pantalla de Muse Gadgets al crear el token. Está recortada y el valor está cubierto.

![Página SDK tokens con la credencial oculta](../assets/capturas/03-sdk-token.png)

## 04 · Instalador web

**Captura real.** Se ve el selector de placas con la Touch-LCD-1.85C seleccionada durante la búsqueda. Para nuestra AMOLED 1.8 V2 compilamos el perfil `s3-18`. Este mismo sitio sirvió para enviar el token a la placa ya flasheada.

![Instalador de Muse Gadgets con el selector de placas y el token oculto](../assets/capturas/04-instalador-web.png)

## 05 · Compilación

**Extracto del registro.** El SDK terminó de compilar el perfil `s3-18` con ESP-IDF v6.0.3.

![Resultado de la compilación del perfil s3-18](../assets/capturas/05-compilacion.png)

## 06 · Instalación y arranque

**Extracto de los registros.** La escritura verificó las cuatro regiones y el primer arranque mostró la versión, la pantalla, el táctil y el audio.

![Confirmación de instalación y primer arranque del firmware](../assets/capturas/06-instalacion-y-arranque.png)

## 07 · Aviso de emparejamiento

**Captura real del celular.** La app explica qué acceso recibe un dispositivo de la comunidad. En el video da tiempo de leer el aviso antes de mostrar la vinculación.

<img src="../assets/capturas/07-aviso-de-emparejamiento.png" width="340" alt="Aviso de la app Muse sobre el acceso del gadget a Cody">

## 08 · Gadget vinculado

**Captura real del celular.** El gadget aparece en Muse con una conexión reciente y firmware `v1.0.0+g5de5b371`.

<img src="../assets/capturas/08-gadget-vinculado.png" width="340" alt="Detalle del gadget vinculado en la app Muse con el nombre y la red ocultos">

## 09 · Estado por USB

**Extracto de la consulta de estado.** La placa reportó Wi-Fi conectado, vinculación activa y enlace en línea con Muse.

![Estado del gadget consultado por USB después de la vinculación](../assets/capturas/09-estado-por-usb.png)

## 10 · Cody personalizado

**Vista previa del SDK.** Reposo, escucha, pensamiento y respuesta del avatar de peluche crema con lentes negros instalado en la Waveshare.

![Cuatro estados de Cody con lentes negros](../assets/capturas/10-cody-estados.png)

## Enfoque con Cody

La [captura del temporizador en la vista previa](../apps/enfoque-con-cody/cody-en-enfoque.png) muestra a Cody durante un bloque. La toma física del temporizador en 25:00 está identificada en la [escena 10 del episodio](episodio-5.md). También puedes [probar la misma miniapp](../apps/enfoque-con-cody/README.md) en tu navegador.

## Tomas pendientes en el plan inicial

- Con la placa ya encendida, mantener **BOOT**, decir una frase corta y soltarlo. Luego mostrar el mensaje que llega a la conversación de Muse. El envío ya se probó. Esa prueba queda por grabar.
- Desde Cody, deslizar a **Settings** y mostrar **Leer respuestas** debajo de **Sound**. Grabar la prueba con el altavoz encendido y repetir con el interruptor apagado para mostrar el texto. [Pasos y resultado de la prueba](leer-respuestas.md)
- Si vas a demostrar el envío del token, graba el botón **Send token to gadget** y el selector del puerto con el valor fuera del encuadre. Tenemos la captura de la página, antes de desplegar esa sección.
