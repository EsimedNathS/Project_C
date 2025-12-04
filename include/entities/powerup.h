/*
 * powerup.h
 * Système de power-ups (bonus)
 */

#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Types de power-ups
typedef enum {
    POWERUP_SPEED,       // Augmente la vitesse du joueur
    POWERUP_FIRE_RATE,   // Augmente la cadence de tir
    POWERUP_TRIPLE_SHOT, // Tir triple
    POWERUP_SHIELD,      // Bouclier temporaire
    POWERUP_COUNT        // Nombre total de types
} PowerUpType;

// Constantes
#define POWERUP_SIZE 32
#define POWERUP_SPEED 2.0f
#define MAX_POWERUPS 10
#define POWERUP_SPAWN_CHANCE 15  // 15% de chance de spawn à la mort d'un ennemi
#define POWERUP_DURATION 180     // 3 secondes à 60 FPS (réduit de 5s)

// Structure d'un power-up
typedef struct {
    float x;
    float y;
    PowerUpType type;
    bool active;
    sfSprite* sprite;
} PowerUp;

// Gestionnaire de power-ups
typedef struct {
    PowerUp powerups[MAX_POWERUPS];
    sfTexture* textures[POWERUP_COUNT];
    int activePowerups[POWERUP_COUNT];  // Timers pour chaque type actif
} PowerUpManager;

// Fonctions du gestionnaire
PowerUpManager* powerup_manager_create(void);
void powerup_manager_destroy(PowerUpManager* manager);
void powerup_manager_spawn(PowerUpManager* manager, float x, float y);
void powerup_manager_update(PowerUpManager* manager, int windowHeight);
void powerup_manager_draw(PowerUpManager* manager, sfRenderWindow* window);
bool powerup_manager_check_collision(PowerUpManager* manager, float playerX, float playerY, float playerSize, PowerUpType* collectedType);
void powerup_manager_update_timers(PowerUpManager* manager);
bool powerup_manager_is_active(PowerUpManager* manager, PowerUpType type);

#endif // POWERUP_H
