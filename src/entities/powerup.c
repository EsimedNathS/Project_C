/*
 * powerup.c
 * Implémentation du système de power-ups
 */

#include "entities/powerup.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

// Couleurs pour chaque type de power-up (non utilisé avec PNG)
static const sfColor POWERUP_COLORS[] = {
    {100, 255, 100, 255},  // SPEED - Vert
    {255, 200, 100, 255},  // FIRE_RATE - Orange
    {255, 100, 255, 255},  // TRIPLE_SHOT - Magenta
    {100, 200, 255, 255}   // SHIELD - Bleu
};

// Chemins vers les icônes PNG
static const char* POWERUP_ICONS[] = {
    "assets/icons/speed_powerup.png",
    "assets/icons/firerate_powerup.png",
    "assets/icons/triple_powerup.png",
    "assets/icons/shield_powerup.png"
};

/*
 * Crée le gestionnaire de power-ups
 */
PowerUpManager* powerup_manager_create(void)
{
    PowerUpManager* manager = (PowerUpManager*)malloc(sizeof(PowerUpManager));
    if (!manager) {
        printf("Erreur : Impossible d'allouer la mémoire pour le gestionnaire de power-ups\n");
        return NULL;
    }

    // Initialiser le générateur aléatoire
    srand((unsigned int)time(NULL));

    // Charger les textures des icônes
    for (int i = 0; i < POWERUP_COUNT; i++) {
        manager->textures[i] = sfTexture_createFromFile(POWERUP_ICONS[i], NULL);
        if (!manager->textures[i]) {
            printf("Avertissement : Impossible de charger %s\n", POWERUP_ICONS[i]);
        }
    }

    // Initialiser tous les power-ups comme inactifs
    for (int i = 0; i < MAX_POWERUPS; i++) {
        manager->powerups[i].active = false;
        manager->powerups[i].sprite = sfSprite_create();
    }

    // Initialiser les timers des power-ups actifs
    for (int i = 0; i < POWERUP_COUNT; i++) {
        manager->activePowerups[i] = 0;
    }

    printf("Gestionnaire de power-ups créé\n");
    return manager;
}

/*
 * Détruit le gestionnaire de power-ups
 */
void powerup_manager_destroy(PowerUpManager* manager)
{
    if (manager) {
        for (int i = 0; i < MAX_POWERUPS; i++) {
            if (manager->powerups[i].sprite) {
                sfSprite_destroy(manager->powerups[i].sprite);
            }
        }
        for (int i = 0; i < POWERUP_COUNT; i++) {
            if (manager->textures[i]) {
                sfTexture_destroy(manager->textures[i]);
            }
        }
        free(manager);
        printf("Gestionnaire de power-ups détruit\n");
    }
}

/*
 * Fait apparaître un power-up à une position donnée
 */
void powerup_manager_spawn(PowerUpManager* manager, float x, float y)
{
    if (!manager) return;

    // Vérifier la chance de spawn
    if ((rand() % 100) >= POWERUP_SPAWN_CHANCE) {
        return;
    }

    // Trouver un slot libre
    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (!manager->powerups[i].active) {
            manager->powerups[i].active = true;
            manager->powerups[i].x = x;
            manager->powerups[i].y = y;
            manager->powerups[i].type = rand() % POWERUP_COUNT;
            
            // Configurer le sprite
            if (manager->textures[manager->powerups[i].type]) {
                sfSprite_setTexture(manager->powerups[i].sprite, manager->textures[manager->powerups[i].type], sfTrue);
            }
            sfVector2f pos = {x, y};
            sfSprite_setPosition(manager->powerups[i].sprite, pos);
            
            printf("Power-up spawné : type %d à (%.0f, %.0f)\n", manager->powerups[i].type, x, y);
            break;
        }
    }
}

/*
 * Met à jour les power-ups
 */
void powerup_manager_update(PowerUpManager* manager, int windowHeight)
{
    if (!manager) return;

    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (manager->powerups[i].active) {
            // Déplacer vers le bas
            manager->powerups[i].y += POWERUP_SPEED;
            
            sfVector2f pos = {manager->powerups[i].x, manager->powerups[i].y};
            sfSprite_setPosition(manager->powerups[i].sprite, pos);
            
            // Désactiver si hors écran
            if (manager->powerups[i].y > windowHeight) {
                manager->powerups[i].active = false;
            }
        }
    }
}

/*
 * Dessine les power-ups
 */
void powerup_manager_draw(PowerUpManager* manager, sfRenderWindow* window)
{
    if (!manager || !window) return;

    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (manager->powerups[i].active) {
            sfRenderWindow_drawSprite(window, manager->powerups[i].sprite, NULL);
        }
    }
}

/*
 * Vérifie les collisions avec le joueur
 */
bool powerup_manager_check_collision(PowerUpManager* manager, float playerX, float playerY, float playerSize, PowerUpType* collectedType)
{
    if (!manager) return false;

    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (manager->powerups[i].active) {
            float dx = manager->powerups[i].x - playerX;
            float dy = manager->powerups[i].y - playerY;
            
            if (dx < playerSize && dx > -POWERUP_SIZE && dy < playerSize && dy > -POWERUP_SIZE) {
                // Collision détectée
                *collectedType = manager->powerups[i].type;
                manager->powerups[i].active = false;
                
                // Activer le power-up
                manager->activePowerups[*collectedType] = POWERUP_DURATION;
                
                printf("Power-up collecté : type %d\n", *collectedType);
                return true;
            }
        }
    }
    
    return false;
}

/*
 * Met à jour les timers des power-ups actifs
 */
void powerup_manager_update_timers(PowerUpManager* manager)
{
    if (!manager) return;

    for (int i = 0; i < POWERUP_COUNT; i++) {
        if (manager->activePowerups[i] > 0) {
            manager->activePowerups[i]--;
            if (manager->activePowerups[i] == 0) {
                printf("Power-up %d expiré\n", i);
            }
        }
    }
}

/*
 * Vérifie si un type de power-up est actif
 */
bool powerup_manager_is_active(PowerUpManager* manager, PowerUpType type)
{
    if (!manager || type >= POWERUP_COUNT) return false;
    return manager->activePowerups[type] > 0;
}
