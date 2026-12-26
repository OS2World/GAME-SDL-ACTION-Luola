# GAME-SDL-ACTION-Luola

## 1.3.2r2 (SDL3)

* This version uses SDL 3 instead of SDL 2. The DLLs it needs are in the release zip; the
  kLIBC runtime (`libcn0`, `libgcc1`) must be installed. Where this file still says SDL2
  below, it describes the earlier release.
* SDL3 for OS/2 is still an alpha port. Building needs the SDL3 tree in `LIBs/LIB-SDL3`
  next to this repository (see the makefile, `SDL3DIR`).
* Tried only in an ArcaOS virtual machine.
* No levels are included (they are distributed separately): unpack a Luola level pack
  into `data/levels/`. If menus act on their own, start with `luola.exe --nopad`.

Luola is a 2D arcade game where you fly a small V shaped ship in different kinds of levels.

## Links ##
* https://luolamies.org/software/luola/
