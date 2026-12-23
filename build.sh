gcc -O3 -march=native src/main.c -o DoomTerm \
    $(pkg-config --cflags --libs vte-2.91)
