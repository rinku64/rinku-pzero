# Créditos

Otros idiomas: [English](CREDITS.md)

Este proyecto se apoya en el trabajo de mucha gente. Gracias a todos.

Esta página dice quién hizo qué, de dónde viene cada parte y qué licencia tiene. Lo que añadió **rinku** está aparte, en [CHANGES.es.md](CHANGES.es.md).

---

## Los dos proyectos sobre los que está hecho

### Himuro — el código del juego

- Enlace: <https://github.com/Mikompilation/Himuro>
- Licencia: MIT. Derechos de autor (c) 2024 Mikompilation. El texto de la licencia se conserva en [LICENSES/Himuro-MIT.txt](LICENSES/Himuro-MIT.txt), como exige la propia licencia.
- Qué es: un equipo reconstruyó el código del juego, función por función, hasta que coincidió exactamente con el programa original de PlayStation 2. Gracias a eso tenemos la lógica real del juego: los fantasmas, la cámara, los mapas, los menús y la historia.
- Se usa aquí para el código propio del juego (las carpetas `src/ingame`, `src/graphics`, `src/outgame` y `src/data*`).
- Las personas que lo hicieron (según la historia del proyecto): **Claudio Baecchi** (quien escribió la mayor parte del código reconstruido), William Adam-Grenier, Karas (karas84), Frozen Burnside, Ziemas y weirdbeardgame. La lista completa está aquí: <https://github.com/Mikompilation/Himuro/commits/main>

### MikuPan — la versión para PC

- Enlace: <https://github.com/Mikompilation/MikuPan>
- Licencia: **AGPL-3.0** (por eso este proyecto también es AGPL-3.0)
- Qué es: toma el código de Himuro y cambia todo lo que era hardware de PlayStation 2 por algo que un PC entiende. Es la base de este proyecto, y casi todo lo que ves en el menú **F1** viene de ahí.
- Las personas que lo hicieron, con las áreas donde más trabajaron (según la historia del proyecto):

| Persona | Trabajo principal |
|---|---|
| William Adam-Grenier (también aparece como wagrenier) | Motor gráfico, interfaz, reemplazo de las librerías de PlayStation 2, sistema de compilación, compilaciones automáticas, HDR |
| HikikoMarmy | Menús nuevos, control con ratón, cámara en primera persona, pantalla ancha, efectos visuales, iluminación de las fotos |
| weirdbeardgame | Reemplazo de las librerías de PlayStation 2 y código del juego |
| Megaflan | Sistema de traducciones de los menús, guardar las fotos del álbum como PNG, arreglos de la interfaz |
| karas84 | Imágenes de fuente en HD (versión de EE. UU.) |
| Ziemas | Contribuciones al código del juego |
| cblock85 | Soporte para macOS (quitado en esta versión) |
| Timothy O'Barr, gothrave | Contribuciones pequeñas |

Esta tabla es un resumen. La lista completa y exacta está en la historia de MikuPan: <https://github.com/Mikompilation/MikuPan/commits/main>

### El logotipo

El logotipo de MikuPan (`resources/mikupan.png`) lo hizo **prinsep**.

---

## Librerías que se usan

Ninguna fue modificada por nosotros. La compilación las descarga de sus propias páginas, y cada una conserva su propia licencia. Léelas allí, por favor.

| Librería | Para qué se usa | Dirección |
|---|---|---|
| SDL3 | Ventana, teclado, ratón, mandos, sonido y gráficos | <https://github.com/libsdl-org/SDL> |
| SDL_shadercross | Prepara los efectos gráficos (shaders) | <https://github.com/libsdl-org/SDL_shadercross> |
| FFmpeg | Reproduce las escenas de vídeo | <https://github.com/FFmpeg/FFmpeg> |
| RmlUi | Los menús rediseñados del juego | <https://github.com/mikke89/RmlUi> |
| FreeType | Dibuja el texto de los menús | <https://github.com/freetype/freetype> |
| Dear ImGui | El menú de ajustes F1 | <https://github.com/ocornut/imgui> |
| cimgui | Deja que el código del juego (escrito en C) use Dear ImGui | <https://github.com/cimgui/cimgui> |
| ImPlot | Gráficas del menú F1 | <https://github.com/epezent/implot> |
| imgui_toggle | Interruptores de encendido/apagado del menú F1 | incluida en `extern/imgui_toggle` |
| spdlog | Escribe el registro del juego | <https://github.com/gabime/spdlog> |
| cglm | Matemáticas en 3D | <https://github.com/recp/cglm> |
| xxHash | Comprobaciones rápidas de datos | <https://github.com/Cyan4973/xxHash> |
| inipp | Lee y escribe el archivo de ajustes | <https://github.com/mcmtroffaes/inipp> |

La carpeta `extern/ffmpeg` tiene archivos de FFmpeg para Windows, con su propio archivo `LICENSE`.

El archivo `resources/gamecontrollerdb.txt` es una lista que le dice al juego cómo están distribuidos los botones de muchos mandos distintos. Viene del proyecto SDL_GameControllerDB: <https://github.com/mdqinc/SDL_GameControllerDB>

## Fuentes de letra

| Fuente | Hecha por | Licencia | Se usa para |
|---|---|---|---|
| C059 | URW++ | AGPL-3.0 con una excepción para fuentes (mira `resources/fonts/C059-LICENSE.txt`) | Texto del menú F1 y de los menús rediseñados |
| URW Chancery | URW++ | GPL (mira `resources/fonts/URW-Chancery-LICENSE.txt`) | Texto decorativo de los menús |

---

## Proyectos de los que aprendimos

Leímos estos proyectos para entender cómo se puede organizar un port como este. **No se usa código suyo aquí.** Aun así merecen un agradecimiento.

- **ico-pc**, de nathanialf — <https://github.com/nathanialf/ico-pc>
- **PS2Recomp**, de ran-j — <https://github.com/ran-j/PS2Recomp>
- Los demás proyectos abiertos que reconstruyen juegos de PlayStation 2, que demostraron que este tipo de trabajo es posible.

---

## El juego original

*Fatal Frame* (*Project Zero* en Europa) fue creado por **Tecmo**, hoy parte de **Koei Tecmo**. Los personajes, la historia, la música, las imágenes y los vídeos les pertenecen. Este proyecto no incluye nada de eso. Necesitas tu propia copia del juego.

---

## Este port: rinku-pzero

- **rinku** — hizo esta versión: los cambios, arreglos y opciones que están en [CHANGES.es.md](CHANGES.es.md).

Derechos de autor de los cambios de [CHANGES.es.md](CHANGES.es.md): 2026, rinku. Todo lo demás pertenece a las personas nombradas arriba. Nada de esto reemplaza ni borra sus nombres.

---

## Licencia

Todo el proyecto está bajo la **Licencia Pública General de Affero de GNU, versión 3** (mira el archivo [LICENSE](LICENSE)). Las librerías y fuentes de arriba conservan sus propias licencias.

Por esta licencia, si cambias este proyecto y dejas que otras personas usen tu versión, también debes compartir tus cambios con la misma licencia.
