#include "player.h"

AppError player_play(const char *track_id) {
    if (!track_id) {
        return APP_ERR_INVALID_ARG;
    }
    return APP_ERR_NOT_IMPLEMENTED;
}

AppError player_pause(void) {
    return APP_ERR_NOT_IMPLEMENTED;
}

AppError player_resume(void) {
    return APP_ERR_NOT_IMPLEMENTED;
}

AppError player_stop(void) {
    return APP_ERR_NOT_IMPLEMENTED;
}
