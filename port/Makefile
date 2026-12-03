# Linux:   make            (needs libsdl2-dev)                      -> lattice
# Windows: make in an MSYS2 UCRT64 shell (gcc, SDL2, windres)       -> lattice.exe with the icon (res/lattice.ico)
CC ?= gcc
SDL_CONFIG ?= sdl2-config
SRC := $(filter-out src/main_sdl.c,$(wildcard src/*.c))
CFLAGS ?= -O2 -std=c11 -Wall
ifeq ($(OS),Windows_NT)
RES := res/lattice_res.o
endif
lattice: $(SRC) src/main_sdl.c $(RES)
	$(CC) $(CFLAGS) $(shell $(SDL_CONFIG) --cflags) -o $@ $(SRC) src/main_sdl.c $(RES) $(shell $(SDL_CONFIG) --libs) -lm
res/lattice_res.o: res/lattice.rc res/lattice.ico
	windres res/lattice.rc -O coff -o $@
clean:
	rm -f lattice lattice.exe res/lattice_res.o
