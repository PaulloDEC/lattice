# Lattice artwork licence

The artwork made for Lattice by PaulloDEC is licensed under the
**Creative Commons Attribution 4.0 International licence (CC BY 4.0)**:
https://creativecommons.org/licenses/by/4.0/

You may share and adapt it for any purpose, including commercially, as long as you give credit
(for example "Lattice artwork by PaulloDEC"), link to the licence and say if you changed it.

## What this covers

| File | What it is |
|---|---|
| `port/res/lattice_icon.png` | The Lattice icon (16 × 16) |
| `port/res/lattice.ico` | The same icon, enlarged to the standard Windows sizes |
| `port/src/icon.c` | The icon's pixels, generated from `lattice_icon.png` |
| `port/src/wide_art.c` | The 16:9 title-screen and status-bar additions, generated from the artwork by `port/tools/gen_wide_art.py` |

## What it does not cover

The 16:9 artwork extends Hocus Pocus's original title screen and status bar. `wide_art.c` holds only
the new side strips and the pixels that were changed, and the program adds them to the original
pictures read from the player's own `HOCUS.DAT`. This licence covers those additions only, not the
original Hocus Pocus artwork, which remains the property of its owners.

The code of Lattice is under the MIT licence in `LICENSE`. Third-party components and the original
game material are listed in `THIRD_PARTY_NOTICES.md`.
