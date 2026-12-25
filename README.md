# NASU (Famicom / NES Homebrew)

A playable **Famicom / NES** port of the classic **NASU** minigame from *Yume Nikki* (originally created by **Kikiyama**), built from scratch in C (`cc65`) and 6502 Assembly.

Runs in any NES/Famicom emulator (such as **Mesen**) as well as on original Famicom hardware via a 60-pin flashcart.

# NASU (Famicom / NES Homebrew)
![image.png](https://github.com/Sunvalley24/YumeNikkiNasu-famicon/blob/main/image.png)

## Features
- **Authentic Gameplay:** Jump to catch and eat falling eggplants (`+10` pts)—standing still on the ground will not catch them, and letting an eggplant hit the grass triggers Game Over.
- **Red Bonus Eggplants:** Bounces across the grass from left to right (`+300` pts solo, or **`+1,000` pts** if eaten together with a falling eggplant!).
- **Title Screen & Persistent High Score:** Tracks your highest score across rounds and includes a built-in **Controls** guide for both PC and Famicom controllers.
- **2A03 Chiptune Audio:** Features live chiptune background music, custom sound effects, a red-to-black lose flash, and the descending Game Over tune.
- **Secret Code:** Enter `Left, Left, Right, Right, Up, Down, Up, Down` on the Title Screen to replace the player's head with an eggplant and boost Red Bonus Eggplant spawn rates!

## Controls

### Famicom / NES Controller
- **D-Pad Left / Right:** Move
- **A / B / Up:** Jump
- **Start:** Start Game
- **Select:** View Controls Screen / Return to Title

### Default PC Keyboard (Mesen Key Set #3)
- **A / D:** Move Left / Right
- **W / K / J:** Jump
- **I / K:** Start Game
- **U:** View Controls Screen

## How to Play
1. Download **`nasu.nes`** from this repository (or from the **Releases** page).
2. Open **`nasu.nes`** in an NES/Famicom emulator like [Mesen](https://www.mesen.ca/) or load it onto a Famicom flashcart.

## Building from Source (Windows)
1. Install [cc65](https://sourceforge.net/projects/cc65/) to `C:\cc65`.
2. Double-click **`build.bat`** to compile `crt0.s`, `nasu_gfx.h`, and `main.c` into `nasu.nes`.

## Credits
- Original *Yume Nikki* & *NASU* minigame by **Kikiyama** (©2004).
- Sprite and audio reference from [Grymskvll/NASU_HTML5](https://github.com/Grymskvll/NASU_HTML5).
