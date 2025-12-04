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
    }
}

/*
 * Fait apparaître le boss
 */
void boss_spawn(Boss* boss, float windowWidth, BossType bossType)
{
    if (!boss || boss->active) return;

    boss->bossType = bossType;
    boss->x = windowWidth / 2 - BOSS_WIDTH / 2;
    boss->y = -BOSS_HEIGHT;
    boss->health = boss->maxHealth;
    boss->active = true;
    boss->defeated = false;
    boss->velocityX = BOSS_SPEED;
    
    // Pattern initial selon le type de boss
    if (bossType == BOSS_TYPE_PAIN) {
        boss->currentPattern = PATTERN_SHINRA_TENSEI;  // Pain commence avec Shinra Tensei
    } else if (bossType == BOSS_TYPE_ADMIRALS) {
        boss->currentPattern = PATTERN_LIGHT_BEAM;  // Kizaru commence avec Light Beam
        boss->currentPhase = PHASE_KIZARU;
        boss->phaseHealth[0] = boss->maxHealth / 3;  // 1/3 de santé par phase
        boss->phaseHealth[1] = boss->maxHealth / 3;
        boss->phaseHealth[2] = boss->maxHealth / 3;
        boss->phaseTransition = false;
        boss->transitionTimer = 0;
        boss->transitionOldTexture = NULL;
        boss->transitionNewTexture = NULL;
    } else {
        boss->currentPattern = PATTERN_STRAIGHT;  // Cell commence normalement
    }
    
    boss->patternTimer = 0;
    boss->attackCooldown = 60;
    boss->spiralAngle = 0;
    boss->hurtTimer = 0;
    boss->isCharging = false;
    boss->chargeTimer = 0;
    boss->orbAngle = 0;
    
    // Charger les textures selon le type de boss
    if (boss->texture) sfTexture_destroy(boss->texture);
    if (boss->hurtTexture) sfTexture_destroy(boss->hurtTexture);
    
    if (bossType == BOSS_TYPE_PAIN) {
        boss->texture = sfTexture_createFromFile("assets/icons/boss_pain.png", NULL);
        boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_pain_hurt.png", NULL);
    } else if (bossType == BOSS_TYPE_ADMIRALS) {
        boss->texture = sfTexture_createFromFile("assets/icons/boss_kizaru.png", NULL);
        boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_admirals_hurt.png", NULL);
    } else {
        // Cell par défaut
        boss->texture = sfTexture_createFromFile("assets/icons/boss.png", NULL);
        boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_hurt.png", NULL);
    }
    
    if (boss->texture) {
        sfSprite_setTexture(boss->sprite, boss->texture, sfTrue);
    }
    
    // Adapter la couleur des projectiles selon le boss
    sfColor bulletColor;
    if (bossType == BOSS_TYPE_PAIN) {
        bulletColor = (sfColor){255, 100, 50, 255};  // Orange (chakra de Pain)
    } else if (bossType == BOSS_TYPE_ADMIRALS) {
        bulletColor = (sfColor){255, 255, 0, 255};  // Jaune (lumière de Kizaru)
    } else {
        bulletColor = (sfColor){100, 255, 100, 255};  // Vert (Cell)
    }
    
    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
        sfCircleShape_setFillColor(boss->bullets[i].shape, bulletColor);
    }

}

/*
 * Tir du boss selon le pattern actuel
 */
