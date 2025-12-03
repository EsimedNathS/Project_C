/*
 * player.h
 * Gestion du vaisseau joueur
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Constantes du joueur
#define PLAYER_SPEED 5.0f
#define PLAYER_SIZE 20.0f

// Structure représentant le joueur
typedef struct {
    sfSprite* sprite;       // Sprite du vaisseau
    sfTexture* texture;     // Texture normale
    sfTexture* shieldTexture; // Texture avec shield
    float x;                // Position X
    float y;                // Position Y
    float speed;            // Vitesse de déplacement
    float baseSpeed;        // Vitesse de base (pour reset)
    bool hasShield;         // Shield actif
    int speedLevel;         // Niveau d'amélioration vitesse (permanent)
    int fireRateLevel;      // Niveau d'amélioration cadence tir (permanent)
} Player;

// Fonctions de gestion du joueur
Player* player_create(float startX, float startY);
void player_destroy(Player* player);
void player_update(Player* player, float windowWidth, float windowHeight);
void player_draw(Player* player, sfRenderWindow* window);
void player_move(Player* player, float dx, float dy);
float player_get_x(Player* player);
float player_get_y(Player* player);
void player_apply_speed_boost(Player* player, bool enable);
void player_set_shield(Player* player, bool enable);
bool player_has_shield(Player* player);
void player_upgrade_speed(Player* player);
void player_upgrade_fire_rate(Player* player);
int player_get_speed_level(Player* player);
int player_get_fire_rate_level(Player* player);
float player_get_speed(Player* player);

#endif // PLAYER_H
