# Firmware con apps, My Muse y Cody con lentes

Para la **Waveshare ESP32-S3-Touch-AMOLED-1.8 V2**, perfil `s3-18`, flash de 16 MB y PSRAM de 8 MB. Esta compilación incluye el intérprete de Muse Apps, la fuente de avatar **My Muse** y el dibujo animado de Cody en **Built-in**. [Descargar el binario](../firmware/waveshare-s3-18-v2/firmware-cody-apps.bin) · [Configuración adicional](../firmware/waveshare-s3-18-v2/sdkconfig.cody-apps.defaults) · [Código del dibujo](../firmware/waveshare-s3-18-v2/muse_pixel.c)

El binario pesa **2 822 144 bytes** y contiene únicamente la aplicación del ESP32-S3. Su SHA-256 es `79c4a430d6dfad020a9947aec94b4b6591b6d1cd158a838340b607420ad11bc3`. La [versión con el interruptor Leer respuestas](leer-respuestas.md) es una compilación aparte. La miniapp se instala por USB después del firmware.

## Primera instalación

1. Identifica la **V2**, conecta un cable USB de datos y guarda una [copia privada de la flash](guia-paso-a-paso.md#1-identificar-la-placa-y-respaldar-la-memoria).
2. Prepara ESP-IDF **v6.0.3** y un checkout limpio del SDK en el commit `5de5b3715b68d3d564e707cf33830e3fb42e6020` siguiendo la [preparación del entorno](guia-paso-a-paso.md#3-compilar-el-perfil-s3-18). Usa rutas sin espacios. Para esta variante, usa el bloque de compilación de abajo.
3. Desde la raíz de este repositorio y con ESP-IDF activo, copia el dibujo de Cody al SDK y compila en un directorio dedicado.

```sh
repo="$PWD"
sdk="$HOME/muse-charm-build/muse-gadget-sdk/esp32"
build="$sdk/build-cody-apps-v2"
fw="$repo/firmware/waveshare-s3-18-v2"
mkdir -p "$sdk/components/muse/avatar"
cp "$fw/muse_pixel.c" "$sdk/components/muse/avatar/muse_pixel.c"
cd "$sdk"
idf.py -B "$build" -DIDF_TARGET=esp32s3 -DSDKCONFIG="$build/sdkconfig" \
  -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;devices/sdkconfig.muse;devices/sdkconfig.muse-waveshare-s3-18;devices/sdkconfig.muse-apps;$fw/sdkconfig.cody-apps.defaults" build
```

4. Para instalar por primera vez sobre la demo de fábrica, usa la **misma** compilación. Esta operación escribe el cargador de arranque, la tabla de particiones, los datos OTA iniciales y la aplicación. Si ya usas Muse y quieres conservar la vinculación, sigue el apartado siguiente.

```sh
idf.py -B "$build" -p "$MUSE_PORT" flash
```

5. Al ver **Ready to pair**, envía tu propio token desde el instalador web y confirma la vinculación en el celular. Después elige el avatar o instala el temporizador. [Vinculación](guia-paso-a-paso.md#5-enviar-el-token-desde-el-navegador) · [Avatares](personalizar-a-cody.md) · [Enfoque con Cody](../apps/enfoque-con-cody/README.md)

## Si la Waveshare ya está vinculada

En nuestra V2 guardamos un respaldo, comprobamos la tabla y la aplicación en ejecución, y escribimos únicamente en la ranura activa. Después del reinicio, Cody siguió en **Built-in** y el gadget reportó Wi-Fi conectado, `paired=true` y `Online`. Estos pasos corresponden a la V2 con **la misma distribución de Muse**, sin cifrado de flash ni arranque seguro activados.

1. Guarda una copia completa y privada. En el monitor de arranque identifica la línea `Loaded app from partition at offset …`. Anota la dirección y cierra el monitor. En el montaje fue `0x20000`. Si el registro o la tabla difieren de lo descrito aquí, detente antes de escribir.
2. Desde la raíz del repositorio y con el entorno de ESP-IDF activo, comprueba el binario, consulta la configuración de seguridad del chip y lee la tabla de la placa. La huella de la tabla de 3072 bytes del montaje es `4294c3a9a4ee2882eeb99ef3a01bed674130eb8fdacac390ef4c5e4576a3afe7`.

```sh
imagen=firmware/waveshare-s3-18-v2/firmware-cody-apps.bin
tabla="$(mktemp)"
python -m esptool --chip esp32s3 --port "$MUSE_PORT" get-security-info
python -m esptool --chip esp32s3 --port "$MUSE_PORT" read-flash 0x10000 3072 "$tabla"
shasum -a 256 "$imagen" "$tabla"
```

3. Define `MUSE_RANURA_ACTIVA` con la dirección que leíste en **tu** registro. En esta tabla, `ota_0` y `ota_1` miden 4 MiB cada una. El siguiente bloque limita la escritura a esas ranuras y exige que coincidan ambas huellas. Mantén la alimentación durante la escritura y la verificación.

```sh
(
  set -eu
  case "${MUSE_RANURA_ACTIVA:-}" in
    0x20000|0x420000) ;;
    *) echo "Define MUSE_RANURA_ACTIVA con la dirección confirmada en el arranque"; exit 1 ;;
  esac
  printf '%s  %s\n' \
    79c4a430d6dfad020a9947aec94b4b6591b6d1cd158a838340b607420ad11bc3 "$imagen" \
    4294c3a9a4ee2882eeb99ef3a01bed674130eb8fdacac390ef4c5e4576a3afe7 "$tabla" | shasum -a 256 -c -
  python -m esptool --chip esp32s3 --port "$MUSE_PORT" write-flash "$MUSE_RANURA_ACTIVA" "$imagen"
  python -m esptool --chip esp32s3 --port "$MUSE_PORT" verify-flash "$MUSE_RANURA_ACTIVA" "$imagen"
)
```

4. Confirma en el celular que el gadget vuelve a aparecer conectado. En la placa, elige **Settings → Avatar → Built-in** para Cody con lentes y activa **Settings → Run apps** para [instalar Enfoque con Cody](../apps/enfoque-con-cody/README.md).

[Particiones de esta versión del SDK](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/partitions_muse.csv) · [Licencias y avisos del firmware](../firmware/waveshare-s3-18-v2/avisos/README.md)
