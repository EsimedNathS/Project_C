/*
 * bullet.h
 * Gestion des projectiles (tirs du joueur)
 */

#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Constantes des projectiles
#define BULLET_WIDTH 4.0f
#define BULLET_HEIGHT 15.0f
#define BULLET_SPEED 8.0f
#define MAX_BULLETS 50  // Nombre maximum de projectiles à l'écran

// Structure d'un projectile
typedef struct {
    sfRectangleShape* shape;  // Forme graphique (rectangle)
    float x;                   // Position X
    float y;                   // Position Y
    float speed;               // Vitesse (vers le haut)
    bool active;               // Le projectile est-il actif ?
} Bullet;

// Structure pour gérer tous les projectiles
typedef struct {
    Bullet bullets[MAX_BULLETS];  // Tableau de projectiles
    int count;                     // Nombre de projectiles actifs
} BulletManager;

// Fonctions de gestion des projectiles
BulletManager* bullet_manager_create(void);
void bullet_manager_destroy(BulletManager* manager);
void bullet_manager_shoot(BulletManager* manager, float x, float y);
void bullet_manager_shoot_triple(BulletManager* manager, float x, float y);
void bullet_manager_update(BulletManager* manager);
void bullet_manager_draw(BulletManager* manager, sfRenderWindow* window);

#endif // BULLET_H
