<img height="200" align="center" alt="lattice_logo" src="https://github.com/user-attachments/assets/6d5d48ba-4230-488c-ab43-b0a14f43bfe7" />

# Lattice - An Enhanced PC Port of "Hocus Pocus"

**AI Disclosure: Pretty much the entire project was created by Claude AI. Widescreen-enhanced artwork and custom HUDs are the exception.**

Lattice is a native, modern PC version of **Hocus Pocus**, the 1994 DOS platformer by Moonlite Software, published by Apogee. It runs directly on Windows and Linux with no DOSBox needed, and adds smooth motion, widescreen, proper controller support and better music. Underneath, it's the same game: all four episodes, playing the way they always did.

| | | |
| :---: | :---: | :---: |
| <img width="3840" height="2160" alt="Screenshot 2026-12-26 173611" src="https://github.com/user-attachments/assets/457407f6-7611-4a96-a922-bd9f1fa2f5dc" /> | <img width="3840" height="2160" alt="Screenshot 2026-12-26 173654" src="https://github.com/user-attachments/assets/cc9b8e6b-6d6b-4308-ac1d-dc09cf2936e8" /> | <img width="3840" height="2160" alt="Screenshot 2026-12-26 173734" src="https://github.com/user-attachments/assets/9902b3b0-33ab-4ba7-911d-7092b18ad261" /> |
| *Whimsical worlds to explore* | *Less whimsical worlds too* | *Some worlds are downright sinister* |

## Getting started

**You'll need:**

- A Windows or Linux PC
- `HOCUS.DAT` from the **full version** of Hocus Pocus (v1.1), which is about 6 MB. The GOG version is tested and works. The shareware version doesn't.

No game data is included.

1. **Download the latest release** for your system from the [Releases](../../releases) page and unzip it into a folder.
2. **Copy `HOCUS.DAT`** into the same folder.
3. **Run `lattice.exe`** (Windows) or `lattice` (Linux).

Already have a game in progress? Copy `HOCUS.SAV` across too, and your saved games and high scores come with it.

**Linux:** SDL2 needs to be installed (`sudo apt install libsdl2-2.0-0` on Ubuntu and Pop!_OS), and the file name must be `HOCUS.DAT` in capitals. The build needs a system from around Ubuntu 22.04 or newer.

**Steam Deck:** Use the Linux version. Set it up in Desktop Mode, then add `lattice` to Steam as a non-Steam game.

**If it doesn't start**, Lattice shows a message saying why. It's usually a missing `HOCUS.DAT`, or has found the one from the shareware version.

## What's new

The levels, enemies, physics, scoring and game speed are the original's. Each big enhancement is its own option, so you can switch on as much or as little as you like.

**The big ones**

- **Smooth motion.** Movement and scrolling at 30, 60 or 120 fps, or your display's full refresh rate, with no added input delay.
- **Widescreen.** An optional 16:9 view that shows more of each level, with extended artwork for the title screen and status bar.
- **Modern controllers.** Xbox, PlayStation and other controllers work in the game and its menus, and can be connected at any time.
- **Full remapping.** Every action can be rebound on keyboard and controller, with two bindings each.
- **A choice of music.** Classic AdLib, stereo Sound Blaster Pro or high-quality General MIDI, each driven by a port of the game's own music code.

**Also included**

- "HUD Off" mode for a larger play area
- Turbo fire option
- All settings built into the game's own menus
- Fullscreen, or sharp pixel-perfect window sizes, including on high-DPI displays
- Support for custom SoundFonts: name it `HOCUS.SF2` and put it beside the program
- Shortcut keys: F7 (aspect ratio), F8 (HUD), F11 (smooth motion) and Alt+Enter (fullscreen)

## Good to know

- Every level has been tested automatically from its opening moments, but not every level has been played from start to finish. There may be edge-case bugs hanging around.
- In widescreen mode, your shots travel further and enemies in the extra space can shoot back.
- Typing a name for the high-score table currently requires a keyboard.
- Settings and saves live in the game folder, so keep it somewhere writable (not Program Files). `HOCUS.SAV` stays compatible with the DOS game.
- **Found a bug?** Please [open an issue](../../issues). Say which episode and level you were on, what happened, and whether you were on Windows, Linux or Steam Deck. There's no log file, so a screenshot helps.

---

# Under the hood

Everything below is for the curious. You don't need any of it to play.

## How it was made

### Taking it apart

