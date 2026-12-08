# Armé mi propio Muse Charm con una ESP32

Con una **Waveshare ESP32-S3-Touch-AMOLED-1.8 V2**, el SDK de Muse Gadgets y mi celular, vinculé la placa con Cody. Puedo hablarle con el botón BOOT, ver su imagen de Muse o usar el Cody de pixel art con lentes que reacciona cuando escucha y habla. Nuestra primera app es **Enfoque con Cody**, un temporizador de 25 minutos con cinco de descanso.

![Cody de pixel art con lentes negros, escuchando y reaccionando](assets/cody-reacciones.gif)

## Por dónde empezar

| Quiero… | Qué abrir |
| --- | --- |
| Probar el temporizador en la computadora | [Descargar la vista previa](https://raw.githubusercontent.com/wavexlabs-dev/muse-charm-casero/main/apps/enfoque-con-cody/vista-previa.html). Guarda el archivo como HTML y ábrelo en el navegador. Ejecuta el mismo WebAssembly que la placa. |
| Preparar una Waveshare V2 desde cero | [Identificar la placa y respaldarla](docs/guia-paso-a-paso.md#1-identificar-la-placa-y-respaldar-la-memoria), [instalar el firmware con apps](docs/firmware-con-apps.md) y [enviar el token y vincular desde el celular](docs/guia-paso-a-paso.md#5-enviar-el-token-desde-el-navegador). |
| Agregar el temporizador a una placa Muse | [Instalar Enfoque con Cody](apps/enfoque-con-cody/README.md). Si aún no aparece **Run apps** en Settings, empieza por el firmware. |
| Usar la imagen del celular o el dibujo animado | [Elegir My Muse o Built-in](docs/personalizar-a-cody.md). |
| Activar la lectura de respuestas por la bocina | [Firmware de lectura y prueba de voz](docs/leer-respuestas.md). El interruptor **Leer respuestas** está en esta variante. |
| Volver a la demo original de Waveshare | [Recuperar el firmware oficial V2](docs/restaurar-fabrica.md). |

## Qué probamos

- **Voz y vinculación.** Enviamos voz desde la placa al chat de Cody. Por USB comprobamos Wi-Fi conectado, `paired=true` y `Online`. Al actualizar solo la aplicación de la placa se conservó la vinculación.
- **Avatares.** Probamos la imagen fija de **My Muse** y dejamos seleccionado **Built-in** para conservar a Cody con lentes y sus reacciones.
- **Enfoque con Cody.** En el episodio se ve la Waveshare con el temporizador en **25:00**. En la vista previa comprobamos además pausa, reanudación, fin del bloque, celebración y descanso.
- **Lectura.** En su propia variante de firmware probamos el audio en español, el modo de solo texto y que el interruptor recordara la elección después del reinicio.

[Guion revisado del episodio 5 · 13 tomas](docs/episodio-5.md) · [Galería del montaje](docs/capturas.md) · [Plan de grabación inicial](docs/guion-y-tomas.md) · [SDK de Muse Gadgets usado en el proyecto](https://github.com/facebookincubator/muse-gadget-sdk/tree/5de5b3715b68d3d564e707cf33830e3fb42e6020)
