#ifndef SPOTIFY_CATALOGUE_PLAYLIST_H
#define SPOTIFY_CATALOGUE_PLAYLIST_H

#include "error.h"

typedef struct {
    char *id;
    char *name;
} Playlist;

AppError playlist_create(const char *name, char **out_id);
AppError playlist_add_track(const char *playlist_id, const char *track_id);
AppError playlist_remove_track(const char *playlist_id, const char *track_id);

#endif
