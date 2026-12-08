# Personalizar a Cody y ampliar el gadget

La Waveshare `s3-18` está incluida en la herramienta oficial de avatares del SDK. Con la placa vinculada por Wi-Fi, la herramienta le pide a tu Muse que redibuje su avatar como un personaje animado de **64 × 64 píxeles**. El resultado tiene estados como reposo, escucha, pensamiento y respuesta. Se pueden ajustar rasgos con instrucciones, por ejemplo el peluche crema y los lentes negros de Cody. [Receta oficial del avatar](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/tools/muse/AVATAR_RECIPE.md)

## El avatar que instalamos

Cody quedó como un peluche crema con lentes negros, mejillas rosadas y expresión distinta en cada estado. El firmware con lectura incluye este mismo dibujo. [Código del avatar](../firmware/waveshare-s3-18-v2/muse_pixel.c) · [Firmware y compilación](leer-respuestas.md)

![Vista previa del SDK de los cuatro estados de Cody](../assets/capturas/10-cody-estados.png)

## Elegir entre el avatar del celular y el de pixel art

En el [firmware con apps y sincronización](firmware-con-apps.md), abre **Settings → Avatar** y elige la fuente. Ambas usan la misma conversación y la misma vinculación con Muse.

| Fuente | Qué ves en la pantalla de inicio |
| --- | --- |
| **My Muse** | La imagen fija del personaje vinculado en el celular. La placa consulta los cambios aproximadamente cada 15 minutos mientras está despierta y en línea. **Refresh now** permite pedir la actualización. La escucha y el habla conservan esa imagen. |
| **Built-in** | El peluche crema con lentes dibujado por código en la placa. Tiene expresiones para reposo, escucha, pensamiento y habla. Los lentes forman parte del dibujo y se conservan cuando cambias la foto del celular. |

En la V2 probamos My Muse y volvimos a Built-in para recuperar las reacciones. En esta prueba el avatar sincronizado se cargó en RAM; tras un reinicio podía necesitar conexión para volver a cargarlo. El dibujo integrado siempre está en el firmware. Para crear animaciones, el SDK admite un renderizador en C. En el temporizador usamos fotogramas locales que selecciona la propia app según el estado del reloj. [Reacciones de Cody](../assets/cody-reacciones.gif) · [Arte de la miniapp](../apps/enfoque-con-cody/cody_art.h)

## Cómo preparar una vista previa

Con ESP-IDF activo y la placa conectada por USB, ejecuta desde el directorio `esp32` del SDK. La herramienta necesita Python con `pyserial` y `pillow`, y un compilador de C. Usa el estado actual de vinculación de la placa para comunicarse con Muse.

```sh
python3 tools/muse/avatar.py --no-flash
```

El comando pide el avatar, lo valida y prepara GIFs en `components/muse/avatar/gifs/`, además de compilar el firmware para que puedas revisar el resultado antes de instalarlo. Si ya existe un avatar local, puedes iterar con `--edit`:

```sh
python3 tools/muse/avatar.py --no-flash \
  --edit "Haz a Cody color crema, con lentes negros tipo wayfarer, mejillas rosadas y una sonrisa pequeña"
```

Cuando la vista previa te convenza, usa el comando de instalación que imprime la herramienta. La receta también documenta cómo recuperar el avatar anterior o el predeterminado. Para compilar este avatar junto con la lectura, sigue la [guía de la actualización](leer-respuestas.md#compilar-el-firmware). [Opciones y restauración del SDK](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/tools/muse/AVATAR_RECIPE.md#going-back-and-whats-where)

## Funciones de esta placa

| Función | Qué permite y estado en nuestra placa |
| --- | --- |
| **Leer las respuestas** | En la Waveshare probamos la lectura local por el altavoz y el modo de solo texto con el interruptor apagado. [Cómo usarla](leer-respuestas.md) |
| **Mostrar una imagen** | El perfil contempla mostrar imágenes en pantalla. Una prueba corta es pedirle a Muse que muestre un icono de Cody y luego volver a la pantalla principal. Queda por probar en la placa. |
| **Ajustar el gadget** | El instalador web para placas con interfaz completa permite consultar y cambiar brillo, reposo, volumen y ganancia del micrófono por USB. Dejamos el altavoz de la Waveshare al 30%. |
| **Sincronizar la apariencia con la app** | La opción experimental **My Muse** muestra la imagen fija actual del avatar de la app y la actualiza cuando cambia. La probamos en nuestra V2 con el [firmware con apps](firmware-con-apps.md). |
| **Ejecutar miniapps** | Instalamos una compilación con el intérprete de WebAssembly. Nuestra primera app es [Enfoque con Cody](../apps/enfoque-con-cody/README.md). |

[Funciones por placa y controles](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/README.md) · [Sincronización del avatar](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/docs/avatar-sources.md) · [SDK de miniapps](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/components/muse_apps/sdk/README.md)
