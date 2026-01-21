#ifndef SPOTIFY_CATALOGUE_DB_H
#define SPOTIFY_CATALOGUE_DB_H

#include "error.h"
#include <sqlite3.h>

AppError db_init(const char *path);
void db_close(void);
sqlite3 *db_handle(void);

#endif
