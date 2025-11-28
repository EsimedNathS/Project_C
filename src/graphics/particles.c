/*
 * particles.c
 * Implémentation du système de particules
 */

#include "graphics/particles.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

/*
 * Crée le gestionnaire de particules
 */
ParticleManager* particle_manager_create(void)
{
    ParticleManager* manager = (ParticleManager*)malloc(sizeof(ParticleManager));
    if (!manager) {
        printf("Erreur : Impossible d'allouer la mémoire pour le gestionnaire de particules\n");
        return NULL;
    }

    manager->count = 0;
    srand((unsigned int)time(NULL));

    // Initialiser toutes les particules
    for (int i = 0; i < MAX_PARTICLES; i++) {
        manager->particles[i].shape = sfCircleShape_create();
        sfCircleShape_setRadius(manager->particles[i].shape, 2.0f);
        manager->particles[i].active = false;
    }

    printf("Gestionnaire de particules créé (max: %d)\n", MAX_PARTICLES);
    return manager;
}

/*
 * Détruit le gestionnaire de particules
 */
void particle_manager_destroy(ParticleManager* manager)
{
    if (manager) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            if (manager->particles[i].shape) {
                sfCircleShape_destroy(manager->particles[i].shape);
            }
        }
        free(manager);
        printf("Gestionnaire de particules détruit\n");
    }
}

/*
 * Crée une explosion de particules
 */
void particle_manager_spawn_explosion(ParticleManager* manager, float x, float y, sfColor color)
{
    if (!manager) return;

    // Créer 15-20 particules par explosion
    int numParticles = 15 + rand() % 6;

    for (int i = 0; i < numParticles; i++) {
        // Trouver une particule inactive
        for (int j = 0; j < MAX_PARTICLES; j++) {
            if (!manager->particles[j].active) {
                // Activer la particule
                manager->particles[j].active = true;
                manager->particles[j].x = x;
                manager->particles[j].y = y;
                manager->particles[j].lifetime = PARTICLE_LIFETIME;

                // Vélocité aléatoire dans toutes les directions
                float angle = ((float)rand() / RAND_MAX) * 2.0f * 3.14159f;
                float speed = 2.0f + ((float)rand() / RAND_MAX) * 4.0f;
                manager->particles[j].vx = cos(angle) * speed;
                manager->particles[j].vy = sin(angle) * speed;

                // Couleur avec variation
                manager->particles[j].color = color;
                manager->particles[j].color.r = (color.r > 50) ? color.r - rand() % 50 : color.r;
                manager->particles[j].color.g = (color.g > 50) ? color.g - rand() % 50 : color.g;
                sfCircleShape_setFillColor(manager->particles[j].shape, manager->particles[j].color);

                manager->count++;
                break;
            }
        }
    }
}

/*
 * Met à jour toutes les particules
 */
void particle_manager_update(ParticleManager* manager)
{
    if (!manager) return;

    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (manager->particles[i].active) {
            // Déplacer la particule
            manager->particles[i].x += manager->particles[i].vx;
            manager->particles[i].y += manager->particles[i].vy;

            // Appliquer la gravité légère
            manager->particles[i].vy += 0.1f;

            // Décrémenter la durée de vie
            manager->particles[i].lifetime--;

            // Fade out progressif
            float alpha = (float)manager->particles[i].lifetime / PARTICLE_LIFETIME;
            manager->particles[i].color.a = (sfUint8)(alpha * 255);
            sfCircleShape_setFillColor(manager->particles[i].shape, manager->particles[i].color);

            // Désactiver si la durée de vie est écoulée
            if (manager->particles[i].lifetime <= 0) {
                manager->particles[i].active = false;
                manager->count--;
            } else {
                // Mettre à jour la position graphique
                sfVector2f position = {manager->particles[i].x, manager->particles[i].y};
                sfCircleShape_setPosition(manager->particles[i].shape, position);
            }
        }
    }
}

/*
 * Dessine toutes les particules actives
 */
void particle_manager_draw(ParticleManager* manager, sfRenderWindow* window)
{
    if (!manager || !window) return;

    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (manager->particles[i].active) {
            sfRenderWindow_drawCircleShape(window, manager->particles[i].shape, NULL);
        }
    }
}
