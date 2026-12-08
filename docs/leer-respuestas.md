# Leer las respuestas de Muse en la Waveshare

Esta página corresponde al firmware `firmware-lectura.bin`. Para el temporizador y la imagen sincronizada del celular, usa la [variante con apps y My Muse](firmware-con-apps.md).

## Usar el interruptor

1. Desde la pantalla de Cody, desliza a la izquierda para abrir **Settings**.
2. Debajo de **Sound**, enciende **Leer respuestas**.
3. Con el altavoz activo, manda una nota de voz desde el gadget. Cuando llega la respuesta, la placa muestra el texto y lo lee en voz alta. El interruptor apagado deja la respuesta en pantalla.

La voz sintética es de español de España y se genera en la placa con PicoTTS. Para enviar el mensaje y recibir la respuesta, el gadget sigue conectado a Muse. El interruptor viene encendido cuando se instala por primera vez y guarda tu elección al reiniciar. [PicoTTS para ESP-IDF](https://github.com/DiUS/esp-picotts/tree/4ff043750e937587194a5cfc7c8b1bfe494183ae)

## Qué comprobamos

El 2 de diciembre de 2026, probamos la misma frase local en ambos modos. El registro de la Waveshare indicó unos 5.2 segundos de reproducción con la lectura encendida. Con el interruptor apagado, la frase apareció solo como texto. Reiniciamos para comprobar que recordaba la elección y volvía a conectarse a Muse. Dejamos la lectura activada y el altavoz al 30%.

Para repetir la prueba local, envía `>readout?` por la consola USB para consultar el ajuste y `>readout.sample` para mostrar la frase de ejemplo. La placa usa el mismo recorrido que para una respuesta recibida de Muse.

## Firmware probado

[Descargar la aplicación para la Waveshare ESP32-S3-Touch-AMOLED-1.8 V2](../firmware/waveshare-s3-18-v2/firmware-lectura.bin). Es el archivo instalado en la placa, con Cody y el interruptor. Perfil `s3-18`, ESP-IDF `v6.0.3`, flash de 16 MB y PSRAM de 8 MB.

SHA-256 `7b1ca2acb74c94d57c06aaa1654057369b78016acb18464d660286b81da0de45`

Para una primera instalación, compila la variante de abajo y usa los [pasos de instalación y vinculación](guia-paso-a-paso.md#4-instalar-el-firmware-por-usb). Si tu placa ya está vinculada, comprueba su tabla de particiones y su ranura activa antes de actualizar. En nuestra V2, la ranura activa era `ota_0` en `0x20000`. Actualizamos únicamente esa aplicación por USB y la placa conservó la vinculación y el Wi-Fi.

Con la ranura confirmada, usamos este comando desde la raíz de Muse Charm Casero con ESP-IDF activo y `MUSE_PORT` configurado al [puerto de la placa](guia-paso-a-paso.md#1-identificar-la-placa-y-respaldar-la-memoria).

```sh
python -m esptool --chip esp32s3 --port "$MUSE_PORT" --baud 460800 \
  --before default-reset --after hard-reset write-flash \
  --flash-mode dio --flash-size keep --flash-freq 80m \
  0x20000 firmware/waveshare-s3-18-v2/firmware-lectura.bin
```

## Compilar el firmware

Prepara ESP-IDF `v6.0.3` y clona el SDK desde una ruta sin espacios como en el [paso 3 de la guía](guia-paso-a-paso.md#3-compilar-el-perfil-s3-18). Empieza con una copia limpia del SDK en el commit `5de5b3715b68d3d564e707cf33830e3fb42e6020`. El siguiente bloque se ejecuta desde la raíz de Muse Charm Casero, con ESP-IDF activo. Ajusta la ruta al SDK si lo clonaste en otro directorio.

```sh
muse_archivos="$PWD/firmware/waveshare-s3-18-v2"
muse_sdk="$HOME/muse-charm-build/muse-gadget-sdk"

git -C "$muse_sdk" apply --check "$muse_archivos/leer-respuestas.patch" &&
git -C "$muse_sdk" apply "$muse_archivos/leer-respuestas.patch" &&
mkdir -p "$muse_sdk/esp32/components/muse/avatar" &&
cp "$muse_archivos/muse_pixel.c" "$muse_sdk/esp32/components/muse/avatar/muse_pixel.c" &&
(
  cd "$muse_sdk/esp32" &&
  tools/muse/board.sh build s3-18
)
```

La aplicación compilada queda en `esp32/build-muse-waveshare-s3-18/muse-gadget.bin` dentro del SDK. El [parche](../firmware/waveshare-s3-18-v2/leer-respuestas.patch) agrega la lectura, los recursos de voz y el interruptor a la versión del SDK que usamos. Incluye los avisos de PicoTTS. [Licencia del SDK](../firmware/waveshare-s3-18-v2/LICENSE)
