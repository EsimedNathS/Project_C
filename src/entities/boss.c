/*
 * boss.c
 * Implémentation du boss
 */

#include "entities/boss.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * Crée le boss
 */
Boss* boss_create(float windowWidth)
{
    Boss* boss = (Boss*)malloc(sizeof(Boss));
    if (!boss) {
        printf("Erreur : Impossible d'allouer la mémoire pour le boss\n");
        return NULL;
    }

    // Charger les textures
    boss->texture = sfTexture_createFromFile("assets/icons/boss.png", NULL);
    boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_hurt.png", NULL);
    
    if (!boss->texture) {
        printf("Avertissement : Impossible de charger la texture du boss\n");
    }

    // Créer le sprite
    boss->sprite = sfSprite_create();
    if (boss->texture) {
        sfSprite_setTexture(boss->sprite, boss->texture, sfTrue);
    }

    // Initialisation
    boss->x = windowWidth / 2 - BOSS_WIDTH / 2;
    boss->y = -BOSS_HEIGHT;
    boss->velocityX = BOSS_SPEED;
    boss->health = BOSS_MAX_HEALTH;
    boss->maxHealth = BOSS_MAX_HEALTH;
    boss->active = false;
    boss->defeated = false;
    boss->attackCooldown = 0;
    boss->patternTimer = 0;
    boss->currentPattern = PATTERN_STRAIGHT;
    boss->spiralAngle = 0;
    boss->hurtTimer = 0;

    // Initialiser les projectiles
    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
        boss->bullets[i].active = false;
        boss->bullets[i].shape = sfCircleShape_create();
        sfCircleShape_setRadius(boss->bullets[i].shape, BOSS_BULLET_SIZE / 2);
        sfColor bulletColor = {100, 255, 100, 255};  // Vert (Cell)
        sfCircleShape_setFillColor(boss->bullets[i].shape, bulletColor);
    }

    printf("Boss créé\n");
    return boss;
}

/*
 * Détruit le boss
 */
void boss_destroy(Boss* boss)
{
    if (boss) {
        for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
            if (boss->bullets[i].shape) {
                sfCircleShape_destroy(boss->bullets[i].shape);
            }
        }
        if (boss->sprite) sfSprite_destroy(boss->sprite);
        if (boss->texture) sfTexture_destroy(boss->texture);
        if (boss->hurtTexture) sfTexture_destroy(boss->hurtTexture);
        free(boss);
        printf("Boss détruit\n");
    }
}

/*
 * Fait apparaître le boss
 */
void boss_spawn(Boss* boss, float windowWidth)
{
    if (!boss || boss->active) return;

    boss->x = windowWidth / 2 - BOSS_WIDTH / 2;
    boss->y = -BOSS_HEIGHT;
    boss->health = boss->maxHealth;
    boss->active = true;
    boss->defeated = false;
    boss->velocityX = BOSS_SPEED;
    boss->currentPattern = PATTERN_STRAIGHT;
    boss->patternTimer = 0;
    boss->spiralAngle = 0;
    
    printf("🔥 BOSS APPARAÎT ! 🔥\n");
}

/*
 * Tir du boss selon le pattern actuel
 */
