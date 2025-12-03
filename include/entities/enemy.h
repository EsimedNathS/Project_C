/*
 * enemy.h
 * Gestion des ennemis
 */

#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.h>
#include <stdbool.h>
#include "bullet.h"

// Constantes des ennemis
#define ENEMY_SIZE 25.0f
#define ENEMY_SPEED 2.0f
#define MAX_ENEMIES 20
#define SPAWN_DELAY 60  // Frames entre chaque spawn (1 seconde à 60 FPS)

// Structure d'un ennemi
typedef struct {
    sfCircleShape* shape;  // Forme graphique (cercle)
    float x;               // Position X
    float y;               // Position Y
    float speed;           // Vitesse de descente
    bool active;           // L'ennemi est-il actif ?
    int health;            // Points de vie
    int maxHealth;         // HP max (pour affichage)
} Enemy;

// Structure pour gérer tous les ennemis
typedef struct {
    Enemy enemies[MAX_ENEMIES];  // Tableau d'ennemis
    int count;                    // Nombre d'ennemis actifs
    int spawnTimer;               // Timer pour le spawn
    float windowWidth;            // Largeur de la fenêtre
} EnemyManager;

// Structure pour stocker les positions d'explosions
typedef struct {
    float x;
    float y;
    bool valid;
} ExplosionPosition;

// Fonctions de gestion des ennemis
EnemyManager* enemy_manager_create(float windowWidth);
void enemy_manager_destroy(EnemyManager* manager);
void enemy_manager_update(EnemyManager* manager, float windowHeight);
void enemy_manager_draw(EnemyManager* manager, sfRenderWindow* window);
void enemy_manager_spawn(EnemyManager* manager);
void enemy_manager_spawn_with_health(EnemyManager* manager, int health);
void enemy_manager_spawn_based_on_score(EnemyManager* manager, int score);
int enemy_manager_check_collisions(EnemyManager* manager, BulletManager* bullets, ExplosionPosition* explosions, int maxExplosions);
bool enemy_manager_check_player_collision(EnemyManager* manager, float playerX, float playerY, float playerSize);
void enemy_manager_increase_difficulty(EnemyManager* manager, int score);
void enemy_manager_clear_all(EnemyManager* manager);

#endif // ENEMY_H
