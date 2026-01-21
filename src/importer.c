#include "importer.h"
#include <sys/stat.h>

AppError importer_scan_path(const char *path) {
    if (!path) {
        return APP_ERR_INVALID_ARG;
    }
    struct stat st;
    if (stat(path, &st) != 0) {
        return APP_ERR_IO;
    }
    if (!(st.st_mode & S_IFDIR)) {
        return APP_ERR_INVALID_ARG;
    }
    return APP_OK;
}
