/*
 * enemy.c
 * Implémentation des ennemis
 */

#include "entities/enemy.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

/*
 * Crée le gestionnaire d'ennemis
 */
EnemyManager* enemy_manager_create(float windowWidth)
{
    EnemyManager* manager = (EnemyManager*)malloc(sizeof(EnemyManager));
    if (!manager) {
        printf("Erreur : Impossible d'allouer la mémoire pour le gestionnaire d'ennemis\n");
        return NULL;
    }

    manager->count = 0;
    manager->spawnTimer = 0;
    manager->windowWidth = windowWidth;

    // Initialiser le générateur de nombres aléatoires
    srand((unsigned int)time(NULL));

    // Initialiser tous les ennemis
    for (int i = 0; i < MAX_ENEMIES; i++) {
        manager->enemies[i].shape = sfCircleShape_create();
        
        // Définir la taille de l'ennemi
        sfCircleShape_setRadius(manager->enemies[i].shape, ENEMY_SIZE / 2);
        
        // Couleur rouge pour les ennemis
        sfColor enemyColor = {255, 50, 50, 255};
        sfCircleShape_setFillColor(manager->enemies[i].shape, enemyColor);
        
        // Contour blanc
        sfCircleShape_setOutlineThickness(manager->enemies[i].shape, 2.0f);
        sfCircleShape_setOutlineColor(manager->enemies[i].shape, sfWhite);
        
        manager->enemies[i].active = false;
        manager->enemies[i].speed = ENEMY_SPEED;
        manager->enemies[i].health = 1;
        manager->enemies[i].maxHealth = 1;
    }

    printf("Gestionnaire d'ennemis créé (max: %d)\n", MAX_ENEMIES);
    return manager;
}

/*
 * Détruit le gestionnaire d'ennemis
 */
void enemy_manager_destroy(EnemyManager* manager)
{
    if (manager) {
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (manager->enemies[i].shape) {
                sfCircleShape_destroy(manager->enemies[i].shape);
            }
        }
        free(manager);
        printf("Gestionnaire d'ennemis détruit\n");
    }
}

/*
 * Fait apparaître un nouvel ennemi avec HP spécifiques
 */
void enemy_manager_spawn_with_health(EnemyManager* manager, int health)
{
    if (!manager) return;

    // Chercher un ennemi inactif
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!manager->enemies[i].active) {
            // Activer l'ennemi
            manager->enemies[i].active = true;
            manager->enemies[i].health = health;
            manager->enemies[i].maxHealth = health;
            
            // Position aléatoire en X, en haut de l'écran (Y = -ENEMY_SIZE)
            manager->enemies[i].x = (float)(rand() % (int)(manager->windowWidth - ENEMY_SIZE));
            manager->enemies[i].y = -ENEMY_SIZE;
            
            // Couleur selon les HP
            sfColor enemyColor;
            if (health == 1) {
                enemyColor = (sfColor){255, 50, 50, 255};  // Rouge
            } else if (health == 2) {
                enemyColor = (sfColor){255, 200, 50, 255};  // Jaune/Orange
            } else {
                enemyColor = (sfColor){255, 100, 255, 255};  // Rose/Magenta
            }
            sfCircleShape_setFillColor(manager->enemies[i].shape, enemyColor);
            
            // Positionner graphiquement
            sfVector2f position = {
                manager->enemies[i].x,
                manager->enemies[i].y
            };
            sfCircleShape_setPosition(manager->enemies[i].shape, position);
            
            manager->count++;
            return;
        }
    }
}

/*
 * Fait apparaître un nouvel ennemi (1 HP par défaut)
 */
void enemy_manager_spawn(EnemyManager* manager)
{
    enemy_manager_spawn_with_health(manager, 1);
}

/*
 * Fait apparaître un ennemi selon le score (difficulté progressive)
 */
void enemy_manager_spawn_based_on_score(EnemyManager* manager, int score)
{
    if (!manager) return;
    
    int health = 1;
    int random = rand() % 100;
    
    // À partir de 20 points : 30% d'ennemis à 2 HP
    if (score >= 20 && random < 30) {
        health = 2;
    }
    
    // À partir de 50 points : 20% d'ennemis à 3 HP
    if (score >= 50 && random < 20) {
        health = 3;
    }
    
    // À partir de 80 points : 50% d'ennemis à 2 HP, 30% à 3 HP
    if (score >= 80) {
        if (random < 30) {
            health = 3;
        } else if (random < 80) {
            health = 2;
        }
    }
    
    enemy_manager_spawn_with_health(manager, health);
}

/*
 * Met à jour tous les ennemis actifs
 */
void enemy_manager_update(EnemyManager* manager, float windowHeight)
{
    if (!manager) return;

    // Mettre à jour chaque ennemi
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (manager->enemies[i].active) {
            // Déplacer l'ennemi vers le bas
            manager->enemies[i].y += manager->enemies[i].speed;
            
            // Désactiver si l'ennemi sort de l'écran (en bas)
            if (manager->enemies[i].y > windowHeight) {
                manager->enemies[i].active = false;
                manager->count--;
            } else {
                // Mettre à jour la position graphique
                sfVector2f position = {
                    manager->enemies[i].x,
                    manager->enemies[i].y
                };
                sfCircleShape_setPosition(manager->enemies[i].shape, position);
            }
        }
    }
}

