#ifndef SPOTIFY_CATALOGUE_PLAYER_H
#define SPOTIFY_CATALOGUE_PLAYER_H

#include "error.h"

AppError player_play(const char *track_id);
AppError player_pause(void);
AppError player_resume(void);
AppError player_stop(void);

#endif
