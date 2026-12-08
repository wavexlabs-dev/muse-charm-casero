# De la Waveshare a Muse, paso a paso

El montaje se hizo el 1 de diciembre de 2026 en un Mac con Apple Silicon y una Waveshare **ESP32-S3-Touch-AMOLED-1.8 V2**. La placa tiene pantalla táctil AMOLED de 368 × 448, 16 MB de flash, 8 MB de PSRAM y un códec ES8311 para el micrófono y el altavoz. El código del SDK usa el perfil `s3-18` para esta placa y contempla el panel CO5300 de la revisión V2. [Ficha de Waveshare](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8) · [Perfil en el SDK de Meta](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/components/muse/boards/board_waveshare_s3_18.c#L17-L25)

Esta guía recoge la primera instalación. Para reproducir el episodio 5 con el temporizador, usa los pasos 1 y 2 de esta página, sigue la [compilación con apps y My Muse](firmware-con-apps.md) y vuelve aquí al paso 5 para el token y el celular. [Guion revisado del episodio](episodio-5.md)

## Qué me pidieron hacer

1. **En el Mac**, conectar la placa con un cable USB-C de datos y compartir una foto de la etiqueta trasera. La foto permitió identificar la revisión V2.
2. **En Muse Gadgets**, entrar con mi cuenta, crear un token del SDK y seleccionarlo yo mismo en el instalador. El navegador pidió elegir el puerto USB para enviarlo.
3. **En el celular**, activar el modo de desarrollador, seleccionar el gadget, leer el aviso de permisos y terminar la vinculación, incluida la configuración de Wi-Fi.
4. **En la placa**, hacer la prueba de voz y confirmar que el mensaje llegó a Muse.

Codex identificó el puerto y el chip por USB, respaldó la memoria original, compiló el firmware para la revisión de la foto, lo instaló y consultó el estado final. El navegador y la app quedaron a mi cargo para el token y la vinculación.

## 1. Identificar la placa y respaldar la memoria

Para seguir los comandos en macOS, prepara Git, las herramientas de línea de comandos de Xcode y Python 3. Con Homebrew puedes instalar `cmake`, `ninja` y `uv` con `brew install cmake ninja uv`. Usamos `uv` para ejecutar la versión de esptool con la que hicimos el respaldo.

Conecta la Waveshare directamente al Mac con un cable de datos. En la terminal, busca el puerto que aparece al conectarla. En este montaje fue `/dev/cu.usbmodem1101`. Sustituye el ejemplo por el puerto de tu Mac.

```sh
ls /dev/cu.usb*
export MUSE_PORT=/dev/cu.usbmodem1101

uv run --with esptool==5.7.0 python -m esptool --port "$MUSE_PORT" chip-id
uv run --with esptool==5.7.0 python -m esptool --port "$MUSE_PORT" flash-id
```

Antes de escribir el firmware nuevo, guardamos los **16 777 216 bytes** de la flash original. La copia sirve para volver al estado de partida si después necesitamos recuperar la placa. Guárdala en un directorio privado, ya que puede contener datos del dispositivo.

```sh
(
  umask 077
  mkdir -p "$HOME/muse-charm-respaldos"
  respaldo=$(mktemp -d "$HOME/muse-charm-respaldos/waveshare-v2.XXXXXX")
  uv run --with esptool==5.7.0 python -m esptool \
    --port "$MUSE_PORT" --baud 460800 read-flash 0 ALL \
    "$respaldo/waveshare-s3-18-v2-original.bin" &&
    shasum -a 256 "$respaldo/waveshare-s3-18-v2-original.bin"
)
```

## 2. Abrir el instalador y comprobar el modelo

En [SDK tokens](https://gadgets.muse.ai/settings/sdk-tokens), crea un token para vincular un gadget. La captura de la prueba muestra dónde se genera. Usa el token en tu navegador y ocúltalo si grabas esa pantalla.

En [Install firmware](https://gadgets.muse.ai/install), revisa el selector de placas. En nuestra prueba no aparecía la **ESP32-S3-Touch-AMOLED-1.8 V2**. La captura muestra la **Touch-LCD-1.85C** seleccionada al revisar las opciones. Son placas distintas. Para la V2 usamos el perfil `s3-18` del SDK y volvimos al navegador más adelante para enviar el token.

## 3. Compilar el perfil `s3-18`

Para esta prueba usamos Python 3.13.5 y ESP-IDF **v6.0.3**. Trabaja desde una ruta sin espacios. En la sesión movimos la compilación a un directorio temporal por esa razón.

```sh
mkdir -p "$HOME/muse-charm-build"
cd "$HOME/muse-charm-build"

git clone --depth 1 --branch v6.0.3 --recursive --shallow-submodules \
  https://github.com/espressif/esp-idf.git esp-idf-v6.0.3
./esp-idf-v6.0.3/install.sh esp32s3
. ./esp-idf-v6.0.3/export.sh

git clone https://github.com/facebookincubator/muse-gadget-sdk.git
git -C muse-gadget-sdk checkout --detach 5de5b3715b68d3d564e707cf33830e3fb42e6020
cd muse-gadget-sdk/esp32
tools/muse/board.sh build s3-18
```

El firmware se compiló con el controlador de Waveshare `esp32_s3_touch_amoled_1_8` v2.0.3. El binario dejó un 44 % libre en la partición de la aplicación. [Instrucciones de compilación del SDK](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/README.md)

### Los dos problemas que salieron

| Qué pasó | Cómo lo resolvimos |
| --- | --- |
| El instalador de ESP-IDF falló al validar certificados en el Mac. | Repetimos la instalación usando el almacén de certificados del sistema. En la sesión funcionó `export SSL_CERT_FILE=/etc/ssl/cert.pem REQUESTS_CA_BUNDLE=/etc/ssl/cert.pem` antes de volver a ejecutar `install.sh`. |
| Ninja se detuvo al interpretar el espacio en la ruta «Mi Muse y Yo». | Movimos ESP-IDF y el SDK a una ruta sin espacios, activamos de nuevo ESP-IDF y compilamos ahí. |

## 4. Instalar el firmware por USB

Desde `muse-gadget-sdk/esp32`, con ESP-IDF activo y `MUSE_PORT` definido, ejecuta:

```sh
tools/muse/board.sh flash s3-18 "$MUSE_PORT"
```

La escritura verificó cuatro regiones de la memoria. Al reiniciar, el registro confirmó que cargó `1.0.0+g5de5b371` y arrancaron la pantalla CO5300, la entrada táctil y el audio. En ese momento la placa esperaba la vinculación.

## 5. Enviar el token desde el navegador

1. Mantén conectada la placa. Abre o regresa a [Install firmware](https://gadgets.muse.ai/install) en Chrome o Edge de escritorio.
2. Selecciona tu token. Despliega **Send your token to a gadget** y usa **Send token to gadget**.
3. Elige el puerto que corresponde a la Waveshare en el selector del navegador. Espera la confirmación del envío.

Este flujo configura el token en la placa que acabamos de flashear. El paso de **Connect & install** corresponde a instalar un firmware del catálogo. [Documentación del instalador web](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/web-flasher/README.md)

## 6. Vincular la placa con Muse

En el celular, abre **Ajustes → Dispositivos** y activa los dispositivos de la comunidad. En la grabación del episodio el ajuste decía **Permitir dispositivos de la comunidad** y usamos el botón **+**. En la primera prueba aparecía como **Modo de desarrollador**. Selecciona el gadget y sigue los pasos de conexión a Wi-Fi que te muestre la app. El ESP32-S3 usa Wi-Fi de 2.4 GHz. [Instrucciones de vinculación del SDK](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/README.md#4-set-it-up-with-muse) · [Ficha de la placa](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8)

En nuestra prueba, la app advirtió que el dispositivo de la comunidad tendría acceso amplio a Cody, incluido leer y enviar mensajes, modificar archivos, aprobar acciones y usar el navegador. El aviso pedía continuar solo si confiábamos en el dispositivo y su firmware. Después de confirmarlo, la pantalla del gadget mostraba **Última vez: Ahora**, la red y la versión del firmware. [Capturas de la app](capturas.md#07--aviso-de-emparejamiento)

## 7. Enviar el primer mensaje

En esta Waveshare, mantén presionado **BOOT** mientras hablas y suéltalo para enviar el mensaje con la configuración normal de pulsar para hablar. **PWR** es el botón de encendido. Para el video, usa una frase corta y abre la conversación de Muse para mostrar que llegó. [Controles de esta placa](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/components/muse/boards/board_waveshare_s3_18.c#L17-L25) · [Guía de voz del SDK](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/devices/guides/muse.md)

En la prueba, Pablo confirmó que pudo enviar el mensaje. La consulta posterior por USB reportó Wi-Fi conectado, vinculación activa y estado `Online`. [Evidencia del estado](capturas.md#09--estado-por-usb)

## 8. Personalizar a Cody y activar la lectura

Instalamos a Cody con lentes negros en pixel art y agregamos **Leer respuestas** al menú principal de **Settings**, debajo de **Sound**. Probamos una frase por el altavoz y vimos la misma respuesta en pantalla al apagar el interruptor. En la placa de la sesión dejamos la lectura encendida y el volumen al 30%. [Avatar de Cody](personalizar-a-cody.md#el-avatar-que-instalamos) · [Firmware y pasos de la actualización](leer-respuestas.md)
