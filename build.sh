clang main.c -o doomterm -Wall -Werror -Wextra -O3 -march=native \
	$(pkg-config --cflags --libs vte-2.91) $(pkg-config --cflags --libs lua5.1)
