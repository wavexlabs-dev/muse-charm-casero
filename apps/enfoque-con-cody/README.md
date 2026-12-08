# Enfoque con Cody

Un bloque de 25 minutos con Cody tecleando, seguido de una celebración y la opción de descansar cinco minutos. Puedes pausar, continuar o reiniciar el bloque. El reloj corre mientras la app está abierta. Salir termina la sesión. El Cody de la app está dibujado en sus propios fotogramas y conserva los lentes aunque elijas otra imagen en la pantalla de inicio.

![El temporizador con Cody tecleando en la vista previa](cody-en-enfoque.png)

## Probarlo en la computadora

[Descarga la vista previa](https://raw.githubusercontent.com/wavexlabs-dev/muse-charm-casero/main/apps/enfoque-con-cody/vista-previa.html), guárdala como `vista-previa.html` y ábrela en el navegador. Funciona sin conexión. Pulsa **Empezar**. El botón de la vista previa **Probar final del bloque** te deja ver la celebración y el descanso sin esperar los 25 minutos.

## Instalar en la Waveshare

1. Conecta por USB la **Waveshare 1.8 V2** con el [firmware que habilita apps](../../docs/firmware-con-apps.md). En la placa, desde Cody, desliza a la izquierda y abre **Settings**. Activa **Run apps** en la lista principal, debajo de **Muse**. Espera a que termine el reinicio.
2. En la Mac, cierra el monitor serial y el instalador web para liberar el puerto. Abre una terminal en la raíz de este repositorio. Activa el entorno de ESP-IDF usado para compilar, que incluye Python y pyserial. Ajusta el puerto y la ruta al SDK si son distintos.

   ```sh
   ls /dev/cu.usb*
   export MUSE_PORT=/dev/cu.usbmodem11301
   app_tool="$HOME/muse-charm-build/muse-gadget-sdk/esp32/tools/muse/app.py"
   python "$app_tool" --port "$MUSE_PORT" --install-file apps/enfoque-con-cody/app.wasm
   python "$app_tool" --port "$MUSE_PORT" --list
   ```

3. Busca `enfoque-con-cody` en la lista. En el gadget, abre **Settings → Apps → Enfoque con Cody** y toca **Empezar**. Si la herramienta devuelve `apps_off`, activa el interruptor del primer paso. Para comprobar la persistencia, reinicia la placa y vuelve a consultar la lista.

## Compilar la app

La app usa la API de Muse Apps **1.2**. El manifiesto declara pantalla táctil. El [programa en C](enfoque.c) implementa el temporizador y [cody_art.h](cody_art.h) contiene sus fotogramas. Este bloque usa una copia local del SDK en la revisión `5de5b371` y Zig 0.14.1.

```sh
python3 -m venv .venv-cody
.venv-cody/bin/python -m pip install ziglang==0.14.1
.venv-cody/bin/python "$HOME/muse-charm-build/muse-gadget-sdk/esp32/components/muse_apps/sdk/build.py" apps/enfoque-con-cody
shasum -a 256 apps/enfoque-con-cody/app.wasm
```

El [archivo instalable](app.wasm) pesa 78 045 bytes. Al recompilar las fuentes obtuvimos el mismo SHA-256 que el módulo integrado en la vista previa.

```text
d4936405c50a85340a5efd82e9146dad3ef7a73323ce72e711e977a672f00767
```

[Documentación del SDK de apps](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/components/muse_apps/sdk/README.md)
