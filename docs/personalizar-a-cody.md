# Personalizar a Cody y ampliar el gadget

La Waveshare `s3-18` está incluida en la herramienta oficial de avatares del SDK. Con la placa vinculada por Wi-Fi, la herramienta le pide a tu Muse que redibuje su avatar como un personaje animado de **64 × 64 píxeles**. El resultado tiene estados como reposo, escucha, pensamiento y respuesta. Se pueden ajustar rasgos con instrucciones, por ejemplo el peluche crema y los lentes negros de Cody. [Receta oficial del avatar](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/tools/muse/AVATAR_RECIPE.md)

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

Cuando la vista previa te convenza, usa el comando de instalación que imprime la herramienta. La receta también documenta cómo recuperar el avatar anterior o el predeterminado. En este montaje comprobamos que el SDK tiene el perfil compatible y que la compilación actual usa el avatar predeterminado. Queda pendiente generar e instalar la versión con los lentes. [Opciones y restauración](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/tools/muse/AVATAR_RECIPE.md#going-back-and-whats-where)

## Qué más podemos probar

| Función | Qué permite y estado en nuestra placa |
| --- | --- |
| **Leer las respuestas** | El SDK puede mostrar la respuesta en la pantalla táctil. Confirmamos el envío de voz. Queda por grabar cómo se ve el regreso. |
| **Mostrar una imagen** | El perfil contempla mostrar imágenes en pantalla. Una prueba corta es pedirle a Muse que muestre un icono de Cody y luego volver a la pantalla principal. Queda por probar en la placa. |
| **Ajustar el gadget** | El instalador web para placas con interfaz completa también permite consultar y cambiar brillo, reposo, volumen y ganancia del micrófono por USB. Verificamos que el altavoz estaba habilitado. La reproducción queda por probar. |
| **Sincronizar la apariencia con la app** | La opción experimental **My Muse** muestra la imagen fija actual del avatar de la app y la actualiza cuando cambia. Requiere otra compilación. La documentación reporta una validación inicial en la Waveshare 1.75C. Falta probarla en nuestra 1.8 V2. |
| **Ejecutar miniapps** | El SDK contempla apps WebAssembly con interfaz táctil mediante una compilación con `MUSE_APPS=1`. Un temporizador sería una primera prueba. La compilación que instalamos tiene esta función desactivada. |

[Funciones por placa y controles](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/README.md) · [Sincronización del avatar](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/docs/avatar-sources.md) · [SDK de miniapps](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/components/muse_apps/sdk/README.md)
