/*
 * hud.h
 * Interface utilisateur (score, vies, game over)
 */

#ifndef HUD_H
#define HUD_H

#include <SFML/Graphics.h>
#include <stdbool.h>
#include "entities/powerup.h"
#include "ui/menu.h"

// Structure pour le HUD
typedef struct {
    sfFont* font;
    sfText* scoreText;
    sfText* livesText;
    sfText* gameOverText;
    sfText* pauseMenuText;
    sfText* audioText;
    
    // Textures et sprites pour les icônes
    sfTexture* heartTexture;
    sfTexture* heartEmptyTexture;
    sfTexture* soundOnTexture;
    sfTexture* soundOffTexture;
    
    sfSprite* heartSprite;
    sfSprite* soundSprite;
    
    // Modal pour le menu pause
    sfRectangleShape* pauseModalBackground;
    sfRectangleShape* pauseModalBorder;
    
    // État interne
    int currentLives;
    bool audioEnabled;
} HUD;

// Fonctions du HUD
HUD* hud_create(void);
void hud_destroy(HUD* hud);
void hud_update(HUD* hud, int score, int lives);
void hud_update_audio_status(HUD* hud, bool audioEnabled);
void hud_draw(HUD* hud, sfRenderWindow* window, bool gameOver, bool paused, bool showScore);
void hud_draw_active_powerups(HUD* hud, sfRenderWindow* window, PowerUpManager* powerupManager, int speedLevel, int fireRateLevel, float currentSpeed, int shootCooldown, int baseShootCooldown);
void hud_draw_game_over_screen(HUD* hud, sfRenderWindow* window, int score, int playTimeSeconds, int speedLevel, int fireRateLevel, float currentSpeed, int shootCooldown, int baseShootCooldown, GameMode gameMode);

#endif // HUD_H
