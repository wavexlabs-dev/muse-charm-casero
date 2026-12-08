# EP5 · Guion para regrabar las escenas del avatar (corte v4.1)

Son 13 tomas. El minuto es donde está cada una en el corte v4.1 (9:49). La duración es la que tiene hoy, solo como
referencia: **no tienes que clavarla**. Yo ajusto la pantalla a lo que tú digas, no al revés.

**v2 del guion:** el texto ya trae las correcciones de la revisión de Codex (versión V2 de la placa, qué hace Codex y qué
haces tú, el precio en primera persona y el orden de los respaldos). Cámbialo con libertad para que suene a ti.

## Cómo grabarlo (recomendado)

1. **A cámara, en tu set, con el mismo encuadre de tus otras tomas.** Tu cara va en la burbuja, igual que el avatar
   ahora, así que la boca queda sincronizada sola.
2. **Una toma por escena.** Antes de cada una di el número en voz alta ("escena cinco") y deja un segundo de
   silencio antes y después. Si te equivocas, repite la frase completa ahí mismo; yo me quedo con la última.
3. **El mismo micrófono que en el resto del episodio.** Así tu voz suena igual en todo el video.
4. Mándame los clips como salgan de la cámara (sin editar), en una carpeta. Yo los transcribo, corto por energía
   del audio, los pongo en la burbuja sobre la misma pantalla y saco la v4.2.

Si no puedes grabarte a cámara, mándame solo el audio (mismo micrófono, mismas reglas). En ese caso quito la burbuja
y la pantalla va completa con tu voz encima.

## Qué se ve en cada escena

En todas hablas viendo a la cámara. Lo que cambia es qué ocupa la pantalla y qué tamaño tiene tu cara.

| Escena | Lo que se ve | Tu cara |
|---|---|---|
| 1 · Mi placa | Gráfico 3D de la placa con sus specs | Burbuja abajo a la derecha |
| 2 · Cuenta y token | Screenshare (gadgets.muse.ai) | Burbuja abajo a la derecha |
| 3 · Codex revisa la placa | Screenshare (Codex) | Burbuja abajo a la derecha |
| 4 · Codex instala el firmware | Screenshare (Codex) | Burbuja abajo a la derecha |
| 5 · Ready to pair | Screenshare (Codex) | Burbuja abajo a la derecha |
| 6 · Mandar el token | Screenshare (gadgets.muse.ai) | Burbuja abajo a la derecha |
| 7 · Vincular desde la app | Screenshare del celular | Burbuja abajo a la **izquierda** |
| 8 · Que se vea como tu Muse | Screenshare (Codex) | Burbuja abajo a la derecha |
| 9 · Codex crea la mini app | Screenshare (Codex) | Burbuja abajo a la derecha |
| 10 · Enfoque con Cody | Toma de cámara de la placa con el temporizador | Burbuja **chica** |
| 11 · Regresarla a cero (A) | Screenshare (Codex) | Burbuja abajo a la derecha |
| 12 · Regresarla a cero (B) | Screenshare (Codex) | Burbuja abajo a la derecha |
| 13 · Cierre | Gráfico 3D de la placa | Tu cara **grande**, media pantalla |

Resumen: 10 escenas con screenshare (2–9, 11, 12), 2 sobre el gráfico 3D (1 y 13) y 1 sobre la toma de la placa
(10). Ninguna es solo tú a pantalla completa; la que más se te acerca es el cierre. Si quieres que el cierre vaya
solo a cámara, sin la placa detrás, grábalo igual y me dices.

---

### 1 · Mi placa · 1:16 (≈ 17 s)

Pantalla · La placa 3D. En la ficha, agregar **V2** al nombre.

> Esta es la placa que yo usé. Es una Waveshare ESP32-S3 Touch AMOLED de 1.8 pulgadas, versión dos. Tiene pantalla táctil, Wi-Fi, micrófono, bocina y un botón que dice BOOT. Trae 16 megas de flash y 8 de PSRAM. Yo le hablo por aquí, y por la bocina escucho lo que me contesta Cody.

