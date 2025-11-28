#!/bin/bash

# Créer une icône de coeur rouge avec sips (outil macOS)
# On va utiliser des emojis système et les convertir

# Coeur rouge
sips -s format png --out heart.png /System/Library/CoreServices/CoreTypes.bundle/Contents/Resources/AlertStopIcon.icns 2>/dev/null || echo "Alternative method..."

# Alternative: utiliser SF Symbols si disponible
if command -v sficon &> /dev/null; then
    sficon -n heart.fill -c red -o heart.png
    sficon -n heart -c gray -o heart_empty.png  
    sficon -n speaker.wave.2.fill -c green -o sound_on.png
    sficon -n speaker.slash.fill -c red -o sound_off.png
else
    echo "Création manuelle des icônes..."
    
    # Utiliser ImageMagick si disponible
    if command -v convert &> /dev/null; then
        # Coeur rouge
        convert -size 32x32 xc:transparent -fill "rgb(255,50,50)" \
            -draw "path 'M 16,8 L 10,2 L 4,2 L 1,5 L 1,10 L 16,28 L 31,10 L 31,5 L 28,2 L 22,2 Z'" \
            heart.png
        
        # Coeur gris
        convert -size 32x32 xc:transparent -fill "rgb(80,80,80)" \
            -draw "path 'M 16,8 L 10,2 L 4,2 L 1,5 L 1,10 L 16,28 L 31,10 L 31,5 L 28,2 L 22,2 Z'" \
            heart_empty.png
            
        # Son activé
        convert -size 32x32 xc:transparent -fill "rgb(50,255,50)" \
            -draw "polygon 8,12 8,20 14,20 20,26 20,6 14,12" \
            -draw "arc 22,10 30,22 290,70" \
            sound_on.png
            
        # Son désactivé  
        convert -size 32x32 xc:transparent -fill "rgb(255,50,50)" \
            -draw "polygon 8,12 8,20 14,20 20,26 20,6 14,12" \
            -draw "line 22,10 30,22" -draw "line 22,22 30,10" \
            sound_off.png
    fi
fi

echo "Done!"
