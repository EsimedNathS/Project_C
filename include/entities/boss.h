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

// Types de boss
typedef enum {
    BOSS_TYPE_CELL,      // Cell de Dragon Ball Z
    BOSS_TYPE_PAIN,      // Pain de Naruto
    BOSS_TYPE_ADMIRALS   // Les 3 Amiraux de One Piece (multi-phases)
} BossType;

// Phases du boss Amiraux
typedef enum {
    PHASE_KIZARU,    // Phase 1 : Kizaru (Lumière)
    PHASE_AOKIJI,    // Phase 2 : Aokiji (Glace)
    PHASE_AKAINU     // Phase 3 : Akainu (Lave)
} AdmiralPhase;

// Patterns d'attaque
typedef enum {
    PATTERN_STRAIGHT,    // Tir droit vers le bas
    PATTERN_TRIPLE,      // 3 tirs en éventail
    PATTERN_SPIRAL,      // Tir en spirale
    PATTERN_WAVE,        // Vague de projectiles
    // Patterns spécifiques à Pain
    PATTERN_SHINRA_TENSEI,   // Explosion radiale (repousse tout)
    PATTERN_BANSHO_TENIN,    // Convergence vers le centre
    PATTERN_MISSILE_RAIN,    // Pluie de missiles
    // Patterns des Amiraux (One Piece)
    PATTERN_LIGHT_BEAM,      // Kizaru : Rayon de lumière vertical
    PATTERN_LIGHT_SPEED,     // Kizaru : Déplacement rapide + tirs
    PATTERN_YASAKANI,        // Kizaru : Multiples projectiles lumineux
    PATTERN_ICE_AGE,         // Aokiji : Vague de glace montante
    PATTERN_ICE_SABER,       // Aokiji : Lames de glace croisées
    PATTERN_ICE_TIME,        // Aokiji : Gel progressif (projectiles lents)
    PATTERN_METEOR_VOLCANO,  // Akainu : Pluie de météores de lave
    PATTERN_LAVA_FIST,       // Akainu : Poings de lave en croix
    PATTERN_RYUSEI_KAZAN     // Akainu : Explosion centrale de lave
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
    BossType bossType;       // Type de boss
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
    
    // Animation de charge (Pain)
    bool isCharging;
    int chargeTimer;
    float chargeOrbs[8][2];  // Position de 8 orbes tournants [x, y]
    float orbAngle;
    
    // Système de phases (Amiraux)
    AdmiralPhase currentPhase;
    int phaseHealth[3];      // Santé pour chaque phase
    bool phaseTransition;    // En transition entre phases
    int transitionTimer;
    sfTexture* transitionOldTexture;  // Texture de l'ancien amiral pour la transition
    sfTexture* transitionNewTexture;  // Texture du nouvel amiral pour la transition
    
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
void boss_spawn(Boss* boss, float windowWidth, BossType bossType);
void boss_shoot(Boss* boss, float windowWidth, float windowHeight);
bool boss_check_bullet_collision(Boss* boss, float x, float y, float size);
bool boss_check_hit(Boss* boss, float x, float y, float size);
void boss_draw_health_bar(Boss* boss, sfRenderWindow* window);

#endif // BOSS_H
