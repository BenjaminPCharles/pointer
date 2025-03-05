# Makefile pour compiler le programme pour Linux, macOS et Windows

# Définition des variables pour les compilateurs et les options de compilation
CC_LINUX = gcc
CC_MACOS = gcc
CC_WINDOWS = gcc

# Définition des noms de fichiers de sortie
OUT_LINUX = pointer
OUT_MACOS = pointer
OUT_WINDOWS = pointer.exe

# Définition des fichiers source
SRC = pointer.c

all: linux macos windows

linux:
	$(CC_LINUX) -o $(OUT_LINUX) $(SRC)

macos:
	$(CC_MACOS) -o $(OUT_MACOS) $(SRC) -framework Foundation -framework AppKit

windows:
	$(CC_WINDOWS) -o $(OUT_WINDOWS) $(SRC)

clean:
	rm -f $(OUT_LINUX) $(OUT_MACOS) $(OUT_WINDOWS)