`HOCUS.EXE` is a 16-bit DOS program written in Borland C++. Ghidra stalled on it, so the whole program was disassembled with Capstone instead: about 47,000 instructions, which became the reference for everything else.

The game's data file has no directory of its own. The list of its 652 entries is hidden inside the EXE, so that had to be found before the graphics, levels, music and sounds could be read. Some of the format details came from the community's ModdingWiki.

### Rebuilding it

Lattice is written in C on top of SDL2. Each part of the original (player, enemies, camera, map drawing, menus, music and so on) became its own module.

The game's drawing code runs on a software model of the VGA hardware it was written for, and its music drivers feed an emulated FM sound chip. All graphics, levels, music and sounds are read from your own `HOCUS.DAT` as the game runs.

### Checking it against the original

The original machine code runs in a CPU emulator beside the new C code. Both get identical input, and their memory and screen contents are compared step by step.

- All 36 levels were played by both versions with random input, twice each, for 200 to 300 frames from the start. Every frame matched.
- Player movement and shooting were each compared across 1,500 scenarios, with no differences.
- All 12 songs send identical data to the sound hardware on every music device.

To check the tests themselves, deliberate bugs were added to many parts of the code to make sure they'd be caught. The menus, sound quality and controller feel were checked by eye, ear and hand.

### The new parts

- **Smooth motion.** The game still runs at its original speed of around 20 steps a second. A second renderer redraws the scene between steps, sliding each object and the camera from one position to the next.
- **No added delay.** Smoothing normally puts the picture slightly behind. Lattice saves the whole game state, secretly runs the next step to see where everything is going, then puts the state back.
- **Widescreen.** The smooth renderer draws a wider picture, and the game's screen-edge rules are widened by the same amount so the extra area stays alive.
- **Controllers.** Each action sends the game the key it originally expected, so the game code never knows the difference.

### Some favourite problems

- An unused slot in Episode 1, Level 5 points at the wrong part of the map, so the original quietly spawned a garbage enemy there. That was harmless in DOS, but crashed Lattice until it was tracked down.
- Falling off the bottom of the screen makes the original scribble over its own graphics. Lattice reproduces that faithfully, smooth motion and all.
- One routine was mislabelled "stop music" when it really releases every held key. Until that was fixed, you could keep walking and shooting after you'd died.

## For developers

On Linux, install `build-essential` and `libsdl2-dev`. On Windows, use an MSYS2 UCRT64 shell with GCC and SDL2. Then:

```
cd port
make
```

GitHub Actions builds both versions on every push to `main`.

| Path | Contents |
| --- | --- |
| `port/src/` | The game: C source and generated tables |
| `port/tests/` | The comparison tests. They need your own `HOCUS.EXE` and `HOCUS.DAT` |
| `port/tools/` | Generators for the built-in tables and widescreen art |
| `port/res/` | The icon |
| `hocus_dat.py`, `hocus_extract.py` | Tools for reading and extracting the game's data file |
| `HOCUS_NOTES.md` | The full research notes: file formats, every routine, test results and design decisions |

## Credits

- **Hocus Pocus** (1994) by Moonlite Software, published by Apogee Software. Programming by Mike Voss, level design by Andre Foucault and Mike Voss, graphics by Cygnus Multimedia Productions, story by Tom Hall, music by Rob Wallace and Jeff Gatlin, sound system by Jim Dosé.
- **Lattice:** Built with Claude AI, guided and tested by PaulloDEC.
- **GeneralUser GS** SoundFont by S. Christian Collins.
- **TinySoundFont** by Bernhard Schelling, based on SFZero by Steve Folta.

## Licence

Lattice's code is released under the [MIT licence](LICENSE). The new artwork (the Lattice icon and the 16:9 title screen and HUD additions) is released under [CC BY 4.0](LICENSE-ART.md). The 16:9 art builds on the game's original pictures, and that licence covers only the additions.

Lattice uses SDL2 (zlib licence), TinySoundFont (MIT) and the GeneralUser GS SoundFont (GeneralUser GS License v2.0). The Windows download also bundles a few runtime libraries under their own licences. Details and licence texts are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and in both downloads.

Hocus Pocus and its data belong to their respective owners, and no game files are included. A few tables and text strings taken from the original program aren't covered by the MIT licence. This is an unofficial fan project, not affiliated with or endorsed by Apogee Software, 3D Realms or Moonlite Software.
