#include "catalog.h"
#include "db.h"
#include <stddef.h>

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

AppError catalog_add_track(const Track *track) {
    if (!track) {
        return APP_ERR_INVALID_ARG;
    }
    sqlite3 *db = db_handle();
    if (!db) {
        return APP_ERR_DB;
    }
    const char *sql = "INSERT INTO tracks(id, title, artist, album, genre, year, duration, path) "
                      "VALUES(?, ?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    if (bind_text(stmt, 1, track->id) != APP_OK ||
        bind_text(stmt, 2, track->title) != APP_OK ||
        bind_text(stmt, 3, track->artist) != APP_OK ||
        bind_text(stmt, 4, track->album) != APP_OK ||
        bind_text(stmt, 5, track->genre) != APP_OK ||
        sqlite3_bind_int(stmt, 6, track->year) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 7, track->duration_seconds) != SQLITE_OK ||
        bind_text(stmt, 8, track->path) != APP_OK) {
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

AppError catalog_remove_track(const char *track_id) {
    if (!track_id) {
        return APP_ERR_INVALID_ARG;
    }
    sqlite3 *db = db_handle();
    if (!db) {
        return APP_ERR_DB;
    }
    const char *sql = "DELETE FROM tracks WHERE id = ?;";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return APP_ERR_DB;
    }
    if (sqlite3_bind_text(stmt, 1, track_id, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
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
