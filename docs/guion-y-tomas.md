# Plan de grabación inicial

Este fue el primer esquema del montaje. El [guion revisado del episodio 5](episodio-5.md) recoge las 13 tomas, la app y la restauración de la demo.

**Título de trabajo**

Armé mi propio Muse Charm con una ESP32

**Apertura**

«Esta es una ESP32 que ya tenía. La conecté a mi Muse, le puse la cara de Cody y ahora puedo hablarle desde aquí. También le agregamos un interruptor para que lea las respuestas en voz alta. Te voy a enseñar qué me pidió la app y cómo lo armé».

| Bloque | Qué mostrar | Qué explicar |
| --- | --- | --- |
| 1. Ve directo al resultado | **Por grabar.** Toma cerrada de tu dedo sobre **BOOT**. Suelta el botón y corta a la conversación de Muse con el mensaje entrante. | Empieza por lo que ya conseguiste. Puedes decir «Cody, esta prueba salió desde la Waveshare». |
| 2. Enseña qué placa es | [Foto de la etiqueta](../assets/capturas/01-placa-v2.jpg) y toma del cable USB-C. | Ya tenías la placa. La etiqueta con «V2» permitió identificar la revisión exacta. |
| 3. El primer obstáculo | [Pantalla del instalador](../assets/capturas/04-instalador-web.png) y un acercamiento a «1.85C». | El catálogo mostraba otra placa. Encontramos el perfil `s3-18` en el SDK y compilamos desde el Mac. |
| 4. El respaldo y el firmware | [Respaldo](../assets/capturas/02-usb-y-respaldo.png), [compilación](../assets/capturas/05-compilacion.png) y [arranque](../assets/capturas/06-instalacion-y-arranque.png) como láminas breves. | Guardamos la memoria original antes de grabar. Si quieres enseñar la terminal, usa los comandos de la guía. Menciona el cambio a una ruta sin espacios si vas a contar el error de compilación. |
| 5. Qué pidió el navegador | [Captura del token cubierto](../assets/capturas/03-sdk-token.png). Si grabas de nuevo, muestra **Send token to gadget** y la selección de puerto. | El token se introduce desde el instalador una vez que el firmware está en la placa. Evita grabar la credencial. |
| 6. Qué pidió la app | [Aviso de emparejamiento](../assets/capturas/07-aviso-de-emparejamiento.png) y [detalle del gadget](../assets/capturas/08-gadget-vinculado.png). | Activa el modo de desarrollador, revisa el aviso de acceso, vincula el gadget y configura Wi-Fi. |
| 7. Repite la prueba completa | **Por grabar.** Junta placa y celular en el encuadre. [Estado por USB](../assets/capturas/09-estado-por-usb.png) como respaldo visual. | Presiona, habla, suelta y muestra el mensaje que llegó. |
| 8. Enseña a Cody y la lectura | [Vista previa del avatar](capturas.md#10--cody-personalizado) y toma de **Leer respuestas** debajo de **Sound**. Graba cómo se oye la placa y qué pasa al apagar el interruptor. | La placa convierte el texto en voz y recuerda el ajuste al reiniciar. [Resultado de la prueba](leer-respuestas.md) |
| 9. Cierre y costo | La placa en mano y una tarjeta con el costo real. | Cuenta cuánto gastaste y cuánto le costaría replicarlo a alguien que compra la placa. |

## Qué número va en el título

| Rubro | Qué usar |
| --- | --- |
| Placa | Precio pagado en el recibo o una cotización actual en MXN para la **1.8 V2**. Ya tenías la del video. |
| Cable USB-C | Cuenta el gasto si tuviste que comprar uno. |
| Envío e impuestos | En el costo de replicarlo, usa el total entregado del vendedor si tienes la cotización. |
| Batería o carcasa | Súmalas si las compras para la versión que aparece en el video. La prueba inicial fue por USB. |

Cuando tengas el total, puedes usar **«Armé mi propio Muse Charm por $___ MXN»** y decir al aire si hablas de lo que gastaste tú o de lo que cuesta replicarlo desde cero.

## Cierre sugerido

«Ya pude hablarle a Cody desde una placa que tenía guardada. Ahora hasta tiene sus lentes en la pantalla y puede leerme lo que responde. Lo siguiente que quiero probar es cuánto aguanta cuando lo desconecto del cable».
