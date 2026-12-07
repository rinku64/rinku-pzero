# rinku-pzero

**Port nativo Linux de Fatal Frame / Project Zero (PS2 PAL)**

Juega al primer *Fatal Frame* (también llamado *Project Zero*) directamente en tu ordenador. No necesitas un emulador.

> **Lee esto primero**
> - Es un proyecto de aficionados, no oficial. No lo hace, ni lo aprueba, ni le da soporte Koei Tecmo, la dueña del juego.
> - Es un **hobby para aprender**. No lo hice desde cero: el trabajo grande es de Himuro y MikuPan. Yo lo pulí, arreglé errores y le añadí algunas mejoras.
> - **El juego no está incluido.** Necesitas tu propia copia del juego. Este proyecto solo te da el programa que lo ejecuta.
> - Usa solo archivos del juego y partidas guardadas que hayas hecho tú. Mira [SECURITY.es.md](SECURITY.es.md).
> - Todo lo de aquí es libre de usar y compartir con la licencia AGPL-3.0 (mira [Licencia](#licencia)).

Otros idiomas: [English](README.md)

---

## ¿Qué es esto?

*Fatal Frame* salió para la PlayStation 2 en 2001. Este proyecto hace que funcione en un ordenador normal, como un programa normal, en una ventana normal.

Está hecho sobre otros dos proyectos. Sin ellos no existiría:

- **Himuro** reconstruyó el código del juego para poder leerlo y reutilizarlo.
- **MikuPan** usó ese código para que el juego funcione en un PC.

Esta versión, **rinku-pzero**, es una copia (un "fork") de MikuPan con algunas mejoras y arreglos añadidos por rinku. La lista completa de lo añadido está en [CHANGES.es.md](CHANGES.es.md). La lista completa de agradecimientos está en [CREDITS.es.md](CREDITS.es.md).

## Qué funciona hoy

| | |
|---|---|
| Juego europeo (PAL, código **SLES-50821**) | Probado y jugable |
| Juego de EE. UU. (NTSC-U) | No lo hemos probado. Puede que funcione, pero no lo podemos asegurar |
| Juego japonés | **No** funciona |
| Linux | Probado |
| Windows | Se mantiene de MikuPan. La compilación automática en GitHub lo construye sin errores, pero nadie lo ha jugado todavía en Windows |
| macOS y Android | Quitados de esta versión |

Hasta ahora solo se ha probado en un ordenador: un Linux basado en Arch, una tarjeta gráfica NVIDIA, el escritorio Wayland y un mando Nintendo Switch Pro con cable. En otros equipos puede necesitar pequeños cambios.

---

## Cómo instalarlo y jugar

Son cuatro pasos. La parte lenta es el paso 3, y solo se hace una vez.

### Paso 1 — Consigue los archivos de tu juego

Necesitas estos elementos de **tu propia copia** del disco europeo (un archivo de imagen de disco que termina en `.iso`):

- `IMG_HD.BIN`
- `IMG_BD.BIN`
- las carpetas `MOVIE`, `MOVIE2` y `MOVIE5` (las escenas de vídeo)

Ponlos juntos en una carpeta, por ejemplo `~/Games/fatal-frame-data/`. Ocupan unos 2,7 GB.

Cómo sacarlos de la imagen del disco:

- Con cualquier programa que abra archivos `.iso`, como 7-Zip, copia esos elementos a tu carpeta.
- O, en Linux, abre una terminal dentro de tu carpeta y ejecuta:

```sh
bsdtar -xf "/ruta/a/tu-juego.iso" IMG_HD.BIN IMG_BD.BIN MOVIE MOVIE2 MOVIE5
```

Si faltan las carpetas `MOVIE`, el juego arranca igual, pero se saltan las escenas de vídeo sin avisar.

### Paso 2 — Instala las herramientas necesarias

Necesitas un compilador de C/C++ (GCC), CMake (versión 3.28 o más nueva), Ninja y git. También necesitas el controlador de tu tarjeta gráfica con soporte de Vulkan. La compilación descarga las demás librerías que necesita, así que hace falta conexión a internet.

En Linux basado en Arch (el que probamos):

```sh
sudo pacman -S base-devel cmake ninja git
```

En otros Linux, instala lo mismo con el gestor de paquetes de tu sistema. Si falta algo, la compilación se detiene y te dice qué necesita.

### Paso 3 — Compila el juego

Abre una terminal y ejecuta estas líneas una por una:

```sh
git clone https://github.com/rinku64/rinku-pzero.git
cd rinku-pzero
cmake --preset relwithdebinfo-eu
cmake --build --preset relwithdebinfo-eu
```

- La primera compilación es lenta (unos 10 minutos o más), porque también compila la herramienta que prepara los efectos gráficos. Después es mucho más rápida.
- `eu` significa el juego europeo. Es la versión que probamos.
- Usa por favor este preset. Una compilación "debug" es demasiado lenta y el juego se siente en cámara lenta.

### Paso 4 — A jugar

```sh
./cmake-build-relwithdebinfo-eu/MikuPan/MikuPan
```

La primera vez, una ventana te pide la carpeta con los archivos de tu juego. Elige la del paso 1. El juego la recuerda.

Si tu portátil tiene dos tarjetas gráficas (por ejemplo Intel y NVIDIA), puedes escribir `prime-run` delante del comando para usar la más potente.

---

## Mientras juegas

- Pulsa **F1** para abrir el menú de ajustes. Ahí puedes cambiar la imagen, el sonido y los controles.
- Para conservar tus cambios, elige **Settings → Save Configuration**.
- Puedes jugar con teclado y ratón, o con un mando. Los botones se cambian en **Settings → Input**.

### Opciones añadidas por esta versión

Las tres vienen **activadas por defecto**, y puedes apagar cada una.

| Opción | Dónde | Qué hace |
|---|---|---|
| Pause When Unfocused | Settings → Display | El juego se pausa y se silencia cuando haces clic en otra ventana |
| 4:3 TV Aspect (original) | Settings → Display | Muestra la imagen en 4:3, como se veía el juego en una tele |
| Original PS2 menus | Settings → Theme | Usa los menús del propio juego, igual que en la PlayStation 2. Guarda la configuración y reinicia el juego para aplicarla |

### Dónde se guardan tus cosas

Tus ajustes, tus partidas guardadas y tus capturas de pantalla están en esta carpeta:

```
~/.local/share/Mikompilation/MikuPan/
```

Copia esa carpeta de vez en cuando si quieres una copia de seguridad de tus partidas.

### Scripts de ayuda opcionales (Linux)

En la carpeta `scripts/linux/`:

- `fatal-frame.sh` inicia el juego y guarda un registro de cada vez que lo abres (en `~/.local/state/rinku-pzero/`). Si el juego se cierra solo, también escribe ahí un informe corto del cierre. Si tienes dos tarjetas gráficas y `prime-run`, usa la más potente.
- `install-desktop-entry.sh` pone el juego en el menú de aplicaciones, con un icono. Necesita ImageMagick.

### Problemas pequeños y soluciones rápidas

- **Los botones A y B parecen cambiados** en un mando de estilo Nintendo. Cámbialos en Settings → Input → Controller Mapping.
- **El juego se siente en cámara lenta.** Seguramente usas una compilación "debug". Vuelve a compilar con el preset `relwithdebinfo-eu` del paso 3.
- **El juego se cerró solo.** Ábrelo otra vez. Si sigue pasando, avísanos e incluye las últimas líneas que el juego escribió en la terminal.

---

## Licencia

Este proyecto es software libre con la **Licencia Pública General de Affero de GNU, versión 3** (AGPL-3.0). El texto completo está en el archivo [LICENSE](LICENSE). En resumen: puedes usarlo, estudiarlo, cambiarlo y compartirlo, siempre que mantengas la misma licencia y digas qué cambiaste.

Algunas partes vienen de otros proyectos que tienen sus propias licencias. Mira [CREDITS.es.md](CREDITS.es.md).

*Fatal Frame* y *Project Zero* son marcas registradas de sus dueños. Se usan aquí solo para decir con qué juego funciona.

---

## Para desarrolladores

- El código propio del juego (`src/ingame`, `src/graphics`, `src/outgame`, `src/data*`) viene de la decompilación Himuro, que coincide con el programa original de PlayStation 2.
- La parte de PC (`src/mikupan`, `sdk/`) reemplaza el hardware de la PlayStation 2 con SDL3, Vulkan (a través de SDL_GPU) y FFmpeg para los vídeos.
- Los presets sin `-eu` (por ejemplo `relwithdebinfo`) compilan para el juego de EE. UU. No los hemos probado.
- Cada cambio de esta versión está en [CHANGES.es.md](CHANGES.es.md), junto con el commit que lo contiene.
