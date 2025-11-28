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

    // Créer le texte pour l'état audio
    hud->audioText = sfText_create();
    sfText_setFont(hud->audioText, hud->font);
    sfText_setCharacterSize(hud->audioText, 20);
    sfColor greenColor = {50, 255, 50, 255};
    sfText_setFillColor(hud->audioText, greenColor);
    sfText_setString(hud->audioText, "🔊 SON ACTIVÉ");
    sfVector2f audioPos = {650, 10};
    sfText_setPosition(hud->audioText, audioPos);

    // Créer le texte pour le game over
    hud->gameOverText = sfText_create();
    sfText_setFont(hud->gameOverText, hud->font);
    sfText_setCharacterSize(hud->gameOverText, 48);
    sfColor redColor = {255, 50, 50, 255};
    sfText_setFillColor(hud->gameOverText, redColor);
    sfText_setString(hud->gameOverText, "GAME OVER\nAppuyez sur ESC pour quitter");
    
    // Centrer le texte game over
    sfFloatRect bounds = sfText_getLocalBounds(hud->gameOverText);
    sfVector2f origin = {bounds.width / 2, bounds.height / 2};
    sfText_setOrigin(hud->gameOverText, origin);
    sfVector2f gameOverPos = {400, 300};
    sfText_setPosition(hud->gameOverText, gameOverPos);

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
        if (hud->audioText) sfText_destroy(hud->audioText);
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

    // Mettre à jour les vies avec des cœurs
    char livesStr[64];
    snprintf(livesStr, sizeof(livesStr), "Vies: ");
    for (int i = 0; i < lives; i++) {
        strcat(livesStr, "♥ ");
    }
    sfText_setString(hud->livesText, livesStr);
    
    // Changer la couleur selon les vies restantes
    if (lives <= 1) {
        sfColor redColor = {255, 50, 50, 255};
        sfText_setFillColor(hud->livesText, redColor);
    } else if (lives <= 2) {
        sfColor orangeColor = {255, 165, 0, 255};
        sfText_setFillColor(hud->livesText, orangeColor);
    } else {
        sfText_setFillColor(hud->livesText, sfWhite);
    }
}

/*
 * Met à jour l'affichage de l'état audio
 */
void hud_update_audio_status(HUD* hud, bool audioEnabled)
{
    if (!hud) return;

    if (audioEnabled) {
        sfText_setString(hud->audioText, "🔊 SON ACTIVÉ");
        sfColor greenColor = {50, 255, 50, 255};
        sfText_setFillColor(hud->audioText, greenColor);
    } else {
        sfText_setString(hud->audioText, "🔇 SON DÉSACTIVÉ");
        sfColor redColor = {255, 50, 50, 255};
        sfText_setFillColor(hud->audioText, redColor);
    }
}

/*
 * Dessine le HUD
 */
void hud_draw(HUD* hud, sfRenderWindow* window, bool gameOver)
{
    if (!hud || !window) return;

    // Toujours afficher le score et les vies
    sfRenderWindow_drawText(window, hud->scoreText, NULL);
    sfRenderWindow_drawText(window, hud->livesText, NULL);
    sfRenderWindow_drawText(window, hud->audioText, NULL);

    // Afficher le game over si nécessaire
    if (gameOver) {
        sfRenderWindow_drawText(window, hud->gameOverText, NULL);
    }
}
