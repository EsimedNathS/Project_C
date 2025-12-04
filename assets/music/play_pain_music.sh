#!/bin/bash
FLAG_FILE="/tmp/boss_music_$$.flag"
touch "$FLAG_FILE"

while [ -f "$FLAG_FILE" ]; do
    afplay "assets/music/pain_theme.mov"
    sleep 0.1
done
