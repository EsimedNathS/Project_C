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
    sfText_setString(hud->pauseMenuText, "    P A U S E\n\n\n  TAB - Reprendre\n\n  N - Recommencer\n\n  M - Menu principal\n\n  ESC - Quitter");
    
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
void hud_draw(HUD* hud, sfRenderWindow* window, bool gameOver, bool paused, bool showScore)
{
    if (!hud || !window) return;

    // Afficher le score seulement si demandé (pas en mode entraînement)
    if (showScore) {
        sfRenderWindow_drawText(window, hud->scoreText, NULL);
    }
    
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

/*
 * Dessine les power-ups actifs et les upgrades permanents
 */
void hud_draw_active_powerups(HUD* hud, sfRenderWindow* window, PowerUpManager* powerupManager, int speedLevel, int fireRateLevel, float currentSpeed, int shootCooldown, int baseShootCooldown)
{
    (void)shootCooldown;  // Paramètre non utilisé
    if (!hud || !window || !powerupManager) return;

    float startY = 70;
    int displayCount = 0;

    // Afficher les upgrades permanents SPEED et FIRE_RATE avec stats détaillées
    if (speedLevel >= 1) {  // Afficher dès le niveau 1 (toujours)
        sfText* speedText = sfText_create();
        sfText_setFont(speedText, hud->font);
        sfText_setCharacterSize(speedText, 18);
        sfColor speedColor = {100, 255, 100, 255};
        sfText_setFillColor(speedText, speedColor);
        
        char speedStr[64];
        snprintf(speedStr, sizeof(speedStr), "SPEED Lv.%d (%.1f)", speedLevel, currentSpeed);
        sfText_setString(speedText, speedStr);
        
        sfVector2f pos = {10, startY + displayCount * 25};
        sfText_setPosition(speedText, pos);
        
        sfRenderWindow_drawText(window, speedText, NULL);
        sfText_destroy(speedText);
        
        displayCount++;
    }
    
    if (fireRateLevel >= 1) {  // Afficher dès le niveau 1 (toujours)
        sfText* fireText = sfText_create();
        sfText_setFont(fireText, hud->font);
        sfText_setCharacterSize(fireText, 18);
        sfColor fireColor = {255, 200, 100, 255};
        sfText_setFillColor(fireText, fireColor);
        
        char fireStr[64];
        int currentCooldown = baseShootCooldown / fireRateLevel;
        if (currentCooldown < 3) currentCooldown = 3;
        float shotsPerSecond = 60.0f / currentCooldown;
        snprintf(fireStr, sizeof(fireStr), "FIRE RATE Lv.%d (%.1f/s)", fireRateLevel, shotsPerSecond);
        sfText_setString(fireText, fireStr);
        
        sfVector2f pos = {10, startY + displayCount * 25};
        sfText_setPosition(fireText, pos);
        
        sfRenderWindow_drawText(window, fireText, NULL);
        sfText_destroy(fireText);
        
        displayCount++;
    }

    // Afficher les power-ups temporaires (TRIPLE_SHOT et SHIELD uniquement)
    const char* powerupNames[] = {"", "", "TRIPLE SHOT", "SHIELD"};
    const sfColor powerupColors[] = {
        {0, 0, 0, 0},              // SPEED (ignoré)
        {0, 0, 0, 0},              // FIRE_RATE (ignoré)
        {255, 100, 255, 255},      // TRIPLE_SHOT - Magenta
        {100, 200, 255, 255}       // SHIELD - Bleu
    };

    for (int i = 2; i < POWERUP_COUNT; i++) {  // Commencer à 2 pour ignorer SPEED et FIRE_RATE
        if (powerup_manager_is_active(powerupManager, (PowerUpType)i)) {
            sfText* powerupText = sfText_create();
            sfText_setFont(powerupText, hud->font);
            sfText_setCharacterSize(powerupText, 18);
            sfText_setFillColor(powerupText, powerupColors[i]);
            
            char powerupStr[64];
            int timeLeft = powerupManager->activePowerups[i] / 60;
            snprintf(powerupStr, sizeof(powerupStr), "%s (%ds)", powerupNames[i], timeLeft);
            sfText_setString(powerupText, powerupStr);
            
            sfVector2f pos = {10, startY + displayCount * 25};
            sfText_setPosition(powerupText, pos);
            
            sfRenderWindow_drawText(window, powerupText, NULL);
            sfText_destroy(powerupText);
            
            displayCount++;
        }
    }
}

/*
 * Dessine un écran Game Over style arcade avec toutes les statistiques
 */
void hud_draw_game_over_screen(HUD* hud, sfRenderWindow* window, int score, int playTimeSeconds, int speedLevel, int fireRateLevel, float currentSpeed, int shootCooldown, int baseShootCooldown, GameMode gameMode)
{
    (void)shootCooldown;  // Paramètre non utilisé
    if (!hud || !window) return;

    // Fond semi-transparent
    sfRectangleShape* background = sfRectangleShape_create();
    sfVector2f bgSize = {800, 600};
    sfRectangleShape_setSize(background, bgSize);
    sfColor bgColor = {0, 0, 0, 220};
    sfRectangleShape_setFillColor(background, bgColor);
    sfRenderWindow_drawRectangleShape(window, background, NULL);
    sfRectangleShape_destroy(background);

    // Bordure du tableau de scores style arcade
    sfRectangleShape* border = sfRectangleShape_create();
    sfVector2f borderSize = {600, 450};
    sfRectangleShape_setSize(border, borderSize);
    sfVector2f borderPos = {100, 75};
    sfRectangleShape_setPosition(border, borderPos);
    sfColor borderColor = {255, 200, 0, 255}; // Jaune doré
    sfRectangleShape_setOutlineColor(border, borderColor);
    sfRectangleShape_setOutlineThickness(border, 4);
    sfColor borderFill = {20, 20, 40, 255};
    sfRectangleShape_setFillColor(border, borderFill);
    sfRenderWindow_drawRectangleShape(window, border, NULL);
    sfRectangleShape_destroy(border);

    // Titre "GAME OVER" style arcade
    sfText* titleText = sfText_create();
    sfText_setFont(titleText, hud->font);
    sfText_setString(titleText, "GAME OVER");
    sfText_setCharacterSize(titleText, 60);
    sfColor titleColor = {255, 50, 50, 255}; // Rouge vif
    sfText_setFillColor(titleText, titleColor);
    sfText_setOutlineColor(titleText, sfBlack);
    sfText_setOutlineThickness(titleText, 3);
    
    // Centrer le titre
    sfFloatRect titleBounds = sfText_getLocalBounds(titleText);
    sfVector2f titleOrigin = {titleBounds.width / 2, 0};
    sfText_setOrigin(titleText, titleOrigin);
    sfVector2f titlePos = {400, 100};
    sfText_setPosition(titleText, titlePos);
    sfRenderWindow_drawText(window, titleText, NULL);
    sfText_destroy(titleText);

    // Ligne de séparation
    sfRectangleShape* separator = sfRectangleShape_create();
    sfVector2f sepSize = {500, 2};
    sfRectangleShape_setSize(separator, sepSize);
    sfVector2f sepPos = {150, 180};
    sfRectangleShape_setPosition(separator, sepPos);
    sfRectangleShape_setFillColor(separator, borderColor);
    sfRenderWindow_drawRectangleShape(window, separator, NULL);
    sfRectangleShape_destroy(separator);

    // Calculer les statistiques
    int minutes = playTimeSeconds / 60;
    int seconds = playTimeSeconds % 60;
    float fireRate = 60.0f / (baseShootCooldown / (1.0f + (fireRateLevel - 1) * 0.4f));

    // Tableau des scores avec toutes les stats
    char statsLines[6][100];
    int numLines;
    
    if (gameMode == GAME_MODE_BOSS_TRAINING) {
        // Mode entraînement : pas de score
        snprintf(statsLines[0], sizeof(statsLines[0]), "ENTRAINEMENT TERMINE");
        snprintf(statsLines[1], sizeof(statsLines[1]), "TEMPS : %02d:%02d", minutes, seconds);
        snprintf(statsLines[2], sizeof(statsLines[2]), "VITESSE : Niveau %d (%.1f)", speedLevel, currentSpeed);
        snprintf(statsLines[3], sizeof(statsLines[3]), "CADENCE : Niveau %d (%.1f/s)", fireRateLevel, fireRate);
        snprintf(statsLines[4], sizeof(statsLines[4]), "N = Rejouer    M = Menu");
        numLines = 5;
    } else {
        // Mode classique/boss rush : avec score
        snprintf(statsLines[0], sizeof(statsLines[0]), "SCORE FINAL");
        snprintf(statsLines[1], sizeof(statsLines[1]), "%d POINTS", score);
        snprintf(statsLines[2], sizeof(statsLines[2]), "TEMPS DE JEU : %02d:%02d", minutes, seconds);
        snprintf(statsLines[3], sizeof(statsLines[3]), "VITESSE : Niveau %d (%.1f)", speedLevel, currentSpeed);
        snprintf(statsLines[4], sizeof(statsLines[4]), "CADENCE DE TIR : Niveau %d (%.1f/s)", fireRateLevel, fireRate);
        snprintf(statsLines[5], sizeof(statsLines[5]), "N = Rejouer    M = Menu");
        numLines = 6;
    }

    // Couleurs pour chaque ligne
    sfColor lineColors[] = {
        {255, 255, 100, 255},  // Jaune pour le titre
        {100, 255, 100, 255},  // Vert pour le score/temps
        {150, 200, 255, 255},  // Bleu clair pour le temps/vitesse
        {255, 150, 100, 255},  // Orange pour la vitesse/cadence
        {255, 200, 100, 255},  // Orange clair pour le tir/instruction
        {200, 200, 200, 255}   // Gris clair pour l'instruction
    };

    int sizes[] = {32, 48, 26, 26, 26, 22};
    float yPositions[] = {210, 250, 320, 360, 400, 470};

    // Afficher toutes les lignes
    for (int i = 0; i < numLines; i++) {
        sfText* lineText = sfText_create();
        sfText_setFont(lineText, hud->font);
        sfText_setString(lineText, statsLines[i]);
        sfText_setCharacterSize(lineText, sizes[i]);
        sfText_setFillColor(lineText, lineColors[i]);
        
        if (i == 1 && gameMode != GAME_MODE_BOSS_TRAINING) { // Score en gros avec ombre (sauf en entraînement)
            sfText_setOutlineColor(lineText, sfBlack);
            sfText_setOutlineThickness(lineText, 2);
        }
        
        // Centrer chaque ligne
        sfFloatRect bounds = sfText_getLocalBounds(lineText);
        sfVector2f origin = {bounds.width / 2, 0};
        sfText_setOrigin(lineText, origin);
        sfVector2f pos = {400, yPositions[i]};
        sfText_setPosition(lineText, pos);
        
        sfRenderWindow_drawText(window, lineText, NULL);
        sfText_destroy(lineText);
    }
}
