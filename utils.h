#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"
#include "vte/vte.h"
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include "unistd.h"
#include "sys/stat.h"
#include "fcntl.h"
#include "pwd.h"

typedef struct {
  char* background;
  char* foreground;
  char* color0;
  char* color1;
  char* color2;
  char* color3;
  char* color4;
  char* color5;
  char* color6;
  char* color7;
  char* brightColor0;
  char* brightColor1;
  char* brightColor2;
  char* brightColor3;
  char* brightColor4;
  char* brightColor5;
  char* brightColor6;
  char* brightColor7;
} ConfigurationTheme;

typedef struct {
  char* type;
  int size;
} ConfigurationFont;

typedef struct {
  ConfigurationTheme theme;
  ConfigurationFont font;
} Configuration;

typedef struct {
  Configuration configuration;
  PangoFontDescription* fontDescription;
  GtkWidget* terminal;
  GtkWidget* window;
  GdkScreen* screen;
  GdkVisual* visual;
  int modifier;
  gchar** command;
} Globals;

Globals global;
