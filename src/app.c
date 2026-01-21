#include "app.h"
#include "db.h"
#include <stdio.h>

AppError app_init(void) {
    AppError err = db_init("catalogue.db");
#ifdef DEBUG
    if (err != APP_OK) {
        fprintf(stderr, "Erreur init DB\n");
    }
#endif
    return err;
}

void app_shutdown(void) {
    db_close();
}
