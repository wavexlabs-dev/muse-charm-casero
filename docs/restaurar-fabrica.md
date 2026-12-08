# Volver a la demo de Waveshare 1.8 V2

La imagen de fábrica devuelve la placa a la interfaz de Waveshare y reemplaza Muse, las apps, la configuración de Wi-Fi y la vinculación guardadas en la flash. Para recuperar después tu propia instalación de Muse, guarda antes una [copia completa y privada](guia-paso-a-paso.md#1-identificar-la-placa-y-respaldar-la-memoria). Una copia personal conserva lo que había en esa placa al leerla.

En nuestro montaje, un respaldo anterior a Muse contenía **CodexMeter**, otro proyecto de Pablo. Para recuperar la demo usamos la imagen oficial **V2** y comprobamos que se veía en la pantalla. Después respaldamos esa demo antes de instalar Muse para el episodio. Los respaldos personales se guardaron por separado.

## La imagen que usamos

Confirma **ESP32-S3-Touch-AMOLED-1.8 V2** en la etiqueta trasera. Descarga `ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin` desde Waveshare. Es una imagen completa de **16 777 216 bytes** que se escribe en `0x0`. [Archivo del fabricante](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.8/blob/main/firmware/ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin) · [Guía de flasheo de Waveshare](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8/Firmware-Flashing)

Con `uv` disponible y `MUSE_PORT` configurado al puerto de tu placa, ejecuta este bloque desde la carpeta donde guardaste la descarga. La escritura comienza solo cuando coincide la huella de la imagen usada en el episodio. El procedimiento corresponde a una placa sin cifrado ni arranque seguro habilitados.

```sh
(
  set -eu
  : "${MUSE_PORT:?Configura el puerto USB de tu Waveshare}"
  imagen=ESP32-S3-Touch-AMOLED-1.8-V2-FactoryOnly-260915.bin
  printf '%s  %s\n' 4621d61def9ec75903e447668d53e0f3d6d50317193dbfe4c25308502ba66033 "$imagen" | shasum -a 256 -c -
  uv run --with esptool==5.7.0 python -m esptool \
    --chip esp32s3 --port "$MUSE_PORT" --before usb-reset --after no-reset --baud 230400 \
    write-flash --erase-all --flash-mode keep --flash-freq keep --flash-size keep 0x0 "$imagen"
  uv run --with esptool==5.7.0 python -m esptool \
    --chip esp32s3 --port "$MUSE_PORT" --before usb-reset --after watchdog-reset --baud 230400 \
    verify-flash 0x0 "$imagen"
)
```

## Si la pantalla queda negra

En nuestra placa, la consola decía `waiting for download` porque el ESP32-S3 seguía en modo de descarga. Soltamos **BOOT** y salimos de ese modo con un reinicio por watchdog. Si la imagen ya se verificó, basta con reiniciar con BOOT suelto. Este comando identifica el chip y lo reinicia al terminar.

```sh
uv run --with esptool==5.7.0 python -m esptool \
  --chip esp32s3 --port "$MUSE_PORT" --before usb-reset --after watchdog-reset chip-id
```

Espera a ver la interfaz de Waveshare en el panel. En el episodio, el registro detectó el CO5300 y Pablo confirmó que ya veía la demo. Si una lectura de respaldo se interrumpe a alta velocidad, en esta placa funcionó repetirla a 115200 baudios con conexión USB directa.
