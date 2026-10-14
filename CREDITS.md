# Credits

Other languages: [Español](CREDITS.es.md)

This project stands on the work of many people. Thank you to all of them.

This page says who made what, where each part comes from, and which license it has. What **rinku** added is listed on its own in [CHANGES.md](CHANGES.md).

---

## The two projects this one is built on

### Himuro — the game's code

- Link: <https://github.com/Mikompilation/Himuro>
- License: MIT. Copyright (c) 2024 Mikompilation. The license text is kept in [LICENSES/Himuro-MIT.txt](LICENSES/Himuro-MIT.txt), as the license requires.
- What it is: a team rebuilt the game's code, function by function, until it matched the original PlayStation 2 program exactly. This is what makes the real game logic available: the ghosts, the camera, the maps, the menus and the story.
- It is used here for the game's own code (the folders `src/ingame`, `src/graphics`, `src/outgame` and `src/data*`).
- The people who made it (from the project's history): **Claudio Baecchi** (who wrote most of the rebuilt code), William Adam-Grenier, Karas (karas84), Frozen Burnside, Ziemas and weirdbeardgame. The full list is here: <https://github.com/Mikompilation/Himuro/commits/main>

### MikuPan — the PC version

- Link: <https://github.com/Mikompilation/MikuPan>
- License: **AGPL-3.0** (this is why this project is also AGPL-3.0)
- What it is: it takes the code from Himuro and replaces everything that was PlayStation 2 hardware with something a PC understands. It is the base of this project, and almost everything you see in the **F1** settings menu comes from it.
- The people who made it, with the areas where they worked most (taken from the project's history):

| Person | Main work |
|---|---|
| William Adam-Grenier (also appears as wagrenier) | Graphics engine, user interface, the PlayStation 2 library replacement, build system, automatic builds, HDR |
| HikikoMarmy | New menus, mouse control, first-person camera, wide screen, visual effects, photo lighting |
| weirdbeardgame | PlayStation 2 library replacement and game code |
| Megaflan | Menu translations system, saving album photos as PNG, interface fixes |
| karas84 | HD font pictures (US version) |
| Ziemas | Contributions to the game code |
| cblock85 | macOS support (removed in this version) |
| Timothy O'Barr, gothrave | Small contributions |

This table is a summary. The full and exact list is in the MikuPan history: <https://github.com/Mikompilation/MikuPan/commits/main>

### The logo

The MikuPan logo (`resources/mikupan.png`) was made by **prinsep**.

---

## Libraries used

None of these were changed by us. The build downloads them from their own pages, and each one keeps its own license. Please read them there.

| Library | What it is used for | Address |
|---|---|---|
| SDL3 | Window, keyboard, mouse, controllers, sound and graphics | <https://github.com/libsdl-org/SDL> |
| SDL_shadercross | Prepares the graphics effects (shaders) | <https://github.com/libsdl-org/SDL_shadercross> |
| FFmpeg | Plays the video scenes | <https://github.com/FFmpeg/FFmpeg> |
| RmlUi | The redesigned game menus | <https://github.com/mikke89/RmlUi> |
| FreeType | Draws the menu text | <https://github.com/freetype/freetype> |
| Dear ImGui | The F1 settings menu | <https://github.com/ocornut/imgui> |
| cimgui | Lets the game code (written in C) use Dear ImGui | <https://github.com/cimgui/cimgui> |
| ImPlot | Graphs in the F1 menu | <https://github.com/epezent/implot> |
| imgui_toggle | On/off switches in the F1 menu | included in `extern/imgui_toggle` |
| spdlog | Writes the game log | <https://github.com/gabime/spdlog> |
| cglm | 3D math | <https://github.com/recp/cglm> |
| xxHash | Fast checks of data | <https://github.com/Cyan4973/xxHash> |
| inipp | Reads and writes the settings file | <https://github.com/mcmtroffaes/inipp> |

The folder `extern/ffmpeg` has FFmpeg files for Windows, with their own `LICENSE` file.

The file `resources/gamecontrollerdb.txt` is a list that tells the game how the buttons of many different controllers are arranged. It comes from the SDL_GameControllerDB project: <https://github.com/mdqinc/SDL_GameControllerDB>

## Fonts

| Font | Made by | License | Used for |
|---|---|---|---|
| C059 | URW++ | AGPL-3.0 with a font exception (see `resources/fonts/C059-LICENSE.txt`) | Text of the F1 menu and of the redesigned menus |
| URW Chancery | URW++ | GPL (see `resources/fonts/URW-Chancery-LICENSE.txt`) | Decorative text in the menus |

---

## Projects we learned from

We read these projects to understand how a port like this can be organized. **No code from them is used here.** They deserve a thank-you anyway.

- **ico-pc** by nathanialf — <https://github.com/nathanialf/ico-pc>
- **PS2Recomp** by ran-j — <https://github.com/ran-j/PS2Recomp>
- The other open projects that rebuild PlayStation 2 games, which showed that this kind of work is possible.

---

## The original game

*Fatal Frame* (*Project Zero* in Europe) was created by **Tecmo**, now part of **Koei Tecmo**. The characters, the story, the music, the pictures and the videos belong to them. This project does not include any of that. You need your own copy of the game.

---

## This port: rinku-pzero

- **rinku** — made this version: the changes, fixes and options listed in [CHANGES.md](CHANGES.md).

Copyright of the changes in [CHANGES.md](CHANGES.md): 2026, rinku. Everything else belongs to the people named above. Nothing here replaces or removes their names.

---

## License

The whole project is under the **GNU Affero General Public License, version 3** (see the file [LICENSE](LICENSE)). The libraries and fonts above keep their own licenses.

Because of this license, if you change this project and let other people use your version, you must also share your changes under the same license.
