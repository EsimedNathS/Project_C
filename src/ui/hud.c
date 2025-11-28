/*
 * hud.c
 * Implémentation de l'interface utilisateur
 */

#include "ui/hud.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
 * Crée le HUD
 */
HUD* hud_create(void)
{
    HUD* hud = (HUD*)malloc(sizeof(HUD));
    if (!hud) {
        printf("Erreur : Impossible d'allouer la mémoire pour le HUD\n");
        return NULL;
    }

    // Charger la police système (on utilise une police par défaut de macOS)
    // Note : SFML utilise une police interne si NULL, mais il vaut mieux en spécifier une
    hud->font = sfFont_createFromFile("/System/Library/Fonts/Helvetica.ttc");
    if (!hud->font) {
        // Essayer une alternative
        hud->font = sfFont_createFromFile("/System/Library/Fonts/Supplemental/Arial.ttf");
        if (!hud->font) {
            printf("Avertissement : Police non trouvée, utilisation de la police par défaut\n");
        }
    }

    // Créer le texte pour le score
    hud->scoreText = sfText_create();
    sfText_setFont(hud->scoreText, hud->font);
    sfText_setCharacterSize(hud->scoreText, 24);
    sfText_setFillColor(hud->scoreText, sfWhite);
    sfVector2f scorePos = {10, 10};
    sfText_setPosition(hud->scoreText, scorePos);

    // Créer le texte pour les vies
    hud->livesText = sfText_create();
    sfText_setFont(hud->livesText, hud->font);
    sfText_setCharacterSize(hud->livesText, 24);
    sfText_setFillColor(hud->livesText, sfWhite);
    sfVector2f livesPos = {10, 40};
    sfText_setPosition(hud->livesText, livesPos);

    // Créer le texte pour l'état audio (désactivé - on garde juste l'icône)
    // hud->audioText = sfText_create();
    // sfText_setFont(hud->audioText, hud->font);
    // sfText_setCharacterSize(hud->audioText, 20);
    // sfColor greenColor = {50, 255, 50, 255};
    // sfText_setFillColor(hud->audioText, greenColor);
    // sfVector2f audioPos = {690, 10};
    // sfText_setPosition(hud->audioText, audioPos);
    hud->audioText = NULL;
    
    // Charger les textures des icônes
    hud->heartTexture = sfTexture_createFromFile("assets/icons/heart.png", NULL);
    hud->heartEmptyTexture = sfTexture_createFromFile("assets/icons/heart_empty.png", NULL);
    hud->soundOnTexture = sfTexture_createFromFile("assets/icons/sound_on.png", NULL);
    hud->soundOffTexture = sfTexture_createFromFile("assets/icons/sound_off.png", NULL);
    
    if (!hud->heartTexture || !hud->heartEmptyTexture || !hud->soundOnTexture || !hud->soundOffTexture) {
        printf("Avertissement : Impossible de charger les icônes\n");
    }
    
    // Créer les sprites
    hud->heartSprite = sfSprite_create();
    hud->soundSprite = sfSprite_create();
    
    // Initialiser avec les textures par défaut
    if (hud->heartTexture) sfSprite_setTexture(hud->heartSprite, hud->heartTexture, sfTrue);
    if (hud->soundOnTexture) {
        sfSprite_setTexture(hud->soundSprite, hud->soundOnTexture, sfTrue);
        sfVector2f soundIconPos = {760, 10};
        sfSprite_setPosition(hud->soundSprite, soundIconPos);
    }

    // Créer le texte pour le game over
    hud->gameOverText = sfText_create();
    sfText_setFont(hud->gameOverText, hud->font);
    sfText_setCharacterSize(hud->gameOverText, 48);
    sfColor gameOverColor = {255, 50, 50, 255};
    sfText_setFillColor(hud->gameOverText, gameOverColor);
    sfText_setString(hud->gameOverText, "GAME OVER\nAppuyez sur ESC pour quitter");
    
    // Centrer le texte game over
    sfFloatRect bounds = sfText_getLocalBounds(hud->gameOverText);
    sfVector2f origin = {bounds.width / 2, bounds.height / 2};
    sfText_setOrigin(hud->gameOverText, origin);
    sfVector2f gameOverPos = {400, 300};
    sfText_setPosition(hud->gameOverText, gameOverPos);
    
    // Créer le texte pour le menu pause
    hud->pauseMenuText = sfText_create();
    sfText_setFont(hud->pauseMenuText, hud->font);
    sfText_setCharacterSize(hud->pauseMenuText, 32);
    sfColor pauseColor = {255, 255, 255, 255};  // Blanc
    sfText_setFillColor(hud->pauseMenuText, pauseColor);
    sfText_setString(hud->pauseMenuText, "    P A U S E\n\n\n  TAB - Reprendre\n\n  N - Recommencer\n\n  ESC - Quitter");
    
    // Centrer le texte pause
    sfFloatRect pauseBounds = sfText_getLocalBounds(hud->pauseMenuText);
    sfVector2f pauseOrigin = {pauseBounds.width / 2, pauseBounds.height / 2};
    sfText_setOrigin(hud->pauseMenuText, pauseOrigin);
    sfVector2f pausePos = {400, 300};
    sfText_setPosition(hud->pauseMenuText, pausePos);
    
    // Créer le fond modal pour le menu pause
    hud->pauseModalBackground = sfRectangleShape_create();
    sfVector2f modalSize = {500, 350};
    sfRectangleShape_setSize(hud->pauseModalBackground, modalSize);
    sfColor modalBgColor = {0, 0, 0, 200};  // Noir semi-transparent
    sfRectangleShape_setFillColor(hud->pauseModalBackground, modalBgColor);
    sfVector2f modalPos = {150, 125};
    sfRectangleShape_setPosition(hud->pauseModalBackground, modalPos);
    
    // Créer la bordure du modal
    hud->pauseModalBorder = sfRectangleShape_create();
    sfRectangleShape_setSize(hud->pauseModalBorder, modalSize);
    sfRectangleShape_setFillColor(hud->pauseModalBorder, sfTransparent);
    sfColor borderColor = {100, 200, 255, 255};  // Bleu clair
    sfRectangleShape_setOutlineColor(hud->pauseModalBorder, borderColor);
    sfRectangleShape_setOutlineThickness(hud->pauseModalBorder, 3);
    sfRectangleShape_setPosition(hud->pauseModalBorder, modalPos);
    
    // Initialiser l'état
    hud->currentLives = 3;
    hud->audioEnabled = true;

    printf("HUD créé avec succès\n");
    return hud;
}