### 2 · Cuenta y token · 1:44 (≈ 17 s)

Pantalla · Muse Gadgets → Account → SDK tokens. Cubrir el valor completo del token.

> Primero entré a gadgets.muse.ai con mi cuenta de Meta. En Account, donde dice SDK tokens, creé uno. Ese token lo vamos a guardar en la placa para que Muse permita vincularla. La vinculación la vamos a confirmar desde el celular. El token guárdenlo en privado.

### 3 · Codex revisa la placa · 2:51 (≈ 34 s)

Pantalla · Las dos fotos, el prompt y el resultado de la revisión por USB.

> Conecté la placa a la Mac con un cable USB de datos. Abrí Codex y le mandé dos fotos, de frente y de atrás, junto con la página de Muse Gadgets. Le pregunté si esa ESP32 podía correr el firmware y qué pasos tenía que seguir. La etiqueta de atrás le sirvió para identificar la versión exacta. Por USB confirmó el chip, los 16 megas de flash y los 8 de PSRAM. Y sí, el SDK tenía soporte para mi placa.

### 4 · Codex instala el firmware · 3:30 (≈ 7 s)

Pantalla · El prompt «Hazlo tú…». Si la tarjeta está abreviada, puede quedarse así. En la grabación, Codex encontró en la Mac el firmware ya compilado para el perfil `s3-18`. Si la tarjeta se presenta como el prompt completo, el texto original es «Hazlo tú. Primero respalda la demo actual, luego instala el firmware de Muse y avísame cuando me toque poner el token y vincular la ESP32 desde mi celular».

> Mi modelo no aparecía en el instalador web, así que le pedí a Codex que instalara Muse por USB.

### 5 · Ready to pair · 3:49 (≈ 2 s)

Pantalla · Acercamiento a **Ready to pair**.

> Ya arrancó. Está lista para vincularse.

### 6 · Mandar el token · 3:58 (≈ 24 s)

Pantalla · Token seleccionado → Send your token to a gadget → Send token → puerto USB → Done.

> Ya con el firmware puesto, volví al instalador en Chrome y seleccioné mi token. Aquí usé “Send your token to a gadget”. Le di a “Send token” y elegí el puerto USB de la Waveshare. Cuando apareció “Done”, la placa se reinició con el token guardado. “Connect & install” es para instalar el firmware. Si ahí aparece su modelo exacto, pueden instalarlo y mandar el token desde esa misma página.

### 7 · Vincular desde la app · 4:27 (≈ 24 s)

Pantalla · Celular, con la burbuja a la izquierda. Terminar en **Conectado** o **Activo**. Cubrir la contraseña de Wi-Fi.

> Ahora sí, en el celular abrí Muse, entré a Configuración, Dispositivos, y activé “Permitir dispositivos de la comunidad”. Toqué el más, elegí mi MuseGadget y la app me pidió presionar el botón de la placa. Aquí vale la pena leer el aviso. El dispositivo tendrá acceso a mi Muse, incluso a sus mensajes y archivos. Acepté, elegí mi Wi-Fi de 2.4 gigahertz y ahí apareció “Conectado”.

### 8 · Que se vea como tu Muse · 6:04 (≈ 19 s)

Pantalla · Prompt del personaje y tabla del SDK. Dejar el desenlace de los lentes para la toma posterior donde se ve el cambio. Los lentes forman parte del dibujo integrado. Los cambios de look del celular se sincronizan al elegir My Muse con el gadget despierto y en línea.

> A estas alturas la placa ya estaba hablando con mi Cody. Lo que yo quería cambiar era cómo se veía. Codex me explicó las dos opciones que probamos. Con “My Muse” aparece la imagen que tengo en el celular y se actualiza si la cambio. Con “Built-in” podíamos dibujar a Cody en pixel art y hacer que reaccionara cuando lo tocara o le hablara. Primero probé “My Muse”.

### 9 · Codex crea la mini app · 7:45 (≈ 14 s)

