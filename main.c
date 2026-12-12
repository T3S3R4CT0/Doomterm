#include "configuration.h"

bool keyEvent(VteTerminal* vte, GdkEventKey* eventKey) {
  const int modifiers = eventKey->state & gtk_accelerator_get_default_mod_mask();
  GtkWidget* terminal = global.terminal;

  if (modifiers == global.modifier) {
      switch(gdk_keyval_to_lower(eventKey->keyval)) {
        case GDK_KEY_c:
          vte_terminal_copy_clipboard_format(vte, VTE_FORMAT_TEXT);
          return true;
        break;

        case GDK_KEY_v:
          vte_terminal_paste_clipboard(vte);
          return true;
        break;

        case GDK_KEY_m:
          vte_terminal_set_font_scale(VTE_TERMINAL(terminal), vte_terminal_get_font_scale(VTE_TERMINAL(terminal)) - 0.1);
          return true;
        break;

        case GDK_KEY_p:
          vte_terminal_set_font_scale(VTE_TERMINAL(terminal), vte_terminal_get_font_scale(VTE_TERMINAL(terminal)) + 0.1);
          return true;
        break;
      }
  }

  return false;
}

void setTerminalTheme(VteTerminal* vte) {
  GdkRGBA background;
  GdkRGBA foreground;

  gdk_rgba_parse(&foreground, global.configuration.theme.foreground);
  gdk_rgba_parse(&background, global.configuration.theme.background);

  GdkRGBA palette[16];

  gdk_rgba_parse(&palette[0],  global.configuration.theme.color0);  
  gdk_rgba_parse(&palette[1],  global.configuration.theme.color1);  
  gdk_rgba_parse(&palette[2],  global.configuration.theme.color2);  
  gdk_rgba_parse(&palette[3],  global.configuration.theme.color3);  
  gdk_rgba_parse(&palette[4],  global.configuration.theme.color4);  
  gdk_rgba_parse(&palette[5],  global.configuration.theme.color5);  
  gdk_rgba_parse(&palette[6],  global.configuration.theme.color6); 
  gdk_rgba_parse(&palette[7],  global.configuration.theme.color7);  
  gdk_rgba_parse(&palette[8],  global.configuration.theme.brightColor0);  
  gdk_rgba_parse(&palette[9],  global.configuration.theme.brightColor1);  
  gdk_rgba_parse(&palette[10], global.configuration.theme.brightColor2);  
  gdk_rgba_parse(&palette[11], global.configuration.theme.brightColor3);
  gdk_rgba_parse(&palette[12], global.configuration.theme.brightColor4); 
  gdk_rgba_parse(&palette[13], global.configuration.theme.brightColor5);
  gdk_rgba_parse(&palette[14], global.configuration.theme.brightColor6); 
  gdk_rgba_parse(&palette[15], global.configuration.theme.brightColor7);

  vte_terminal_set_colors(vte, &foreground, &background, palette, 16);

}

void onTerminalRealize(VteTerminal* self, gpointer userData) {
  printf("%p\n", userData);
  setTerminalTheme(self);
}

void childReady(VteTerminal* vte, GPid pid, GError* error, gpointer userData) {
  printf("%p", error);
  printf("%p", userData);

  if (!vte) return;

  if (pid == -1) {
    gtk_main_quit();
  }
}

void loadGlobals() {
  global.window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  global.terminal = vte_terminal_new();

  gtk_widget_set_app_paintable(global.window, TRUE);
  gtk_widget_queue_resize(global.window);

  global.screen = gtk_widget_get_screen(global.window);
  global.visual = gdk_screen_get_rgba_visual(global.screen);
  
  if (global.visual != NULL) {
    gtk_widget_set_visual(global.window, global.visual);
  }

  gtk_window_set_title(GTK_WINDOW(global.window), "Doomterm");
  gtk_window_set_default_size(GTK_WINDOW(global.window), 800, 800);

  global.fontDescription = pango_font_description_from_string(global.configuration.font.type);
  pango_font_description_set_size(global.fontDescription, global.configuration.font.size * PANGO_SCALE);
  vte_terminal_set_font(VTE_TERMINAL(global.terminal), global.fontDescription);
  
  global.modifier = GDK_CONTROL_MASK | GDK_SHIFT_MASK;
}

void spawnAndConfigureTerminalAndWindow() {
  gchar** environment = g_get_environ();
  global.command = malloc(2 * sizeof(gchar*));
  global.command[0] = g_strdup(g_environ_getenv(environment, "SHELL"));
  global.command[1] = NULL;

  //global.command = (gchar*[]) {
    //ig_strdup(g_environ_getenv(environment, "SHELL")),
    //NULL
  //};

  g_strfreev(environment);

   vte_terminal_spawn_async(
      VTE_TERMINAL(global.terminal),
      VTE_PTY_DEFAULT,
      NULL,
      global.command,
      NULL,
      0,
      NULL,
      NULL,
      NULL,
      -1,
      NULL,
      childReady,
      NULL
  );

  g_signal_connect(global.window, "delete-event", G_CALLBACK(gtk_main_quit), NULL);
  g_signal_connect(global.terminal, "child-exited", G_CALLBACK(gtk_main_quit), NULL);
  g_signal_connect(global.terminal, "realize", G_CALLBACK(onTerminalRealize), NULL);
  g_signal_connect(global.terminal, "key-press-event", G_CALLBACK(keyEvent), NULL);

  vte_terminal_set_scrollback_lines(VTE_TERMINAL(global.terminal), 2500);
  vte_terminal_set_mouse_autohide(VTE_TERMINAL(global.terminal), TRUE);

  gtk_container_add(GTK_CONTAINER(global.window), global.terminal);
  gtk_widget_show_all(global.window);
}

void freeGlobals() {
  free(global.configuration.theme.background);
  free(global.configuration.theme.foreground);
  free(global.configuration.theme.color0);
  free(global.configuration.theme.color1);
  free(global.configuration.theme.color2);
  free(global.configuration.theme.color3);
  free(global.configuration.theme.color4);
  free(global.configuration.theme.color5);
; free(global.configuration.theme.color6);
  free(global.configuration.theme.color7);
  free(global.configuration.theme.brightColor0);
  free(global.configuration.theme.brightColor1);
  free(global.configuration.theme.brightColor2);
  free(global.configuration.theme.brightColor3);
  free(global.configuration.theme.brightColor4);
  free(global.configuration.theme.brightColor5);
  free(global.configuration.theme.brightColor6);
  free(global.configuration.theme.brightColor7);

  g_free(global.command[0]);

  gtk_widget_destroy(global.window);
  free(global.command);
  pango_font_description_free(global.fontDescription);
  free(global.configuration.font.type);

}

int main(int argc, char** argv) {
  gtk_init(&argc, &argv);
  configure();

  loadGlobals();
  spawnAndConfigureTerminalAndWindow();

  gtk_main();

  freeGlobals();
  return 0;
}
