# Lo que añade rinku-pzero

Otros idiomas: [English](CHANGES.md)

**Esta página es nuestra parte.** Todo lo que aparece aquí lo añadió **rinku** sobre [MikuPan](https://github.com/Mikompilation/MikuPan). Antes no estaba en MikuPan. El resto del juego, y el trabajo de las personas que hicieron MikuPan y Himuro, se agradece en [CREDITS.es.md](CREDITS.es.md).

Estos cambios se hicieron en **octubre de 2026**, sobre el commit `ec204d7` de MikuPan. La licencia (AGPL-3.0) pide que digamos que esta es una versión modificada y cuándo se cambió.

Cada punto dice qué cambia **para ti como jugador**. Si te gusta leer código, la última sección explica dónde encontrar cada cambio.

---

## En resumen

| | |
|---|---|
| **3 opciones nuevas** | Pausar al salir de la ventana, imagen 4:3 como en una tele, y los menús originales de la PS2 |
| **Cambios de escena más suaves** | Vuelve el fundido cruzado de la PlayStation 2 y desaparece el destello negro entre escenas |
| **Errores arreglados** | Luces mal puestas, fantasmas, gotas de sangre, álbum de fotos, objetos curativos, guardado, y un cierre al arrancar en algunos equipos |
| **Hecho para Linux** | Probado en Linux con el juego europeo. Se quitaron Android, macOS y Metal |
| **Proyecto más limpio** | Se quitaron unas 40 000 líneas de código que aquí no hacían falta |

---

## 1. Opciones nuevas

Las encuentras en el menú **F1**. Las tres vienen **activadas por defecto**, y cada una se puede apagar.

### Pause When Unfocused
*Settings → Display*

Cuando haces clic en otra ventana, el juego se pausa y se silencia. Cuando vuelves, continúa desde el mismo punto. También detiene las escenas de vídeo y su sonido, para que no te pierdas nada.

### 4:3 TV Aspect (original)
*Settings → Display*

En una tele, la PlayStation 2 mostraba la imagen con forma 4:3. En un ordenador, esa misma imagen suele verse demasiado ancha. Esta opción la muestra como la tele. El ratón sigue apuntando al lugar correcto.

### Original PS2 menus
*Settings → Theme*

Usa los menús del propio juego (pantalla de título, selección de modo, opciones, guardar y cargar, los puntos de guardado), exactamente como en la PlayStation 2. MikuPan tiene menús rediseñados; con esta opción puedes elegir los originales. Elige **Settings → Save Configuration** y reinicia el juego para aplicarla.

---

## 2. Los cambios de escena se ven como en el original

En la PlayStation 2, un cambio de escena se desvanece con suavidad. En el PC eso no funcionaba bien. Arreglamos cuatro cosas:

- **Vuelve el fundido cruzado.** Cuando la cámara salta a otra vista, cuando levantas la cámara y cuando aparece un fantasma, la imagen anterior se desvanece en la nueva, como en la PlayStation 2. MikuPan desvanecía la imagen nueva sobre sí misma, así que el fundido no se veía.
- **Se acabó el destello negro.** Muchos vídeos empiezan con la pantalla en blanco, y el juego también se funde a blanco entre escenas. MikuPan dibujaba un destello negro corto en medio. Ahora el blanco pasa directo al vídeo.
- **Los vídeos ya no entran desde negro.** MikuPan había añadido un fundido al inicio de cada vídeo. El juego original no lo tiene, así que lo quitamos.
- **El efecto de captura de pantalla usa la imagen correcta.** Cuando abres la pantalla de pausa o un menú, el juego congela la imagen anterior, como hace la PlayStation 2. Antes podía faltarle la última capa de la información en pantalla, y en el modo batalla podía salir vacía.

## 3. Un juego más fluido

- **El rollo de película de OPCIONES ya no se detiene.** Con los menús originales, el rollo que abre la pantalla de opciones se quedaba congelado un momento. Ahora se abre de inmediato.
- **Hacer fotos y algunos efectos ya no causan tirones.** Cinco efectos que se ejecutan en cada imagen (entre ellos los de la pantalla de carga y el Game Over) copiaban la imagen completa desde la tarjeta gráfica al procesador y de vuelta. Ahora solo lo hacen cuando de verdad hace falta. Además, la cámara ya no espera a la tarjeta gráfica en mitad de una imagen.
- **Menos memoria gráfica usada.** Se quitó una copia sin uso del historial de imágenes (unos 20 MB).
- **Muchas menos imágenes lentas.** El juego debe dibujar una imagen nueva cada 1/60 de segundo. En una pelea con fantasmas, unas 7 de cada 100 imágenes llegaban tarde; ahora es menos de 1 de cada 100. Lo medimos con el diagnóstico del propio juego y con un perfilador, y estos son los cambios principales:
  - Las texturas se copian mucho más rápido a la memoria de vídeo que imita a la PlayStation 2, con exactamente el mismo resultado.
  - Los modelos y texturas nuevos se mandan a la tarjeta gráfica de una sola vez, en vez de en cientos de trozos pequeños, y las texturas comparten sus ajustes en vez de crear unos nuevos cada vez.
  - **Las escenas de vídeo en tiempo real van más fluidas.** Un pequeño arreglo en SDL (la librería que habla con la tarjeta gráfica) quita una comprobación que se hacía cada vez más lenta con cada modelo en pantalla.
  - **Las apariciones de fantasmas y la pantalla de la foto** leen la imagen de la tarjeta gráfica en un tercio del tiempo. Este cambio viene del propio autor de MikuPan, William Adam-Grenier, en una rama que aún no está terminada; nosotros lo adaptamos.
- **Guardar una foto ya no provoca un pequeño tirón.** La foto ahora se prepara en segundo plano mientras la miras, en vez de toda de golpe al guardarla. Las fotos guardadas son exactamente iguales que antes.
- Cada una de estas mejoras se puede apagar con un ajuste, por si algún día da problemas en otro ordenador.

---

## 4. Errores arreglados

Revisamos el código y lo comparamos con el juego original de PlayStation 2, línea por línea cuando importaba. Estos son los problemas reales que encontramos y arreglamos:

- **Luces mal puestas o un cierre en algunas escenas.** En escenas sin habitación, el juego leía memoria que no debía leer.
- **Fantasmas.** Dos tipos de fantasmas empezaban con un valor basura sobrante. Un tercer tipo usaba números de modelo y de animación equivocados en la versión europea.
- **Gotas de sangre en los muebles.** Se leían de un lugar equivocado de la memoria. Ahora usan la tabla correcta, como en el original.
- **Álbum de fotos.** La flecha de desplazamiento escribía fuera de su propia memoria cada vez que se dibujaba. Además, una función del álbum podía terminar sin dar respuesta, lo que puede cerrar el juego en compilaciones optimizadas.
- **Objetos curativos.** MikuPan no te dejaba usar un objeto curativo con la salud llena, y eso impedía curar un estado alterado. Ahora funcionan como en el original. El botón de curación rápida sigue sin gastar un objeto cuando no lo necesitas.
- **Álbum y partidas en la versión europea.** El álbum usaba el código del juego de EE. UU. Ahora usa el correcto.
- **Guardado.** Un nombre de partida demasiado largo, y una carpeta con más archivos de los esperados, podían escribir fuera de la memoria. Los dos casos están arreglados.
- **Números equivocados en los mensajes de error** del registro del juego. Esto ayuda a quien tenga que buscar un problema.
- **Cierre al arrancar en algunos equipos.** Con tarjetas gráficas NVIDIA y el escritorio Wayland, el juego se cerraba un instante después de abrirse. La causa era una segunda conexión al controlador gráfico que creaba el menú de ajustes. Ya no se crea.
- **Problemas de texto con las fuentes HD.** Dos errores pequeños en cómo se buscaban y se liberaban las imágenes de fuente HD podían hacer desaparecer el texto. Los arreglamos. También descubrimos que esas imágenes HD estaban dibujadas solo para el juego de **EE. UU.** En el juego europeo hacían que los acentos y las letras se vieran mal, así que allí están apagadas y se usa la fuente original. El menú de ajustes muestra "US version only".

### Cómo lo comprobamos

- Comparamos el código con Himuro en cada diferencia entre el juego europeo y el de EE. UU. MikuPan ya las tenía todas.
- MikuPan escribió por su cuenta 1604 funciones, porque Himuro todavía no las había reconstruido. Comparamos los números de cada una con la versión verificada. 1407 coinciden exactamente. Revisamos las demás a mano, y así se encontraron las gotas de sangre, los objetos curativos y un fantasma.
- Compilamos los archivos que cambiamos con avisos extra activados. Ninguna de las líneas que escribimos genera un aviso.

---

## 5. Hecho para Linux

- **Probado en Linux** con el juego europeo, una tarjeta NVIDIA, Wayland y un mando Nintendo Switch Pro.
- **Compila con un compilador moderno.** Con GCC 16, la herramienta que prepara los efectos gráficos se detenía con un error por un aviso inofensivo. Ahora ese aviso se ignora, y la compilación funciona otra vez.
- **Solo Linux y Windows.** Quitamos Android, macOS y los sistemas gráficos extra. Son 172 archivos y unas 39 000 líneas. Windows sigue en el código. La compilación automática en GitHub lo construye sin errores, pero **no lo hemos jugado** en Windows.
- **Los archivos de compilación están más ordenados.** Algunos archivos de código estaban listados dos veces. Ahora cada uno aparece una sola vez.
- **Una fuente libre.** Los menús usaban una fuente que no se podía compartir libremente. Ahora usan **C059**, que sí. El texto propio del juego no se ve afectado.
- **Scripts de ayuda** (`scripts/linux/`). Uno inicia el juego, guarda el registro de las dos últimas veces y escribe un informe si el juego se cierra solo. El otro pone el juego en el menú de aplicaciones, con un icono.
- **Nuestro nombre junto al de MikuPan.** El programa sigue llamándose MikuPan, porque es el proyecto del que viene. Añadimos dos líneas que dicen que es el port no oficial **rinku-pzero**, con su dirección. Las ves en **F1 → Info**, y en la pantalla de título si usas los menús rediseñados.
- **Limpieza.** Quitamos restos de código de Android y macOS, funciones sin uso y algunas variables sin uso.
- **Carga de archivos más segura.** Antes, un archivo del juego dañado o alterado podía hacer que el programa copiara más datos de los que caben en la memoria que imita a la PlayStation 2. Ahora cada carga se comprueba antes, una carga que no cabe se omite y queda escrita en el registro, y los cálculos de posiciones dentro del archivo grande del juego ya no pueden desbordarse.
- **Archivo de ajustes más seguro.** Los tamaños muy grandes de ventana, de imagen o de sombras en `mikupan.ini` ahora tienen un máximo, para que un valor equivocado no haga que el juego pida imágenes gigantes y se cierre. Los números con una cantidad enorme de cifras en los archivos de reemplazo de textos se leen de forma segura.
- **Versiones fijas de las librerías.** Cada librería que descarga la compilación está fijada a una versión exacta. Antes, una de ellas seguía una rama que puede cambiar.
- **Compilaciones automáticas en GitHub más seguras.** Tienen los permisos mínimos que necesitan, sus acciones están fijadas a una versión exacta y Dependabot propone actualizaciones para ellas.
- **Registros privados.** El script de ayuda crea los registros para que solo tu usuario pueda leerlos.
- **Código más seguro en compilaciones optimizadas.** Un punto leía números de una forma que una compilación optimizada tiene permiso para romper. Lo reescribimos de forma segura.

---

## 6. Lo que no cambiamos

- El juego en sí: la historia, los fantasmas, los mapas y las reglas son los del original.
- **No se incluye ningún archivo del juego.** Necesitas tu propia copia.
- Tus ajustes y partidas guardadas quedan en el mismo lugar que usa MikuPan (`~/.local/share/Mikompilation/MikuPan/`), así que no pierdes nada si vienes de MikuPan.

## 7. Cosas que probamos y decidimos dejar fuera

Las probamos, pero no quedaron lo bastante bien, así que **no** están en esta versión:

- Dos grupos de ajustes ya preparados ("Original" y "Enhanced").
- Una herramienta que instala el juego desde la imagen del disco.
- Un paquete AppImage.
- Iconos de botones de Xbox y de Nintendo en los menús.
- Fuentes HD nuevas para el juego europeo.
- Un cambio en el efecto de imagen de tele antigua (CRT).

## 8. Límites conocidos

- Solo se ha probado el juego **europeo**. El de EE. UU. puede que funcione. El japonés no.
- El juego siempre va a **60 imágenes por segundo**, igual que en MikuPan, aunque el original europeo podía ir a 50.
- Solo se probó Linux.
- Se probó en un solo ordenador, así que otras tarjetas gráficas o escritorios pueden mostrar problemas que no hemos visto.

---

## 9. Dónde encontrar cada cambio (para desarrolladores)

Todo el trabajo está en pocos pasos claros, guardados en la historia del proyecto. El último commit de MikuPan antes de nuestro trabajo es `ec204d7`. Para ver todo lo que cambiamos:

```sh
git log --oneline ec204d7..HEAD
git diff ec204d7..HEAD
```

| Commit | Qué hace |
|---|---|
| `ff48088` | Quita Android y los archivos gráficos extra (172 archivos) |
| `661d202` | Compila solo para Linux y Windows, y arregla la compilación con GCC 16 |
| `7c26b60` | Usa la fuente libre C059 en los menús |
| `b54a6fe` | Los arreglos de errores de la sección 4 |
| `86bfede` | Quita restos de código de Android/macOS y código sin uso |
| `98958f0` | Las opciones y mejoras de las secciones 1, 2 y 3 |
| `4958d61` | Añade los scripts de ayuda para Linux |
| `efcee03` | Quita la carpeta sobrante de shaders de macOS de las compilaciones automáticas |
| `8f98c16` | Muestra el nombre de este port junto al de MikuPan en el menú F1 y en la pantalla de título |
| `d77f1f3` | Comprueba cada carga de los archivos del juego y pone límite a los valores grandes de ajustes |
| `7585f20` | Fija las versiones de las librerías y hace más estrictas las compilaciones automáticas |
| `788919d` | Explica lo que hace el programa en cuanto a seguridad |
| `c9b5dad` | Menos trabajo por imagen y menos tirones (sección 3) |
| `1c50e5e` | Lecturas de pantalla más rápidas y el arreglo de SDL para las escenas (sección 3) |
| `42c6066` | Guarda las fotos sin una imagen larga (sección 3) |

En total: unos 280 archivos cambiados, unas 3300 líneas añadidas y unas 40 500 quitadas. La mayoría de las líneas quitadas son los archivos de Android y macOS.
