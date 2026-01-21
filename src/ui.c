#include "ui.h"

GtkWidget *ui_create_window(GtkApplication *app) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Catalogue musical");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 600);

    GtkWidget *label = gtk_label_new("Catalogue musical - interface en cours");
    gtk_window_set_child(GTK_WINDOW(window), label);
    gtk_window_present(GTK_WINDOW(window));
    return window;
}

static gboolean on_close_request(GtkWindow *window, gpointer user_data) {
    (void) window;
    GMainLoop *loop = user_data;
    g_main_loop_quit(loop);
    return FALSE;
}

GtkWindow *ui_create_window_simple(GMainLoop *loop) {
    GtkWindow *window = GTK_WINDOW(gtk_window_new());
    gtk_window_set_title(window, "Catalogue musical");
    gtk_window_set_default_size(window, 900, 600);

    GtkWidget *label = gtk_label_new("Catalogue musical - interface en cours");
    gtk_window_set_child(window, label);
    g_signal_connect(window, "close-request", G_CALLBACK(on_close_request), loop);
    gtk_window_present(window);
    return window;
}
