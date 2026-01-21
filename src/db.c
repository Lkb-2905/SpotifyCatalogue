#include "db.h"
#include <stddef.h>

static sqlite3 *g_db = NULL;

static AppError db_exec(const char *sql) {
    char *err = NULL;
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err) != SQLITE_OK) {
        sqlite3_free(err);
        return APP_ERR_DB;
    }
    return APP_OK;
}

AppError db_init(const char *path) {
    if (!path) {
        return APP_ERR_INVALID_ARG;
    }
    if (sqlite3_open(path, &g_db) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    if (db_exec("PRAGMA foreign_keys = ON;") != APP_OK) {
        return APP_ERR_DB;
    }
    if (db_exec("CREATE TABLE IF NOT EXISTS tracks ("
                "id TEXT PRIMARY KEY,"
                "title TEXT,"
                "artist TEXT,"
                "album TEXT,"
                "genre TEXT,"
                "year INTEGER,"
                "duration INTEGER,"
                "path TEXT UNIQUE"
                ");") != APP_OK) {
        return APP_ERR_DB;
    }
    if (db_exec("CREATE TABLE IF NOT EXISTS playlists ("
                "id TEXT PRIMARY KEY,"
                "name TEXT UNIQUE"
                ");") != APP_OK) {
        return APP_ERR_DB;
    }
    if (db_exec("CREATE TABLE IF NOT EXISTS playlist_tracks ("
                "playlist_id TEXT NOT NULL,"
                "track_id TEXT NOT NULL,"
                "PRIMARY KEY (playlist_id, track_id),"
                "FOREIGN KEY(playlist_id) REFERENCES playlists(id) ON DELETE CASCADE,"
                "FOREIGN KEY(track_id) REFERENCES tracks(id) ON DELETE CASCADE"
                ");") != APP_OK) {
        return APP_ERR_DB;
    }
    return APP_OK;
}

void db_close(void) {
    if (g_db) {
        sqlite3_close(g_db);
        g_db = NULL;
    }
}

sqlite3 *db_handle(void) {
    return g_db;
}