/*
 * Détruit le HUD
 */
void hud_destroy(HUD* hud)
{
    if (hud) {
        if (hud->scoreText) sfText_destroy(hud->scoreText);
        if (hud->livesText) sfText_destroy(hud->livesText);
        if (hud->gameOverText) sfText_destroy(hud->gameOverText);
        if (hud->pauseMenuText) sfText_destroy(hud->pauseMenuText);
        if (hud->audioText) sfText_destroy(hud->audioText);
        
        if (hud->heartSprite) sfSprite_destroy(hud->heartSprite);
        if (hud->soundSprite) sfSprite_destroy(hud->soundSprite);
        
        if (hud->pauseModalBackground) sfRectangleShape_destroy(hud->pauseModalBackground);
        if (hud->pauseModalBorder) sfRectangleShape_destroy(hud->pauseModalBorder);
        
        if (hud->heartTexture) sfTexture_destroy(hud->heartTexture);
        if (hud->heartEmptyTexture) sfTexture_destroy(hud->heartEmptyTexture);
        if (hud->soundOnTexture) sfTexture_destroy(hud->soundOnTexture);
        if (hud->soundOffTexture) sfTexture_destroy(hud->soundOffTexture);
        
        if (hud->font) sfFont_destroy(hud->font);
        free(hud);
        printf("HUD détruit\n");
    }
}

/*
 * Met à jour les textes du HUD
 */
void hud_update(HUD* hud, int score, int lives)
{
    if (!hud) return;

    // Mettre à jour le score
    char scoreStr[64];
    snprintf(scoreStr, sizeof(scoreStr), "Score: %d", score);
    sfText_setString(hud->scoreText, scoreStr);

    // Sauvegarder les vies pour le rendu
    hud->currentLives = lives;
    
    // Mettre à jour les vies (juste le texte, les icônes sont dessinées dans hud_draw)
    char livesStr[64];
    snprintf(livesStr, sizeof(livesStr), "Vies:");
    sfText_setString(hud->livesText, livesStr);
}

/*
 * Met à jour l'affichage de l'état audio
 */
void hud_update_audio_status(HUD* hud, bool audioEnabled)
{
    if (!hud) return;

    hud->audioEnabled = audioEnabled;
    
    if (audioEnabled) {
        if (hud->soundOnTexture) {
            sfSprite_setTexture(hud->soundSprite, hud->soundOnTexture, sfTrue);
        }
    } else {
        if (hud->soundOffTexture) {
            sfSprite_setTexture(hud->soundSprite, hud->soundOffTexture, sfTrue);
        }
    }
}

/*
 * Dessine le HUD
 */
void hud_draw(HUD* hud, sfRenderWindow* window, bool gameOver, bool paused)
{
    if (!hud || !window) return;

    // Toujours afficher le score
    sfRenderWindow_drawText(window, hud->scoreText, NULL);
    
    // Afficher le texte des vies
    sfRenderWindow_drawText(window, hud->livesText, NULL);
    
    // Dessiner les icônes de vie (cœurs)
    if (hud->heartSprite) {
        sfFloatRect livesTextBounds = sfText_getGlobalBounds(hud->livesText);
        float lifeIconX = livesTextBounds.left + livesTextBounds.width + 10;
        float lifeIconY = livesTextBounds.top + 2;
        
        // Dessiner jusqu'à 3 icônes de vie
        for (int i = 0; i < 3; i++) {
            sfVector2f iconPos = {lifeIconX + i * 36, lifeIconY};
            sfSprite_setPosition(hud->heartSprite, iconPos);
            
            // Utiliser texture pleine ou vide selon les vies
            if (i < hud->currentLives) {
                if (hud->heartTexture) {
                    sfSprite_setTexture(hud->heartSprite, hud->heartTexture, sfTrue);
                }
            } else {
                if (hud->heartEmptyTexture) {
                    sfSprite_setTexture(hud->heartSprite, hud->heartEmptyTexture, sfTrue);
                }
            }
            sfRenderWindow_drawSprite(window, hud->heartSprite, NULL);
        }
    }
    
    // Afficher l'icône audio
    if (hud->soundSprite) {
        sfRenderWindow_drawSprite(window, hud->soundSprite, NULL);
    }

    // Afficher le menu pause si en pause
    if (paused) {
        // Dessiner le fond modal
        if (hud->pauseModalBackground) {
            sfRenderWindow_drawRectangleShape(window, hud->pauseModalBackground, NULL);
        }
        // Dessiner la bordure
        if (hud->pauseModalBorder) {
            sfRenderWindow_drawRectangleShape(window, hud->pauseModalBorder, NULL);
        }
        // Dessiner le texte par-dessus
        sfRenderWindow_drawText(window, hud->pauseMenuText, NULL);
    }
    
    // Afficher le game over si nécessaire
    if (gameOver) {
        sfRenderWindow_drawText(window, hud->gameOverText, NULL);
    }
}
