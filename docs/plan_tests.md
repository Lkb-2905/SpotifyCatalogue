# Plan de tests - Catalogue musical (C)

## Fonctionnels
- Import d'un fichier audio valide.
- Détection doublon (chemin + métadonnées).
- Création/édition/suppression playlist.
- Lecture d'une playlist (ordre normal/aléatoire).
- Création des tables SQLite au démarrage.

## Techniques
- Erreurs gérées (fichier corrompu, DB inaccessible, etc.).
- Tests d'intégration : Import → Catalogue → Playlist → Lecture.
