# Third-party components and original game material

Lattice's own code is under the MIT licence (`LICENSE`) and its artwork under CC BY 4.0
(`LICENSE-ART.md`). This file lists everything else in the repository or in the downloads.

## Hocus Pocus

Lattice is an unofficial fan project. It is not affiliated with or endorsed by Apogee Software,
3D Realms or Moonlite Software. Hocus Pocus is © 1994 Moonlite Software and Apogee Software, and
"Hocus Pocus" is their trademark.

No game files are included: Lattice needs `HOCUS.DAT` from the registered game, and reads all
graphics, levels, sounds, music and text from it. The source does contain some material taken from
the original program, which is **not** covered by the MIT licence:

* tables generated from `HOCUS.EXE` by `port/tools` (`port/src/dat_tables.c`, `port/src/music_tables.c`):
  the data file's index, per-level tables, par times and the AdLib instrument bank;
* the game's menu and screen text, as strings in `port/src/frontend.c`.

## Included in the program

### TinySoundFont v0.9 (`port/src/tsf.h`)

General MIDI synthesiser, built into Lattice. https://github.com/schellingb/TinySoundFont

```
LICENSE (MIT)

Copyright (C) 2017-2025 Bernhard Schelling
Based on SFZero, Copyright (C) 2012 Steve Folta (https://github.com/stevefolta/SFZero)

Permission is hereby granted, free of charge, to any person obtaining a copy of this
software and associated documentation files (the "Software"), to deal in the Software
without restriction, including without limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons
to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
USE OR OTHER DEALINGS IN THE SOFTWARE.
```

## Shipped next to the program

### GeneralUser GS v2.0.3 SoundFont (`port/GeneralUser-GS.sf2`)

By S. Christian Collins, http://www.schristiancollins.com — under the GeneralUser GS License v2.0,
whose full text is in `port/GeneralUser-GS-LICENSE.txt` (and in both downloads).

### SDL2 / SDL3 (Windows download)

`SDL2.dll`, and `SDL3.dll` when SDL2 is provided by sdl2-compat. Simple DirectMedia Layer,
https://www.libsdl.org — zlib licence. The Linux download uses the system's own SDL2.

### Other runtime DLLs (Windows download)

The Windows build copies in every MSYS2 DLL the program needs, which may include
`libiconv-2.dll` (GNU libiconv, LGPL 2.1 or later; source: https://www.gnu.org/software/libiconv/).
Their licence files, taken from the MSYS2 packages they came from, are in the download's
`licenses` folder. The DLLs are unmodified MSYS2 builds; their build scripts are at
https://github.com/msys2/MINGW-packages.

## Used only for development (not shipped)

The tests and tools use Python with Unicorn (GPL 2), Capstone (BSD), Pillow (MIT-CMU) and
NumPy (BSD). They are installed separately and none of their code is in the repository.
