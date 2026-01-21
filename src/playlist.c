#include "playlist.h"
#include "db.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static AppError bind_text(sqlite3_stmt *stmt, int index, const char *value) {
    if (!value) {
        sqlite3_bind_null(stmt, index);
        return APP_OK;
    }
    if (sqlite3_bind_text(stmt, index, value, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    return APP_OK;
}

static void generate_id(char *buffer, size_t size) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned) time(NULL));
        seeded = 1;
    }
    snprintf(buffer, size, "PL-%ld-%d", (long) time(NULL), rand() % 10000);
}

AppError playlist_create(const char *name, char **out_id) {
    if (!name || !out_id) {
        return APP_ERR_INVALID_ARG;
    }
    sqlite3 *db = db_handle();
    if (!db) {
        return APP_ERR_DB;
    }
    const char *sql = "INSERT INTO playlists(id, name) VALUES(?, ?);";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    char id[64];
    generate_id(id, sizeof(id));
    if (bind_text(stmt, 1, id) != APP_OK || bind_text(stmt, 2, name) != APP_OK) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    sqlite3_finalize(stmt);
    *out_id = strdup(id);
    return *out_id ? APP_OK : APP_ERR_IO;
}

AppError playlist_add_track(const char *playlist_id, const char *track_id) {
    if (!playlist_id || !track_id) {
        return APP_ERR_INVALID_ARG;
    }
    sqlite3 *db = db_handle();
    if (!db) {
        return APP_ERR_DB;
    }
    const char *sql = "INSERT OR IGNORE INTO playlist_tracks(playlist_id, track_id) VALUES(?, ?);";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    if (bind_text(stmt, 1, playlist_id) != APP_OK || bind_text(stmt, 2, track_id) != APP_OK) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    sqlite3_finalize(stmt);
    return APP_OK;
}

AppError playlist_remove_track(const char *playlist_id, const char *track_id) {
    if (!playlist_id || !track_id) {
        return APP_ERR_INVALID_ARG;
    }
    sqlite3 *db = db_handle();
    if (!db) {
        return APP_ERR_DB;
    }
    const char *sql = "DELETE FROM playlist_tracks WHERE playlist_id = ? AND track_id = ?;";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    if (bind_text(stmt, 1, playlist_id) != APP_OK || bind_text(stmt, 2, track_id) != APP_OK) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return APP_ERR_DB;
    }
    sqlite3_finalize(stmt);
    return APP_OK;
}