void boss_shoot(Boss* boss)
{
    if (!boss || !boss->active) return;

    float centerX = boss->x + BOSS_WIDTH / 2;
    float centerY = boss->y + BOSS_HEIGHT;

    switch (boss->currentPattern) {
        case PATTERN_STRAIGHT:
            // Tir droit vers le bas
            for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                if (!boss->bullets[i].active) {
                    boss->bullets[i].x = centerX;
                    boss->bullets[i].y = centerY;
                    boss->bullets[i].velocityX = 0;
                    boss->bullets[i].velocityY = BOSS_BULLET_SPEED;
                    boss->bullets[i].active = true;
                    break;
                }
            }
            break;

        case PATTERN_TRIPLE:
            // 3 tirs en éventail
            for (int j = -1; j <= 1; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        boss->bullets[i].x = centerX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = j * 2.0f;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED;
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;

        case PATTERN_SPIRAL:
            // Tir en spirale
            for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                if (!boss->bullets[i].active) {
                    float angle = boss->spiralAngle;
                    boss->bullets[i].x = centerX;
                    boss->bullets[i].y = centerY;
                    boss->bullets[i].velocityX = cos(angle) * BOSS_BULLET_SPEED;
                    boss->bullets[i].velocityY = sin(angle) * BOSS_BULLET_SPEED;
                    boss->bullets[i].active = true;
                    boss->spiralAngle += M_PI / 8;  // 22.5 degrés
                    break;
                }
            }
            break;

        case PATTERN_WAVE:
            // Vague de 5 projectiles
            for (int j = -2; j <= 2; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        boss->bullets[i].x = centerX + j * 20;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = 0;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED;
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
    }
}

/*
 * Met à jour le boss
 */
void boss_update(Boss* boss, float windowWidth, float windowHeight)
{
    if (!boss || !boss->active) return;

    // Animation d'entrée
    if (boss->y < 50) {
        boss->y += 1.5f;
        sfVector2f pos = {boss->x, boss->y};
        sfSprite_setPosition(boss->sprite, pos);
        return;
    }

    // Mouvement horizontal
    boss->x += boss->velocityX;
    
    // Rebondir sur les bords
    if (boss->x <= 0 || boss->x + BOSS_WIDTH >= windowWidth) {
        boss->velocityX = -boss->velocityX;
    }

    // Timer de dégâts
    if (boss->hurtTimer > 0) {
        boss->hurtTimer--;
        if (boss->hurtTimer == 0 && boss->texture) {
            sfSprite_setTexture(boss->sprite, boss->texture, sfTrue);
        }
    }

    // Changer de pattern toutes les 5 secondes
    boss->patternTimer++;
    if (boss->patternTimer >= 300) {  // 5 secondes à 60 FPS
        boss->patternTimer = 0;
        boss->currentPattern = (boss->currentPattern + 1) % 4;
        
        const char* patternNames[] = {"DROIT", "TRIPLE", "SPIRALE", "VAGUE"};
        printf("🎯 Boss change de pattern : %s\n", patternNames[boss->currentPattern]);
    }

    // Attaquer
    boss->attackCooldown--;
    if (boss->attackCooldown <= 0) {
        boss_shoot(boss);
        
        // Cooldown différent selon le pattern
        switch (boss->currentPattern) {
            case PATTERN_STRAIGHT: boss->attackCooldown = 50; break;  // 0.83s
            case PATTERN_TRIPLE: boss->attackCooldown = 90; break;    // 1.5s
            case PATTERN_SPIRAL: boss->attackCooldown = 10; break;    // 0.17s (moins rapide)
            case PATTERN_WAVE: boss->attackCooldown = 120; break;     // 2s
        }
    }

    // Mettre à jour les projectiles
    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
        if (boss->bullets[i].active) {
            boss->bullets[i].x += boss->bullets[i].velocityX;
            boss->bullets[i].y += boss->bullets[i].velocityY;

            // Désactiver si hors écran
            if (boss->bullets[i].y > windowHeight + 10 ||
                boss->bullets[i].x < -10 || boss->bullets[i].x > windowWidth + 10) {
                boss->bullets[i].active = false;
            }

            // Mettre à jour la position graphique
            sfVector2f pos = {boss->bullets[i].x, boss->bullets[i].y};
            sfCircleShape_setPosition(boss->bullets[i].shape, pos);
        }
    }

    // Mettre à jour la position du sprite
    sfVector2f pos = {boss->x, boss->y};
    sfSprite_setPosition(boss->sprite, pos);

    // Vérifier si vaincu
    if (boss->health <= 0 && !boss->defeated) {
        boss->defeated = true;
        boss->active = false;
        printf("💥 BOSS VAINCU ! 💥\n");
    }
}