/*
 * Dessine tous les ennemis actifs
 */
void enemy_manager_draw(EnemyManager* manager, sfRenderWindow* window)
{
    if (!manager || !window) return;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (manager->enemies[i].active) {
            sfRenderWindow_drawCircleShape(window, manager->enemies[i].shape, NULL);
        }
    }
}

/*
 * Vérifie les collisions entre les ennemis et les projectiles
 * Retourne le nombre d'ennemis détruits et remplit le tableau d'explosions
 */
int enemy_manager_check_collisions(EnemyManager* manager, BulletManager* bullets, ExplosionPosition* explosions, int maxExplosions)
{
    if (!manager || !bullets) return 0;

    int enemiesDestroyed = 0;
    int explosionIndex = 0;

    // Pour chaque ennemi actif
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!manager->enemies[i].active) continue;

        // Pour chaque projectile actif
        for (int j = 0; j < MAX_BULLETS; j++) {
            if (!bullets->bullets[j].active) continue;

            // Calculer la distance entre l'ennemi et le projectile
            float dx = (manager->enemies[i].x + ENEMY_SIZE / 2) - 
                       (bullets->bullets[j].x + BULLET_WIDTH / 2);
            float dy = (manager->enemies[i].y + ENEMY_SIZE / 2) - 
                       (bullets->bullets[j].y + BULLET_HEIGHT / 2);
            float distance = sqrt(dx * dx + dy * dy);

            // Collision détectée si la distance est inférieure à la somme des rayons
            if (distance < (ENEMY_SIZE / 2 + BULLET_WIDTH / 2)) {
                // Réduire les HP de l'ennemi
                manager->enemies[i].health--;
                
                // Détruire le projectile
                bullets->bullets[j].active = false;
                bullets->count--;
                
                // Si l'ennemi n'a plus de HP, le détruire
                if (manager->enemies[i].health <= 0) {
                    // Enregistrer la position de l'explosion
                    if (explosions && explosionIndex < maxExplosions) {
                        explosions[explosionIndex].x = manager->enemies[i].x + ENEMY_SIZE / 2;
                        explosions[explosionIndex].y = manager->enemies[i].y + ENEMY_SIZE / 2;
                        explosions[explosionIndex].valid = true;
                        explosionIndex++;
                    }

                    // Détruire l'ennemi
                    manager->enemies[i].active = false;
                    manager->count--;
                    
                    enemiesDestroyed++;
                }
                
                break;  // Passer à l'ennemi suivant
            }
        }
    }

    return enemiesDestroyed;
}

/*
 * Vérifie les collisions entre les ennemis et le joueur
 * Retourne true si une collision est détectée
 */
bool enemy_manager_check_player_collision(EnemyManager* manager, float playerX, float playerY, float playerSize)
{
    if (!manager) return false;

    // Pour chaque ennemi actif
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!manager->enemies[i].active) continue;

        // Calculer la distance entre l'ennemi et le joueur
        float dx = (manager->enemies[i].x + ENEMY_SIZE / 2) - (playerX + playerSize / 2);
        float dy = (manager->enemies[i].y + ENEMY_SIZE / 2) - (playerY + playerSize / 2);
        float distance = sqrt(dx * dx + dy * dy);

        // Collision détectée
        if (distance < (ENEMY_SIZE / 2 + playerSize / 2)) {
            // Détruire l'ennemi
            manager->enemies[i].active = false;
            manager->count--;
            return true;
        }
    }

    return false;
}

/*
 * Augmente la difficulté en fonction du score
 */
void enemy_manager_increase_difficulty(EnemyManager* manager, int score)
{
    if (!manager) return;

    // Augmenter la vitesse des ennemis tous les 10 points
    for (int i = 0; i < MAX_ENEMIES; i++) {
        manager->enemies[i].speed = ENEMY_SPEED + (score / 10) * 0.3f;
    }
    
    // Réduire le délai de spawn selon le score (difficulté progressive rapide)
    int newDelay = SPAWN_DELAY;
    
    if (score >= 10) newDelay = 50;      // -10 frames
    if (score >= 20) newDelay = 40;      // -20 frames  
    if (score >= 35) newDelay = 30;      // -30 frames
    if (score >= 50) newDelay = 25;      // -35 frames
    if (score >= 70) newDelay = 20;      // -40 frames
    if (score >= 100) newDelay = 15;     // -45 frames (très difficile)
    
    // Faire spawner un ennemi si le timer est écoulé
    manager->spawnTimer++;
    if (manager->spawnTimer >= newDelay) {
        enemy_manager_spawn_based_on_score(manager, score);
        manager->spawnTimer = 0;
    }
}

/*
 * Nettoie tous les ennemis présents
 */
void enemy_manager_clear_all(EnemyManager* manager)
{
    if (!manager) return;
    
    for (int i = 0; i < MAX_ENEMIES; i++) {
        manager->enemies[i].active = false;
    }
    manager->count = 0;
}