void boss_shoot(Boss* boss, float windowWidth, float windowHeight)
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

        case PATTERN_SHINRA_TENSEI:
            // Shinra Tensei - Explosion radiale (8 directions)
            for (int angle_deg = 0; angle_deg < 360; angle_deg += 45) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float angle = angle_deg * M_PI / 180.0f;
                        boss->bullets[i].x = centerX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = cos(angle) * (BOSS_BULLET_SPEED + 1.0f);
                        boss->bullets[i].velocityY = sin(angle) * (BOSS_BULLET_SPEED + 1.0f);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;

        case PATTERN_BANSHO_TENIN:
            // Bansho Tenin - Convergence depuis les bords vers le centre
            for (int j = 0; j < 6; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float spawnX, spawnY, targetAngle;
                        
                        // Spawn depuis différents points du bord
                        if (j < 3) {
                            spawnX = (j * windowWidth / 3) + windowWidth / 6;
                            spawnY = 0;
                        } else {
                            spawnX = ((j - 3) * windowWidth / 3) + windowWidth / 6;
                            spawnY = windowHeight;
                        }
                        
                        // Calculer l'angle vers le centre
                        targetAngle = atan2(windowHeight / 2 - spawnY, windowWidth / 2 - spawnX);
                        
                        boss->bullets[i].x = spawnX;
                        boss->bullets[i].y = spawnY;
                        boss->bullets[i].velocityX = cos(targetAngle) * BOSS_BULLET_SPEED;
                        boss->bullets[i].velocityY = sin(targetAngle) * BOSS_BULLET_SPEED;
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;

        case PATTERN_MISSILE_RAIN:
            // Pluie de missiles - Projectiles tombant depuis le haut avec trajectoires variées
            for (int j = 0; j < 5; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float spawnX = (rand() % (int)windowWidth);
                        boss->bullets[i].x = spawnX;
                        boss->bullets[i].y = 0;
                        boss->bullets[i].velocityX = (rand() % 3 - 1) * 1.5f;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED + (rand() % 2);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        // === ATTAQUES DE KIZARU (Lumière) ===
        case PATTERN_LIGHT_BEAM:
            // Rayon de lumière vertical depuis le boss
            for (int j = 0; j < 3; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        boss->bullets[i].x = centerX + (j - 1) * 15;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = 0;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED + 3.0f;  // Très rapide
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        case PATTERN_LIGHT_SPEED:
            // Téléportation rapide + tir
            // Tir en 5 directions depuis la position actuelle
            for (int angle_deg = -60; angle_deg <= 60; angle_deg += 30) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float angle = (90 + angle_deg) * M_PI / 180.0f;
                        boss->bullets[i].x = centerX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = cos(angle) * (BOSS_BULLET_SPEED + 1.0f);
                        boss->bullets[i].velocityY = sin(angle) * (BOSS_BULLET_SPEED + 1.0f);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        case PATTERN_YASAKANI:
            // Yasakani no Magatama - Multiples projectiles lumineux
            for (int j = 0; j < 8; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float offsetX = (j - 4) * 10;
                        boss->bullets[i].x = centerX + offsetX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = offsetX * 0.1f;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED + 1.5f;
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        // === ATTAQUES D'AOKIJI (Glace) ===
        case PATTERN_ICE_AGE:
            // Vague de glace montante depuis le bas
            for (int j = 0; j < 7; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        boss->bullets[i].x = (j * windowWidth / 7) + windowWidth / 14;
                        boss->bullets[i].y = windowHeight;
                        boss->bullets[i].velocityX = 0;
                        boss->bullets[i].velocityY = -(BOSS_BULLET_SPEED + 1.0f);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        case PATTERN_ICE_SABER:
            // Lames de glace en X
            for (int dir = -1; dir <= 1; dir += 2) {
                for (int j = 0; j < 4; j++) {
                    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                        if (!boss->bullets[i].active) {
                            boss->bullets[i].x = centerX;
                            boss->bullets[i].y = centerY;
                            boss->bullets[i].velocityX = dir * BOSS_BULLET_SPEED * 0.7f;
                            boss->bullets[i].velocityY = BOSS_BULLET_SPEED;
                            boss->bullets[i].active = true;
                            break;
                        }
                    }
                }
            }
            break;
            
        case PATTERN_ICE_TIME:
            // Gel progressif - projectiles lents mais nombreux
            for (int j = 0; j < 10; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float angle = (rand() % 120 + 30) * M_PI / 180.0f;
                        boss->bullets[i].x = centerX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = cos(angle) * BOSS_BULLET_SPEED * 0.8f;
                        boss->bullets[i].velocityY = sin(angle) * BOSS_BULLET_SPEED * 0.8f;
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        // === ATTAQUES D'AKAINU (Lave) ===
        case PATTERN_METEOR_VOLCANO:
            // Pluie de météores de lave
            for (int j = 0; j < 8; j++) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float spawnX = (rand() % (int)windowWidth);
                        boss->bullets[i].x = spawnX;
                        boss->bullets[i].y = 0;
                        boss->bullets[i].velocityX = (rand() % 5 - 2) * 1.0f;
                        boss->bullets[i].velocityY = BOSS_BULLET_SPEED + (rand() % 3);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
            break;
            
        case PATTERN_LAVA_FIST:
            // Poings de lave en croix
            for (int angle_deg = 0; angle_deg < 360; angle_deg += 90) {
                for (int j = 0; j < 3; j++) {
                    for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                        if (!boss->bullets[i].active) {
                            float angle = angle_deg * M_PI / 180.0f;
                            boss->bullets[i].x = centerX;
                            boss->bullets[i].y = centerY;
                            boss->bullets[i].velocityX = cos(angle) * (BOSS_BULLET_SPEED + 1.0f);
                            boss->bullets[i].velocityY = sin(angle) * (BOSS_BULLET_SPEED + 1.0f);
                            boss->bullets[i].active = true;
                            break;
                        }
                    }
                }
            }
            break;
            
        case PATTERN_RYUSEI_KAZAN:
            // Explosion centrale de lave
            for (int angle_deg = 0; angle_deg < 360; angle_deg += 20) {
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float angle = angle_deg * M_PI / 180.0f;
                        boss->bullets[i].x = centerX;
                        boss->bullets[i].y = centerY;
                        boss->bullets[i].velocityX = cos(angle) * (BOSS_BULLET_SPEED + 2.5f);
                        boss->bullets[i].velocityY = sin(angle) * (BOSS_BULLET_SPEED + 2.5f);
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

    // Gestion des transitions de phases (Amiraux uniquement)
    if (boss->bossType == BOSS_TYPE_ADMIRALS && boss->phaseTransition) {
        boss->transitionTimer++;
        
        // Charger les sprites de transition une seule fois au début
        if (boss->transitionTimer == 1) {
            if (boss->currentPhase == PHASE_KIZARU) {
                // Transition Kizaru -> Aokiji
                boss->transitionOldTexture = sfTexture_createFromFile("assets/icons/boss_kizaru.png", NULL);
                boss->transitionNewTexture = sfTexture_createFromFile("assets/icons/boss_aokiji.png", NULL);
            } else if (boss->currentPhase == PHASE_AOKIJI) {
                // Transition Aokiji -> Akainu
                boss->transitionOldTexture = sfTexture_createFromFile("assets/icons/boss_aokiji.png", NULL);
                boss->transitionNewTexture = sfTexture_createFromFile("assets/icons/boss_akainu.png", NULL);
            }
        }
        
        // Animation de transition : alterner entre ancien et nouveau sprite
        // Clignotement plus rapide : toutes les 8 frames au lieu de 10
        if (boss->transitionTimer % 16 < 8) {
            if (boss->transitionOldTexture) {
                sfSprite_setTexture(boss->sprite, boss->transitionOldTexture, sfTrue);
            }
        } else {
            if (boss->transitionNewTexture) {
                sfSprite_setTexture(boss->sprite, boss->transitionNewTexture, sfTrue);
            }
        }
        
        // Fin de la transition après 2 secondes
        if (boss->transitionTimer >= 120) {
            boss->phaseTransition = false;
            boss->transitionTimer = 0;
            
            // Nettoyer les textures de transition
            if (boss->transitionOldTexture) {
                sfTexture_destroy(boss->transitionOldTexture);
                boss->transitionOldTexture = NULL;
            }
            if (boss->transitionNewTexture) {
                sfTexture_destroy(boss->transitionNewTexture);
                boss->transitionNewTexture = NULL;
            }
            
            // Changer de phase
            if (boss->currentPhase == PHASE_KIZARU) {
                boss->currentPhase = PHASE_AOKIJI;
                // Ne pas recharger la santé, on continue avec la barre actuelle
                if (boss->texture) sfTexture_destroy(boss->texture);
                if (boss->hurtTexture) sfTexture_destroy(boss->hurtTexture);
                boss->texture = sfTexture_createFromFile("assets/icons/boss_aokiji.png", NULL);
                boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_aokiji.png", NULL);
                sfSprite_setTexture(boss->sprite, boss->texture, sfTrue);
                boss->currentPattern = PATTERN_ICE_AGE;
                
                // Changer couleur des projectiles en bleu glace
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    sfCircleShape_setFillColor(boss->bullets[i].shape, (sfColor){100, 200, 255, 255});
                }
                
            } else if (boss->currentPhase == PHASE_AOKIJI) {
                boss->currentPhase = PHASE_AKAINU;
                // Ne pas recharger la santé, on continue avec la barre actuelle
                if (boss->texture) sfTexture_destroy(boss->texture);
                if (boss->hurtTexture) sfTexture_destroy(boss->hurtTexture);
                boss->texture = sfTexture_createFromFile("assets/icons/boss_akainu.png", NULL);
                boss->hurtTexture = sfTexture_createFromFile("assets/icons/boss_akainu.png", NULL);
                sfSprite_setTexture(boss->sprite, boss->texture, sfTrue);
                boss->currentPattern = PATTERN_METEOR_VOLCANO;
                
                // Changer couleur des projectiles en rouge lave
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    sfCircleShape_setFillColor(boss->bullets[i].shape, (sfColor){255, 69, 0, 255});
                }
            }
        }
        
        sfVector2f pos = {boss->x, boss->y};
        sfSprite_setPosition(boss->sprite, pos);
        return;
    }

    // Gestion de l'animation de charge (Pain uniquement)
    if (boss->isCharging) {
        boss->chargeTimer++;
        boss->orbAngle += 0.1f;  // Rotation des orbes
        
        // Se déplacer vers le centre de l'écran pendant la première seconde
        float targetX = windowWidth / 2 - BOSS_WIDTH / 2;
        float targetY = windowHeight / 3;
        
        if (boss->chargeTimer < 60) {  // Première seconde : déplacement
            float moveSpeed = 2.0f;
            if (fabs(boss->x - targetX) > moveSpeed) {
                boss->x += (boss->x < targetX) ? moveSpeed : -moveSpeed;
            }
            if (fabs(boss->y - targetY) > moveSpeed) {
                boss->y += (boss->y < targetY) ? moveSpeed : -moveSpeed;
            }
        }
        
        // Calculer les positions des orbes tournants
        float centerX = boss->x + BOSS_WIDTH / 2;
        float centerY = boss->y + BOSS_HEIGHT / 2;
        float radius = 40.0f;
        
        for (int i = 0; i < 8; i++) {
            float angle = boss->orbAngle + (i * M_PI / 4);
            boss->chargeOrbs[i][0] = centerX + cos(angle) * radius;
            boss->chargeOrbs[i][1] = centerY + sin(angle) * radius;
        }
        
        // Après 2 secondes, libérer l'attaque
        if (boss->chargeTimer >= 120) {  // 2 secondes
            boss->isCharging = false;
            boss->chargeTimer = 0;
            
            // Projeter tous les orbes dans toutes les directions depuis le centre
            float centerBossX = boss->x + BOSS_WIDTH / 2;
            float centerBossY = boss->y + BOSS_HEIGHT / 2;
            
            for (int angle_deg = 0; angle_deg < 360; angle_deg += 30) {  // 12 directions
                for (int i = 0; i < MAX_BOSS_BULLETS; i++) {
                    if (!boss->bullets[i].active) {
                        float angle = angle_deg * M_PI / 180.0f;
                        boss->bullets[i].x = centerBossX;
                        boss->bullets[i].y = centerBossY;
                        boss->bullets[i].velocityX = cos(angle) * (BOSS_BULLET_SPEED + 2.0f);
                        boss->bullets[i].velocityY = sin(angle) * (BOSS_BULLET_SPEED + 2.0f);
                        boss->bullets[i].active = true;
                        break;
                    }
                }
            }
        }
        
        // Mettre à jour la position du sprite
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
        
        // Patterns différents selon le type de boss
        if (boss->bossType == BOSS_TYPE_PAIN) {
            // Pain utilise ses techniques: Shinra Tensei, Bansho Tenin, Missile Rain
            int painPatterns[] = {PATTERN_SHINRA_TENSEI, PATTERN_BANSHO_TENIN, PATTERN_MISSILE_RAIN};
            boss->currentPattern = painPatterns[rand() % 3];
            const char* patternNames[] = {"SHINRA TENSEI", "BANSHO TENIN", "MISSILE RAIN"};
        } else if (boss->bossType == BOSS_TYPE_ADMIRALS) {
            // Patterns selon la phase de l'Amiral
            if (boss->currentPhase == PHASE_KIZARU) {
                int kizaruPatterns[] = {PATTERN_LIGHT_BEAM, PATTERN_LIGHT_SPEED, PATTERN_YASAKANI};
                boss->currentPattern = kizaruPatterns[rand() % 3];
                const char* patternNames[] = {"LIGHT BEAM", "LIGHT SPEED", "YASAKANI MAGATAMA"};
            } else if (boss->currentPhase == PHASE_AOKIJI) {
                int aokijiPatterns[] = {PATTERN_ICE_AGE, PATTERN_ICE_SABER, PATTERN_ICE_TIME};
                boss->currentPattern = aokijiPatterns[rand() % 3];
                const char* patternNames[] = {"ICE AGE", "ICE SABER", "ICE TIME"};
            } else if (boss->currentPhase == PHASE_AKAINU) {
                int akainuPatterns[] = {PATTERN_METEOR_VOLCANO, PATTERN_LAVA_FIST, PATTERN_RYUSEI_KAZAN};
                boss->currentPattern = akainuPatterns[rand() % 3];
                const char* patternNames[] = {"METEOR VOLCANO", "LAVA FIST", "RYUSEI KAZAN"};
            }
        } else {
            // Cell utilise les patterns classiques
            boss->currentPattern = (boss->currentPattern + 1) % 4;
            const char* patternNames[] = {"DROIT", "TRIPLE", "SPIRALE", "VAGUE"};
        }
    }

    // Attaquer
    boss->attackCooldown--;
    if (boss->attackCooldown <= 0) {
        // Pain a 30% de chance de déclencher l'animation de charge avant Shinra Tensei
        if (boss->bossType == BOSS_TYPE_PAIN && 
            boss->currentPattern == PATTERN_SHINRA_TENSEI && 
            (rand() % 100) < 30) {
            boss->isCharging = true;
            boss->chargeTimer = 0;
            boss->orbAngle = 0;
            boss->attackCooldown = 300;  // Cooldown après la charge complète
        } else {
            boss_shoot(boss, windowWidth, windowHeight);
            
            // Cooldown différent selon le pattern
            switch (boss->currentPattern) {
                case PATTERN_STRAIGHT: boss->attackCooldown = 50; break;  // 0.83s
                case PATTERN_TRIPLE: boss->attackCooldown = 90; break;    // 1.5s
                case PATTERN_SPIRAL: boss->attackCooldown = 10; break;    // 0.17s (moins rapide)
                case PATTERN_WAVE: boss->attackCooldown = 120; break;     // 2s
                case PATTERN_SHINRA_TENSEI: boss->attackCooldown = 180; break;  // 3s
                case PATTERN_BANSHO_TENIN: boss->attackCooldown = 150; break;   // 2.5s
                case PATTERN_MISSILE_RAIN: boss->attackCooldown = 100; break;   // 1.67s
                // Attaques Kizaru
                case PATTERN_LIGHT_BEAM: boss->attackCooldown = 60; break;      // 1s
                case PATTERN_LIGHT_SPEED: boss->attackCooldown = 100; break;    // 1.67s
                case PATTERN_YASAKANI: boss->attackCooldown = 120; break;       // 2s
                // Attaques Aokiji
                case PATTERN_ICE_AGE: boss->attackCooldown = 140; break;        // 2.33s
                case PATTERN_ICE_SABER: boss->attackCooldown = 90; break;       // 1.5s
                case PATTERN_ICE_TIME: boss->attackCooldown = 80; break;        // 1.33s
                // Attaques Akainu
                case PATTERN_METEOR_VOLCANO: boss->attackCooldown = 110; break; // 1.83s
                case PATTERN_LAVA_FIST: boss->attackCooldown = 100; break;      // 1.67s
                case PATTERN_RYUSEI_KAZAN: boss->attackCooldown = 150; break;   // 2.5s
            }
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

    // Gestion des transitions de phase pour les Amiraux (basé sur les seuils de santé)
    if (boss->bossType == BOSS_TYPE_ADMIRALS && !boss->phaseTransition) {
        int maxHealth = boss->phaseHealth[0] + boss->phaseHealth[1] + boss->phaseHealth[2];
        int threshold1 = boss->phaseHealth[1] + boss->phaseHealth[2];  // 2/3 de la vie totale
        int threshold2 = boss->phaseHealth[2];  // 1/3 de la vie totale
        
        // Transition Kizaru -> Aokiji quand on passe sous le seuil 2/3
        if (boss->currentPhase == PHASE_KIZARU && boss->health <= threshold1) {
            boss->phaseTransition = true;
            boss->transitionTimer = 0;
            return;
        }
        
        // Transition Aokiji -> Akainu quand on passe sous le seuil 1/3
        if (boss->currentPhase == PHASE_AOKIJI && boss->health <= threshold2) {
            boss->phaseTransition = true;
            boss->transitionTimer = 0;
            return;
        }
    }

    // Vérifier si vaincu
    if (boss->health <= 0 && !boss->defeated) {
        boss->defeated = true;
        boss->active = false;
        
        if (boss->bossType == BOSS_TYPE_ADMIRALS) {
        } else {
        }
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

    // Dessiner les orbes de charge si Pain est en train de charger
    if (boss->isCharging && boss->bossType == BOSS_TYPE_PAIN) {
        sfCircleShape* orb = sfCircleShape_create();
        sfCircleShape_setRadius(orb, 6.0f);
        sfCircleShape_setOrigin(orb, (sfVector2f){6.0f, 6.0f});
        
        // Couleur violette avec effet de pulsation
        float pulse = 0.5f + 0.5f * sin(boss->chargeTimer * 0.2f);
        sfColor orbColor = {150 + (int)(105 * pulse), 50, 200, 255};
        sfCircleShape_setFillColor(orb, orbColor);
        
        // Dessiner les 8 orbes
        for (int i = 0; i < 8; i++) {
            sfVector2f pos = {boss->chargeOrbs[i][0], boss->chargeOrbs[i][1]};
            sfCircleShape_setPosition(orb, pos);
            sfRenderWindow_drawCircleShape(window, orb, NULL);
        }
        
        sfCircleShape_destroy(orb);
    }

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
