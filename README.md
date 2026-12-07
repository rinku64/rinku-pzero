# rinku-pzero

**Native Linux port of Fatal Frame / Project Zero (PS2 PAL)**

Play the first *Fatal Frame* (also called *Project Zero*) straight on your computer. No emulator needed.

> **Please read first**
> - This is an unofficial fan project. It is not made, approved or supported by Koei Tecmo, the owner of the game.
> - It is a **hobby project to learn**. I did not make it from scratch: the big work is by Himuro and MikuPan. I polished it, fixed bugs and added some improvements.
> - **The game is not included.** You need your own copy of the game. This project only gives you the program that runs it.
> - Only use game files and saved games that you made yourself. See [SECURITY.md](SECURITY.md).
> - Everything here is free to use and share under the AGPL-3.0 license (see [License](#license)).

Other languages: [Español](README.es.md)

---

## What is this?

*Fatal Frame* came out on the PlayStation 2 in 2001. This project lets it run on a normal computer, as a normal program, in a normal window.

It is built on top of two other projects. Without them it would not exist:

- **Himuro** rebuilt the game's code so it can be read and reused.
- **MikuPan** used that code to make the game run on a PC.

This version, **rinku-pzero**, is a copy (a "fork") of MikuPan with some improvements and fixes added by rinku. The full list of what was added is in [CHANGES.md](CHANGES.md). The full list of thanks is in [CREDITS.md](CREDITS.md).

## What works today

| | |
|---|---|
| European game (PAL, code **SLES-50821**) | Tested and playable |
| US game (NTSC-U) | Not tested by us. It may work, but we cannot promise it |
| Japanese game | Does **not** work |
| Linux | Tested |
| Windows | Kept from MikuPan. The automatic build on GitHub compiles it without errors, but nobody has played it on Windows yet |
| macOS and Android | Removed from this version |

So far this has been tested on one computer: an Arch-based Linux, an NVIDIA graphics card, the Wayland desktop, and a Nintendo Switch Pro controller with a cable. On other setups it may need small changes.

---

## How to install and play

There are four steps. The slow part is step 3, and you only do it once.

### Step 1 — Get your game files

You need these items from **your own copy** of the European disc (a disc image file ending in `.iso`):

- `IMG_HD.BIN`
- `IMG_BD.BIN`
- the folders `MOVIE`, `MOVIE2` and `MOVIE5` (the video scenes)

Put them together in one folder, for example `~/Games/fatal-frame-data/`. They need about 2.7 GB of space.

How to take them out of the disc image:

- With any program that opens `.iso` files, such as 7-Zip, copy those items into your folder.
- Or, on Linux, open a terminal inside your folder and run:

```sh
bsdtar -xf "/path/to/your-game.iso" IMG_HD.BIN IMG_BD.BIN MOVIE MOVIE2 MOVIE5
```

If the `MOVIE` folders are missing, the game still starts, but the video scenes are skipped without any warning.

### Step 2 — Install the tools you need

You need a C/C++ compiler (GCC), CMake (version 3.28 or newer), Ninja and git. You also need the driver for your graphics card with Vulkan support. The build downloads the other libraries it needs, so you need an internet connection.

On Arch-based Linux (the one we tested):

```sh
sudo pacman -S base-devel cmake ninja git
```

On other Linux systems, install the same things with your own package manager. If something is missing, the build stops and tells you what it needs.

### Step 3 — Build the game

Open a terminal and run these lines one by one:

```sh
git clone https://github.com/rinku64/rinku-pzero.git
cd rinku-pzero
cmake --preset relwithdebinfo-eu
cmake --build --preset relwithdebinfo-eu
```

- The first build is slow (about 10 minutes or more), because it also builds the tool that prepares the graphics effects. After that, it is much faster.
- `eu` means the European game. This is the version we tested.
- Please use this preset. A "debug" build is too slow, and the game feels like slow motion.

### Step 4 — Play

```sh
./cmake-build-relwithdebinfo-eu/MikuPan/MikuPan
```

The first time, a window asks for the folder with your game files. Choose the one from step 1. The game remembers it.

If your laptop has two graphics cards (for example Intel and NVIDIA), you can write `prime-run` in front of the command to use the stronger one.

---

## While you play

- Press **F1** to open the settings menu. There you can change the picture, the sound and the controls.
- To keep your changes, choose **Settings → Save Configuration**.
- You can play with keyboard and mouse, or with a game controller. You can change the buttons in **Settings → Input**.

### Options added by this version

All three are **on by default**, and you can turn each one off.

| Option | Where | What it does |
|---|---|---|
| Pause When Unfocused | Settings → Display | The game pauses and goes quiet when you click on another window |
| 4:3 TV Aspect (original) | Settings → Display | Shows the picture at 4:3, the way the game looked on a TV |
| Original PS2 menus | Settings → Theme | Uses the game's own menus, exactly like the PlayStation 2. Save the configuration and restart the game to apply it |

### Where your things are saved

Your settings, your saved games and your screenshots are in this folder:

```
~/.local/share/Mikompilation/MikuPan/
```

Copy that folder now and then if you want a backup of your saved games.

### Optional helper scripts (Linux)

In the folder `scripts/linux/`:

- `fatal-frame.sh` starts the game and keeps a log of each run (in `~/.local/state/rinku-pzero/`). If the game closes by itself, it also writes a short crash report there. If you have two graphics cards and `prime-run`, it uses the stronger one.
- `install-desktop-entry.sh` adds the game to your application menu, with an icon. It needs ImageMagick.

### Small problems and quick fixes

- **The A and B buttons feel swapped** on a Nintendo-style controller. Change them in Settings → Input → Controller Mapping.
- **The game feels like slow motion.** You are probably using a "debug" build. Build again with the `relwithdebinfo-eu` preset from step 3.
- **The game closed by itself.** Start it again. If it keeps happening, please report it and include the last lines that the game printed in the terminal.

---

## License

This project is free software under the **GNU Affero General Public License, version 3** (AGPL-3.0). The full text is in the file [LICENSE](LICENSE). In short: you can use it, study it, change it and share it, as long as you keep the same license and say what you changed.

Some parts come from other projects that have their own licenses. See [CREDITS.md](CREDITS.md).

*Fatal Frame* and *Project Zero* are trademarks of their owners. They are used here only to say which game this works with.

---

## For developers

- The game's own code (`src/ingame`, `src/graphics`, `src/outgame`, `src/data*`) comes from the Himuro decompilation, which matches the original PlayStation 2 program.
- The PC part (`src/mikupan`, `sdk/`) replaces the PlayStation 2 hardware with SDL3, Vulkan (through SDL_GPU) and FFmpeg for the videos.
- The presets without `-eu` (for example `relwithdebinfo`) build for the US game. We have not tested them.
- Every change made by this version is listed in [CHANGES.md](CHANGES.md), together with the commit that contains it.
