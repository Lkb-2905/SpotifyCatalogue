#ifndef SPOTIFY_CATALOGUE_UI_H
#define SPOTIFY_CATALOGUE_UI_H

#include <gtk/gtk.h>

GtkWidget *ui_create_window(GtkApplication *app);
GtkWindow *ui_create_window_simple(GMainLoop *loop);

#endif
