#include <gtk/gtk.h>
#include <stdio.h>

#include "app.h"
#include "ui.h"

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
#ifdef DEBUG
    fprintf(stderr, "Démarrage application\n");
#endif
    if (app_init() != APP_OK) {
#ifdef DEBUG
        fprintf(stderr, "Echec initialisation\n");
#endif
        return 1;
    }

    g_setenv("GDK_BACKEND", "win32", FALSE);
    g_setenv("XDG_DATA_DIRS", "C:\\msys64\\mingw64\\share", FALSE);
    g_setenv("GSETTINGS_SCHEMA_DIR", "C:\\msys64\\mingw64\\share\\glib-2.0\\schemas", FALSE);
    if (!gtk_init_check()) {
        fprintf(stderr, "GTK init failed\n");
        app_shutdown();
        return 2;
    }
    GMainLoop *loop = g_main_loop_new(NULL, FALSE);
    ui_create_window_simple(loop);
    g_main_loop_run(loop);
    g_main_loop_unref(loop);

    app_shutdown();
    return 0;
}
