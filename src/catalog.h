#ifndef SPOTIFY_CATALOGUE_CATALOG_H
#define SPOTIFY_CATALOGUE_CATALOG_H

#include "error.h"

typedef struct {
    char *id;
    char *title;
    char *artist;
    char *album;
    char *genre;
    int year;
    int duration_seconds;
    char *path;
} Track;

AppError catalog_add_track(const Track *track);
AppError catalog_remove_track(const char *track_id);

#endif
