gcc main.c -fsanitize=address,undefined -o doomterm -Wall -Werror -Wextra $(pkg-config --cflags --libs vte-2.91) $(pkg-config --cflags --libs lua5.4)
