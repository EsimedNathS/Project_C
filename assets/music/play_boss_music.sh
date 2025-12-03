#!/bin/bash
FLAG_FILE="/tmp/boss_music_$$.flag"
touch "$FLAG_FILE"

while [ -f "$FLAG_FILE" ]; do
    afplay "$(dirname "$0")/cell_theme.mp4"
    # Petit délai pour éviter une boucle trop rapide si le fichier manque
    sleep 0.1
done
