# What rinku-pzero adds

Other languages: [Español](CHANGES.es.md)

**This page is our part.** Everything listed here was added by **rinku** on top of [MikuPan](https://github.com/Mikompilation/MikuPan). It was not in MikuPan before. The rest of the game, and the work of the people who made MikuPan and Himuro, is thanked in [CREDITS.md](CREDITS.md).

These changes were made in **October 2026**, on top of MikuPan commit `ec204d7`. The license (AGPL-3.0) asks us to say that this is a modified version and when it was changed.

Each item says what changes **for you as a player**. If you like to read code, the last section tells you where to find every change.

---

## In short

| | |
|---|---|
| **3 new options** | Pause when you leave the window, 4:3 picture like a TV, and the game's original PS2 menus |
| **Smoother changes of scene** | The cross-fade of the PlayStation 2 is back, and the black flash between scenes is gone |
| **Bugs fixed** | Wrong lights, ghosts, blood drops, photo album, healing items, saving, and a crash when starting on some computers |
| **Made for Linux** | Tested on Linux with the European game. Android, macOS and Metal were removed |
| **Cleaner project** | About 40,000 lines of code that were not needed here were removed |

---

## 1. New options

You find these in the **F1** menu. All three are **on by default**, and each one can be turned off.

### Pause When Unfocused
*Settings → Display*

When you click on another window, the game pauses and goes quiet. When you come back, it continues from the same point. It also stops the video scenes and their sound, so you do not miss anything.

### 4:3 TV Aspect (original)
*Settings → Display*

On a TV, the PlayStation 2 showed the picture at the 4:3 shape. On a computer, the same picture usually looks too wide. This option shows it the way the TV did. The mouse still points to the right place.

### Original PS2 menus
*Settings → Theme*

Uses the game's own menus (title screen, mode select, options, saving and loading, the save points), exactly like the PlayStation 2. MikuPan has redesigned menus; with this option you can choose the original ones instead. Choose **Settings → Save Configuration** and restart the game to apply it.

---

## 2. Scene changes look like the original

On the PlayStation 2, a change of scene fades smoothly. On the PC, that was not working well. We fixed four things:

- **The cross-fade is back.** When the camera cuts to another view, when you raise the camera, and when a ghost appears, the old picture now fades into the new one, like on the PlayStation 2. MikuPan faded the new picture into itself, so the fade could not be seen.
- **No more black flash.** Many videos start on a white screen, and the game also fades to white between scenes. MikuPan drew a short black flash in between. Now the white goes straight into the video.
- **Videos no longer fade in from black.** MikuPan had added a fade at the start of every video. The original game does not have it, so we removed it.
- **The screen-capture effect uses the right picture.** When you open the pause screen or a menu, the game freezes the previous picture, as the PlayStation 2 does. Before, it could miss the last layer of the on-screen display, and in battle mode it could be empty.

## 3. Smoother game

- **The OPTION film reel no longer stops.** With the original menus, the reel that opens the Options screen stayed frozen for a moment. It now opens at once.
- **Taking photos and some effects no longer cause stutter.** Five effects that run on every frame (including the ones for the Now Loading screen and Game Over) used to copy the whole picture from the graphics card to the processor and back. Now they only do it when it is really needed. The camera also no longer waits for the graphics card in the middle of a frame.
- **Less graphics memory used.** An unused copy of the picture history (about 20 MB) was removed.
- **Far fewer slow frames.** The game should draw a new picture every 1/60 of a second. In a ghost fight, about 7 pictures out of 100 used to arrive late; now it is less than 1 out of 100. We measured it with the game's own diagnostics and a profiler, and these are the main changes:
  - Textures are copied into the imitated PlayStation 2 video memory much faster, with exactly the same result.
  - New models and textures are sent to the graphics card in one go instead of hundreds of small pieces, and textures share their settings instead of creating new ones each time.
  - **Cutscenes are smoother.** A small fix to SDL (the library that talks to the graphics card) stops a check that got slower and slower with every model on screen.
  - **Ghost appearances and the photo screen** read the picture back from the graphics card in about a third of the time. This change comes from MikuPan's own author, William Adam-Grenier, in a branch that is not finished yet; we adapted it.
- **Saving a photo no longer causes a small hiccup.** The photo is now prepared in the background while you look at it, instead of all at once when it is saved. The saved photos are exactly the same as before.
- Each of these improvements can be turned off with a setting, in case it ever causes a problem on another computer.

---

## 4. Bugs fixed

We went through the code and compared it with the original PlayStation 2 game, line by line where it mattered. These are the real problems we found and fixed:

- **Wrong lights or a crash in some scenes.** In scenes that have no room, the game read memory it should not read.
- **Ghosts.** Two kinds of ghosts started with a leftover garbage value. A third kind used the wrong model and animation numbers in the European version.
- **Blood drops on furniture.** They were read from the wrong place in memory. Now they use the right table, as in the original.
- **Photo album.** The scrolling arrow wrote outside its own memory every time it was drawn. One album function could also end without giving an answer, which can crash the game in optimized builds.
- **Healing items.** MikuPan did not let you use a healing item when your health was full, which made it impossible to cure a condition. Now they work as in the original. The quick-heal button still does not waste an item when you do not need it.
- **European photo album and saves.** The album used the code of the US game. It now uses the right one.
- **Saving.** A save name that was too long, and a folder with more files than expected, could write outside of memory. Both are fixed.
- **Wrong numbers in error messages** of the game log. This helps anyone who has to look for a problem.
- **Crash when starting on some computers.** On NVIDIA graphics cards with the Wayland desktop, the game closed a moment after opening. The cause was a second connection to the graphics driver created by the settings menu. It is no longer created.
- **Text problems with the HD fonts.** Two small errors in how the HD font pictures were found and freed could make text disappear. We fixed them. We also found that these HD pictures were drawn for the **US** game only. In the European game they made accents and letters look wrong, so they are turned off there and the original font is used. The settings menu shows "US version only".

### How we checked

- We compared the code with Himuro for every difference between the European and the US game. MikuPan already had all of them.
- MikuPan rewrote 1,604 functions on its own because Himuro had not rebuilt them yet. We compared the numbers inside each one with the verified version. 1,407 match exactly. We looked at the others by hand, and that is how the blood drops, the healing items and one ghost were found.
- We built the files we changed with extra warnings turned on. None of the lines we wrote gives a warning.

---

## 5. Made for Linux

- **Tested on Linux** with the European game, an NVIDIA card, Wayland and a Nintendo Switch Pro controller.
- **It builds with a modern compiler.** With GCC 16, the tool that prepares the graphics effects stopped with an error because of a harmless warning. That warning is now ignored, so the build works again.
- **Only Linux and Windows.** We removed Android, macOS and the extra graphics systems. That is 172 files and about 39,000 lines. Windows is still in the code. The automatic build on GitHub compiles it without errors, but we have **not played** it on Windows.
- **The build files are tidier.** Some source files were listed twice. Now each one appears once.
- **A free font.** The menus used a font that could not be shared freely. They now use **C059**, which can. The game's own text is not affected.
- **Helper scripts** (`scripts/linux/`). One starts the game, keeps the log of the last two runs and writes a crash report if the game closes by itself. The other adds the game to the application menu, with an icon.
- **Our name next to MikuPan's.** The program still calls itself MikuPan, because that is the project it comes from. We added two lines that say this is the unofficial port **rinku-pzero**, with its address. You see them in **F1 → Info**, and on the title screen if you use the redesigned menus.
- **Cleanup.** We removed leftover Android and macOS code, unused functions and a few unused variables.
- **Safer file loading.** Before, a damaged or altered game file could make the program copy more data than fits in the memory that imitates the PlayStation 2. Now every load is checked first, a load that does not fit is skipped and written in the log, and the position calculations inside the big game file can no longer overflow.
- **Safer settings file.** Very large window, picture or shadow sizes in `mikupan.ini` now have a maximum, so a wrong value cannot make the game ask for gigantic images and close. Numbers with a huge amount of digits in the text-replacement files are read safely.
- **Fixed library versions.** Each library that the build downloads is fixed to one exact version. Before, one of them followed a branch that can change.
- **Safer automatic builds on GitHub.** They have the smallest permissions they need, their actions are fixed to one exact version, and Dependabot proposes updates for them.
- **Private logs.** The helper script creates the logs so that only your user can read them.
- **Safer code for optimized builds.** One place read numbers in a way that an optimized build is allowed to break. We rewrote it in a safe way.

---

## 6. What we did not change

- The game itself: the story, the ghosts, the maps and the rules are as in the original.
- **No game files are included.** You need your own copy.
- Your settings and saved games stay in the same place as MikuPan uses (`~/.local/share/Mikompilation/MikuPan/`), so nothing is lost if you come from MikuPan.

## 7. Things we tried and decided to leave out

We tried these, but they were not good enough, so they are **not** in this version:

- Two ready-made setting groups ("Original" and "Enhanced").
- A tool that installs the game from the disc image.
- A packaged AppImage.
- Xbox and Nintendo button icons in the menus.
- New HD fonts for the European game.
- A change to the old-TV (CRT) picture effect.

## 8. Known limits

- Only the **European** game has been tested. The US game may work. The Japanese game does not.
- The game always runs at **60 images per second**, as MikuPan does, even though the European original could run at 50.
- Only Linux was tested.
- It was tested on one computer, so other graphics cards or desktops may show problems we have not seen.

---

## 9. Where to find every change (for developers)

All the work is in a few clear steps, saved in the history of the project. MikuPan's last commit before our work is `ec204d7`. To see everything we changed:

```sh
git log --oneline ec204d7..HEAD
git diff ec204d7..HEAD
```

| Commit | What it does |
|---|---|
| `ff48088` | Removes Android and the extra graphics files (172 files) |
| `661d202` | Builds only for Linux and Windows, and fixes the build with GCC 16 |
| `7c26b60` | Uses the free C059 font in the menus |
| `b54a6fe` | The bug fixes of section 4 |
| `86bfede` | Removes leftover Android/macOS code and unused code |
| `98958f0` | The options and improvements of sections 1, 2 and 3 |
| `4958d61` | Adds the helper scripts for Linux |
| `efcee03` | Removes the leftover macOS shader folder from the automatic builds |
| `8f98c16` | Shows the name of this port next to MikuPan's in the F1 menu and on the title screen |
| `d77f1f3` | Checks every load from the game files and limits large settings values |
| `7585f20` | Fixes the library versions and tightens the automatic builds |
| `788919d` | Explains what the program does about security |
| `c9b5dad` | Less work per frame and fewer hitches (section 3) |
| `1c50e5e` | Faster screen reads and the SDL fix for cutscenes (section 3) |
| `42c6066` | Saves photos without a long frame (section 3) |

In total: about 280 files changed, about 3,300 lines added and about 40,500 removed. Most of the removed lines are the Android and macOS files.