/*
 * Dessine le boss
 */
void boss_draw(Boss* boss, sfRenderWindow* window)
{
    if (!boss || !boss->active) return;

    // Dessiner le sprite du boss
    sfRenderWindow_drawSprite(window, boss->sprite, NULL);

    // Dessiner les projectiles
    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
        if (boss->bullets[i].active) {
            sfRenderWindow_drawCircleShape(window, boss->bullets[i].shape, NULL);
        }
    }

    // Dessiner la barre de vie
    boss_draw_health_bar(boss, window);
}

/*
 * Vérifie la collision avec les projectiles du boss
 */
bool boss_check_bullet_collision(Boss* boss, float x, float y, float size)
{
    if (!boss || !boss->active) return false;

    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
        if (boss->bullets[i].active) {
            float dx = boss->bullets[i].x - (x + size / 2);
            float dy = boss->bullets[i].y - (y + size / 2);
            float distance = sqrt(dx * dx + dy * dy);

            if (distance < BOSS_BULLET_SIZE / 2 + size / 2) {
                boss->bullets[i].active = false;
                return true;
            }
        }
    }
    return false;
}

/*
 * Vérifie si le boss est touché
 */
bool boss_check_hit(Boss* boss, float x, float y, float size)
{
    if (!boss || !boss->active || boss->y < 0) return false;

    // Collision rectangulaire simple
    if (x + size > boss->x && x < boss->x + BOSS_WIDTH &&
        y + size > boss->y && y < boss->y + BOSS_HEIGHT) {
        boss->health--;
        boss->hurtTimer = 10;  // Flash de dégâts pendant 10 frames
        
        // Changer de texture temporairement
        if (boss->hurtTexture) {
            sfSprite_setTexture(boss->sprite, boss->hurtTexture, sfTrue);
        }
        
        return true;
    }
    return false;
}

/*
 * Dessine la barre de vie du boss
 */
void boss_draw_health_bar(Boss* boss, sfRenderWindow* window)
{
    if (!boss || !boss->active) return;

    float barWidth = 400;
    float barHeight = 20;
    float barX = 200;
    float barY = 20;

    // Fond de la barre
    sfRectangleShape* bgBar = sfRectangleShape_create();
    sfVector2f bgSize = {barWidth, barHeight};
    sfRectangleShape_setSize(bgBar, bgSize);
    sfVector2f bgPos = {barX, barY};
    sfRectangleShape_setPosition(bgBar, bgPos);
    sfColor bgColor = {50, 50, 50, 255};
    sfRectangleShape_setFillColor(bgBar, bgColor);
    sfColor borderColor = {255, 200, 0, 255};
    sfRectangleShape_setOutlineColor(bgBar, borderColor);
    sfRectangleShape_setOutlineThickness(bgBar, 2);
    sfRenderWindow_drawRectangleShape(window, bgBar, NULL);
    sfRectangleShape_destroy(bgBar);

    // Barre de vie
    float healthRatio = (float)boss->health / boss->maxHealth;
    sfRectangleShape* healthBar = sfRectangleShape_create();
    sfVector2f healthSize = {barWidth * healthRatio, barHeight};
    sfRectangleShape_setSize(healthBar, healthSize);
    sfRectangleShape_setPosition(healthBar, bgPos);
    
    // Couleur selon la vie restante
    sfColor healthColor;
    if (healthRatio > 0.6f) {
        healthColor = (sfColor){100, 255, 100, 255};  // Vert
    } else if (healthRatio > 0.3f) {
        healthColor = (sfColor){255, 200, 50, 255};   // Orange
    } else {
        healthColor = (sfColor){255, 50, 50, 255};    // Rouge
    }
    sfRectangleShape_setFillColor(healthBar, healthColor);
    sfRenderWindow_drawRectangleShape(window, healthBar, NULL);
    sfRectangleShape_destroy(healthBar);
}
