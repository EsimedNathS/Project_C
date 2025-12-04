#!/bin/bash
# Script pour jouer la musique des Amiraux en boucle

FLAG_FILE="/tmp/boss_music_$$.flag"
MUSIC_FILE="assets/music/amirals_theme.mp3"

# Créer le fichier flag
touch "$FLAG_FILE"

# Boucle de lecture
while [ -f "$FLAG_FILE" ]; do
    afplay "$MUSIC_FILE"
done
