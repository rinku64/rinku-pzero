# Seguridad

rinku-pzero es un proyecto de afición hecho por una sola persona. Esta página explica qué hace el programa, qué revisamos, de qué no puede protegerte y cómo avisar de un problema.

Otros idiomas: [English](SECURITY.md)

## Qué hace el programa

- **No usa internet.** No tiene código para conectarse a ningún servidor y no descarga nada mientras juegas. (Solo la *compilación* descarga sus librerías, una vez.)
- **No ejecuta otros programas.**
- Solo lee archivos de tu ordenador: los archivos del juego, tus partidas guardadas, tu archivo de ajustes (`mikupan.ini`) y, si los usas, tus propios archivos de reemplazo de textos.
- Solo escribe en su propia carpeta (ajustes, partidas guardadas, capturas) y en la carpeta de los registros.

## Qué revisamos

Para la versión 0.1.0 leímos todos los lugares donde el programa lee un archivo y pasamos un revisor automático de código por los principales. Corregimos esto:

- **Carga desde los archivos del juego.** Un archivo del juego dañado o alterado podía pedirle al programa que copiara más datos de los que caben en la memoria que imita a la PlayStation 2. Ahora cada carga se comprueba antes, y una carga que no cabe se omite y queda escrita en el registro. El cálculo de posiciones dentro del archivo grande del juego ya no puede desbordarse.
- **Archivo de ajustes.** Un tamaño muy grande de ventana, de imagen o de sombras en `mikupan.ini` podía hacer que el programa le pidiera a la tarjeta gráfica imágenes gigantes y se cerrara. Ahora esos tamaños tienen un máximo (16384). Los demás ajustes ya estaban limitados a rangos seguros.
- **Archivos de reemplazo de textos.** Un número con una cantidad enorme de cifras ya no causa un comportamiento indefinido.
- **Copias de texto** que no tenían límite de longitud se cambiaron por copias con la longitud indicada.
- **Librerías.** Las librerías que descarga la compilación ahora están fijadas a una versión exacta cada una (antes, una seguía una rama que puede cambiar). Así la compilación siempre es la misma y nadie puede cambiar una librería a nuestras espaldas. Las versiones están escritas en los archivos de la carpeta `cmake`.
- **Compilaciones automáticas en GitHub.** Ahora tienen los permisos mínimos que necesitan, las acciones que usan están fijadas a una versión exacta y no conservan la llave de acceso después de descargar el código.
- **Registros** del script de ayuda: se crean para que solo tu usuario pueda leerlos (pueden contener rutas de tu ordenador).

Lo que encontramos ya seguro: el cargador de partidas guardadas comprueba el tamaño y el contenido antes de aceptar un archivo, y las teclas y botones del mando que se leen del archivo de ajustes se comprueban para que estén dentro de su rango válido.

## De qué no puede protegerte

La lógica del juego es una copia fiel del programa de la PlayStation 2, y el juego original confía en sus datos. Por eso:

- **Usa solo archivos del juego que hayas sacado de tu propio disco.** Un archivo del juego alterado a propósito aún podría hacer que el juego se cierre, o algo peor. No uses archivos «parcheados» de fuentes en las que no confíes.
- **Usa solo partidas guardadas de confianza.** Una partida de un desconocido puede cerrar el juego.
- **Las librerías tienen sus propios fallos.** El reproductor de vídeo (FFmpeg), la librería de ventanas y gráficos (SDL) y las demás las hacen otras personas. Cuando una tenga una corrección de seguridad importante, la actualizaremos.

## Cómo avisar de un problema

Si encuentras un problema de seguridad (por ejemplo, un archivo que hace que el programa falle de forma peligrosa), por favor **no** publiques los detalles en un *issue* público.

- Usa el botón **Report a vulnerability** de la pestaña *Security* de este repositorio. Mantiene el aviso en privado.
- Si el botón no está, abre un *issue* que solo diga que encontraste un problema de seguridad, sin los detalles, y buscaremos una forma privada de hablar.

## Qué versiones reciben arreglos

Solo la última versión de la rama `main`.

## Nunca compartas

Por favor, nunca publiques en un *issue* los archivos del juego, tus partidas guardadas ni tu archivo de ajustes (`mikupan.ini`). Los archivos del juego tienen derechos de autor, y el archivo de ajustes puede contener las rutas de tus carpetas.