Pantalla · El prompt de la primera app.

> Y ya con Cody en la placa, quise ir un paso más allá. Le pedí a Codex que me sugiriera nuestra primera app para este modelo. Y me propuso algo que me encantó. Un temporizador para concentrarme, con Cody acompañándome.

### 10 · Enfoque con Cody · 7:59 (≈ 16 s)

Pantalla · C1078, la Waveshare en mano con la app en 25:00. Si cabe, poner **Settings → Run apps** como texto de apoyo.

> Se llama Enfoque con Cody. Codex la programó y primero la probé en la Mac. Para usarla aquí, la placa necesita el firmware con soporte para apps y hay que activar “Run apps” en Settings. Le das a “Empezar” y Cody se pone a teclear contigo durante 25 minutos.

Frase opcional si hay tiempo o se muestra el final en la vista previa:

> Cuando terminas, Cody celebra y tú decides cuándo empezar los cinco minutos de descanso.

### 11 · Extra · Volver a la demo de fábrica · 8:17 (≈ 11 s)

Pantalla · Prompt de restauración.

> Un extra por si quieren regresar a la demo que traía la placa. De hecho, yo hice esto antes de instalar Muse, porque mi Waveshare ya tenía otro proyecto. Le pedí a Codex que la regresara a su firmware de fábrica.

### 12 · El respaldo y la imagen de Waveshare · 8:52 (≈ 17 s)

Pantalla · Respaldo, imagen oficial **V2**, pantalla negra y confirmación «Ya se ve».

> Codex respaldó lo que había en la placa. Y aquí pasó algo curioso. Al revisar una copia anterior que yo creía de fábrica, encontró otro proyecto mío, CodexMeter. Así que instaló la imagen oficial de Waveshare para la V2. La pantalla quedó negra porque la placa seguía en modo de descarga. La reinició y ahí sí volví a ver la demo.

### 13 · Cierre · 9:30 (≈ 20 s)

Pantalla · La placa 3D, con tu imagen grande. La tarjeta «una fracción del costo» puede quedarse.

> Y así quedó mi versión. A mí la placa me salió en unos ochocientos o novecientos pesos. Codex me ayudó con el firmware y programó la app. Yo le mandé el token a la placa y la vinculé desde mi celular. Y ahora tengo aquí a Cody, con sus lentes, y hasta un temporizador que hicimos para él. Cuéntenme en los comentarios, ¿qué app le pondrían ustedes a su placa? Nos vemos en el siguiente episodio de Mi Muse y Yo.

---

### Notas de edición

- **Dos respaldos distintos.** En la restauración se revisó una copia anterior que contenía CodexMeter. Después, al comenzar la instalación de Muse que se ve en este episodio, se respaldó la demo que ya estaba funcionando. La tarjeta de la escena 4 puede decir «prompt abreviado» si omite ese primer paso.
- **Token y Wi-Fi.** En los crudos aparecen el token y la contraseña de Wi-Fi. Comprobar el enmascarado en la exportación que se publique. Si el token de la demo quedó expuesto a terceros, revocarlo antes de difundir el video y vincular de nuevo el gadget con uno nuevo. [Guía de Meta sobre el token](https://github.com/facebookincubator/muse-gadget-sdk/blob/5de5b3715b68d3d564e707cf33830e3fb42e6020/esp32/README.md#2-build)
- **Lo que muestra la cámara.** C1078 muestra la app abierta en la Waveshare con 25:00. El final del bloque, la celebración y el botón para descansar se comprobaron en la vista previa que ejecuta el mismo archivo de la app. Si se inserta esa demostración, rotular «Vista previa en la Mac».
- **Precio.** En C1064 dices que la tuya te costó entre 800 y 900 pesos. Mantenerlo en primera persona. Si se compara con el producto oficial, Meta anunció el Muse Charm a 299 dólares en Estados Unidos. [Anuncio de Meta](https://about.fb.com/news/2026/12/meet-muse-charm-the-on-the-go-device-made-just-for-your-muse/amp/)
