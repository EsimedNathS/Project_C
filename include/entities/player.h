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
    sfConvexShape* shape;  // Forme graphique (triangle)
    float x;               // Position X
    float y;               // Position Y
    float speed;           // Vitesse de déplacement
} Player;

// Fonctions de gestion du joueur
Player* player_create(float startX, float startY);
void player_destroy(Player* player);
void player_update(Player* player, float windowWidth, float windowHeight);
void player_draw(Player* player, sfRenderWindow* window);
void player_move(Player* player, float dx, float dy);
float player_get_x(Player* player);
float player_get_y(Player* player);

#endif // PLAYER_H
