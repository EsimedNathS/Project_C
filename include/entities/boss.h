/*
 * boss.h
 * Gestion du boss
 */

#ifndef BOSS_H
#define BOSS_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Constantes du boss
#define BOSS_WIDTH 80.0f
#define BOSS_HEIGHT 60.0f
#define BOSS_SPEED 3.0f
#define BOSS_MAX_HEALTH 150
#define BOSS_BULLET_SIZE 8.0f
#define BOSS_BULLET_SPEED 3.0f
#define MAX_BOSS_BULLETS 50

// Patterns d'attaque
typedef enum {
    PATTERN_STRAIGHT,    // Tir droit vers le bas
    PATTERN_TRIPLE,      // 3 tirs en éventail
    PATTERN_SPIRAL,      // Tir en spirale
    PATTERN_WAVE         // Vague de projectiles
} AttackPattern;

// Structure d'un projectile du boss
typedef struct {
    float x;
    float y;
    float velocityX;
    float velocityY;
    bool active;
    sfCircleShape* shape;
} BossBullet;

// Structure du boss
typedef struct {
    sfSprite* sprite;
    sfTexture* texture;
    sfTexture* hurtTexture;  // Texture quand touché
    float x;
    float y;
    float velocityX;
    int health;
    int maxHealth;
    bool active;
    bool defeated;
    
    // Attaques
    AttackPattern currentPattern;
    int attackCooldown;
    int patternTimer;
    float spiralAngle;
    
    // Projectiles
    BossBullet bullets[MAX_BOSS_BULLETS];
    
    // Animation de dégâts
    int hurtTimer;
} Boss;

// Fonctions du boss
Boss* boss_create(float windowWidth);
void boss_destroy(Boss* boss);
void boss_update(Boss* boss, float windowWidth, float windowHeight);
void boss_draw(Boss* boss, sfRenderWindow* window);
void boss_spawn(Boss* boss, float windowWidth);
void boss_shoot(Boss* boss);
bool boss_check_bullet_collision(Boss* boss, float x, float y, float size);
bool boss_check_hit(Boss* boss, float x, float y, float size);
void boss_draw_health_bar(Boss* boss, sfRenderWindow* window);

#endif // BOSS_H
