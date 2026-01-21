# Catalogue de fichiers musicaux (C / GTK4 / SQLite)

Squelette de projet C99 pour la gestion d'un catalogue musical avec IHM GTK4 et persistance SQLite.

## Pré-requis
- GCC (C99)
- GTK4
- SQLite3

## Build
```
make
```

## Exécution
```
./spotify_catalogue
```

Sous Windows (MSYS2 installé) :
```
.\run_spotify.bat
```

Sous PowerShell (script) :
```
powershell -ExecutionPolicy Bypass -File .\run_spotify.ps1
```

## Modules
- `db` : accès SQLite
- `catalog` : gestion des morceaux
- `playlist` : gestion des playlists
- `importer` : importation des fichiers
- `player` : lecture audio (placeholder)
- `ui` : interface GTK4

## SQLite
Tables créées: `tracks`, `playlists`, `playlist_tracks`.
