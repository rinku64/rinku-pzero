# Security

rinku-pzero is a hobby project made by one person. This page says what the program does, what we checked, what it cannot protect you from, and how to report a problem.

Other languages: [Español](SECURITY.es.md)

## What the program does

- It **does not use the internet.** It has no code to connect to any server, and it does not download anything while you play. (Only the *build* downloads its libraries, once.)
- It **does not run other programs.**
- It only reads files from your computer: your game files, your saved games, your settings file (`mikupan.ini`) and, if you use them, your own text-replacement files.
- It only writes in its own folder (settings, saved games, screenshots) and in the folder of the logs.

## What we checked

For version 0.1.0 we read every place where the program reads a file, and we ran an automatic code checker over the main ones. We fixed these things:

- **Loading from the game files.** A damaged or altered game file could ask the program to copy more data than fits in the memory that imitates the PlayStation 2. Now every load is checked first, and a load that does not fit is skipped and written in the log. The calculation of positions inside the big game file can no longer overflow.
- **Settings file.** A very large window, picture or shadow size in `mikupan.ini` could make the program ask the graphics card for gigantic images and close. These sizes now have a maximum (16384). The other settings were already limited to safe ranges.
- **Text-replacement files.** A number with a huge amount of digits no longer causes undefined behaviour.
- **Text copies** that did not have a length limit were replaced by copies with an explicit length.
- **Libraries.** The libraries that the build downloads are now fixed to one exact version each (before, one of them followed a branch that can change). This way the build is always the same, and nobody can swap a library behind our back. The versions are written in the files of the `cmake` folder.
- **Automatic builds on GitHub.** They now have the smallest permissions they need, the actions they use are fixed to one exact version, and they do not keep the access token after downloading the code.
- **Log files** of the helper script are created so that only your user can read them (they can contain paths of your computer).

What we found already safe: the saved-game loader checks the size and the content before accepting a file, and the keyboard and controller buttons read from the settings file are checked to be inside their valid range.

## What it cannot protect you from

The game's own logic is a faithful copy of the PlayStation 2 program, and the original game trusts its data. So:

- **Only use game files that you made from your own disc.** A game file that was altered on purpose may still make the game crash, or worse. Do not use "patched" game files from sources you do not trust.
- **Only use saved games you trust.** A saved game from a stranger may crash the game.
- **The libraries have their own bugs.** The video player (FFmpeg), the window and graphics library (SDL) and the others are made by other people. When one of them has a serious security fix, we update it.

## Reporting a problem

If you find a security problem (for example, a file that makes the program crash in a dangerous way), please do **not** post the details in a public issue.

- Use the **Report a vulnerability** button in the *Security* tab of this repository. It keeps the report private.
- If the button is not there, open an issue that only says you found a security problem, without the details, and we will find a private way to talk.

## What is supported

Only the latest version in the `main` branch gets fixes.

## Never share

Please never post your game files, your saved games or your settings file (`mikupan.ini`) in an issue. The game files are copyrighted, and the settings file can contain the path to your folders.
