clang src/main.c -o DoomTerm \
    -g -fsanitize=address,undefined \
    -Wall -Werror -Wextra \
    $(pkg-config --cflags --libs vte-2.91)
