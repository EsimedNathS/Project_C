/*
 * particles.h
 * Système de particules pour les explosions et effets visuels
 */

#ifndef PARTICLES_H
#define PARTICLES_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Constantes des particules
#define MAX_PARTICLES 500
#define PARTICLE_LIFETIME 60  // 1 seconde à 60 FPS

// Structure d'une particule
typedef struct {
    sfCircleShape* shape;
    float x, y;           // Position
    float vx, vy;         // Vélocité
    int lifetime;         // Durée de vie restante
    bool active;
    sfColor color;
} Particle;

// Gestionnaire de particules
typedef struct {
    Particle particles[MAX_PARTICLES];
    int count;
} ParticleManager;

// Fonctions du système de particules
ParticleManager* particle_manager_create(void);
void particle_manager_destroy(ParticleManager* manager);
void particle_manager_spawn_explosion(ParticleManager* manager, float x, float y, sfColor color);
void particle_manager_update(ParticleManager* manager);
void particle_manager_draw(ParticleManager* manager, sfRenderWindow* window);

#endif // PARTICLES_H
