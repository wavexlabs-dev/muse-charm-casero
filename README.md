# Armé mi propio Muse Charm con una ESP32

Un experimento de **Muse Labs** con una placa que ya tenía. Instalamos el SDK de Muse Gadgets en una **Waveshare ESP32-S3-Touch-AMOLED-1.8 V2** y la vinculamos con Cody. Pude mandarle un mensaje de voz desde la placa. Después le pusimos su avatar de peluche con lentes y agregamos un interruptor para que lea las respuestas en voz alta.

| Resultado | Cómo lo verificamos |
| --- | --- |
| Firmware instalado | La placa arrancó con `1.0.0+g5de5b371`. El registro mostró que inicializó la pantalla, el táctil y el audio. |
| Vinculación por Wi-Fi | La placa apareció en la app de Muse con «Última vez: Ahora». La consulta por USB reportó `paired=true` y `Online`. |
| Primer mensaje de voz | Pablo confirmó que pudo enviarlo desde el gadget a Muse. La toma de la prueba queda por grabar. |
| Cody personalizado | Instalamos el avatar de peluche crema con lentes negros. La compilación con lectura conserva ese avatar. |
| Lectura en voz alta | Una frase de prueba se reprodujo en la Waveshare y apareció solo como texto con el interruptor apagado. El ajuste se conservó al reiniciar. |

## Leer respuestas

Desde la pantalla de Cody, desliza a la izquierda y busca **Leer respuestas** debajo de **Sound**. Con el altavoz encendido, la placa lee las respuestas que recibe de Muse con una voz sintética en español de España. El interruptor guarda tu elección al reiniciar.

- [Firmware probado para la Waveshare 1.8 V2](firmware/waveshare-s3-18-v2/firmware-lectura.bin)
- [Guía de uso, compilación y verificación](docs/leer-respuestas.md)

## Material para el video

- [Guía paso a paso](docs/guia-paso-a-paso.md) con lo que hice en el Mac y lo que pidió la app.
- [Galería de capturas](docs/capturas.md) con la foto de la placa, las pantallas del instalador y de Muse, y extractos de la instalación.
- [Guion y lista de tomas](docs/guion-y-tomas.md) para grabar el tutorial y calcular el costo real.
- [Cómo personalizar a Cody](docs/personalizar-a-cody.md) y qué funciones podemos probar después.

El prototipo usa Wi-Fi y el SDK de Muse Gadgets. Las pruebas se hicieron con alimentación USB. Queda por medir la autonomía. [SDK de Muse Gadgets](https://github.com/facebookincubator/muse-gadget-sdk/tree/5de5b3715b68d3d564e707cf33830e3fb42e6020)

![Foto de la etiqueta de la Waveshare ESP32-S3-Touch-AMOLED-1.8 V2](assets/capturas/01-placa-v2.jpg)
