
#!/bin/bash

set -e
mkdir -p build

WARN_FLAGS="-Wall -Wextra -Wpedantic -Wuninitialized -Wcast-qual -Wdisabled-optimization -Winit-self -Wlogical-op -Wmissing-include-dirs -Wredundant-decls -Wshadow -Wstrict-prototypes -Wpointer-to-int-cast -Wint-to-pointer-cast -Wconversion -Wduplicated-cond -Wduplicated-branches -Wformat=2 -Wshift-overflow=2 -Wint-in-bool-context -Wvector-operation-performance -Wvla -Wdisabled-optimization -Wredundant-decls -Wmissing-parameter-type -Wold-style-declaration -Wlogical-not-parentheses -Waddress -Wmemset-transposed-args -Wmemset-elt-size -Wsizeof-pointer-memaccess -Wwrite-strings -Wtrampolines -Werror=implicit-function-declaration"
BASE_FLAGS="-fmax-errors=1 -funsigned-char -Wl,-z,noexecstack"
if [ "$1" = 'release' ]; then
    BASE_FLAGS="$BASE_FLAGS -ggdb -O2"
else
    BASE_FLAGS="$BASE_FLAGS -ggdb"
fi
PATH_FLAGS="-I. -I/usr/include -I/usr/lib -I/usr/local/lib -I/usr/local/include"
LINK_FLAGS="-pthread -lc -lm -lX11 -lXrandr"

if [ ! -f build/stb_truetype.o ]; then
    /usr/bin/c99 -O2 -c src/stb_truetype.c -o build/stb_truetype.o
fi

if [ ! -f build/RGFW.o ]; then
    /usr/bin/c99 -O2 -c src/RGFW.c -o build/RGFW.o
fi

if [ ! -f build/uir.o ]; then
    /usr/bin/c99 -O2 -c src/uir.c -o build/uir.o
fi

# if [ ! -f build/dat.o ]; then
    /usr/bin/c99 -O2 -c src/dat.c -o build/dat.o
# fi

if [ ! -f build/font.o ]; then
    objcopy -I binary Vera.ttf -O elf64-x86-64 --redefine-sym _binary_Vera_ttf_start=font_ttf build/font.o
fi

GTK_LINK=$(pkg-config --cflags --libs gtk+-3.0)

OBJECTS="build/dat.o build/uir.o build/font.o build/RGFW.o build/stb_truetype.o vendor/libnfd.a"
gcc ${WARN_FLAGS} ${PATH_FLAGS} ${BASE_FLAGS} src/char_modder.c ${OBJECTS} ${GTK_LINK} ${LINK_FLAGS} -o build/char_modder
