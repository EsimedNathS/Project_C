/*
 * background.c
 * Implémentation de l'arrière-plan animé
 */

#include "graphics/background.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

/*
 * Crée l'arrière-plan avec des étoiles
 */
Background* background_create(float windowWidth, float windowHeight)
{
    Background* bg = (Background*)malloc(sizeof(Background));
    if (!bg) {
        printf("Erreur : Impossible d'allouer la mémoire pour l'arrière-plan\n");
        return NULL;
    }

    bg->windowHeight = windowHeight;
    srand((unsigned int)time(NULL));

    // Créer les étoiles
    for (int i = 0; i < NUM_STARS; i++) {
        bg->stars[i].shape = sfCircleShape_create();
        
        // Taille aléatoire (petite, moyenne, grande)
        bg->stars[i].size = 0.5f + ((float)(rand() % 20) / 10.0f);
        sfCircleShape_setRadius(bg->stars[i].shape, bg->stars[i].size);
        
        // Position aléatoire
        bg->stars[i].x = (float)(rand() % (int)windowWidth);
        bg->stars[i].y = (float)(rand() % (int)windowHeight);
        
        // Vitesse aléatoire (les plus grosses étoiles vont plus vite = effet de profondeur)
        bg->stars[i].speed = bg->stars[i].size * 0.5f;
        
        // Couleur blanche avec intensité variable
        sfUint8 brightness = 150 + rand() % 106;
        sfColor starColor = {brightness, brightness, brightness, 255};
        sfCircleShape_setFillColor(bg->stars[i].shape, starColor);
        
        // Position initiale
        sfVector2f position = {bg->stars[i].x, bg->stars[i].y};
        sfCircleShape_setPosition(bg->stars[i].shape, position);
    }

    printf("Arrière-plan créé avec %d étoiles\n", NUM_STARS);
    return bg;
}

/*
 * Détruit l'arrière-plan
 */
void background_destroy(Background* bg)
{
    if (bg) {
        for (int i = 0; i < NUM_STARS; i++) {
            if (bg->stars[i].shape) {
                sfCircleShape_destroy(bg->stars[i].shape);
            }
        }
        free(bg);
        printf("Arrière-plan détruit\n");
    }
}

/*
 * Met à jour l'arrière-plan (défilement des étoiles)
 */
void background_update(Background* bg)
{
    if (!bg) return;

    for (int i = 0; i < NUM_STARS; i++) {
        // Faire défiler l'étoile vers le bas
        bg->stars[i].y += bg->stars[i].speed;
        
        // Si l'étoile sort de l'écran, la replacer en haut
        if (bg->stars[i].y > bg->windowHeight) {
            bg->stars[i].y = -bg->stars[i].size * 2;
        }
        
        // Mettre à jour la position graphique
        sfVector2f position = {bg->stars[i].x, bg->stars[i].y};
        sfCircleShape_setPosition(bg->stars[i].shape, position);
    }
}

/*
 * Dessine l'arrière-plan
 */
void background_draw(Background* bg, sfRenderWindow* window)
{
    if (!bg || !window) return;

    for (int i = 0; i < NUM_STARS; i++) {
        sfRenderWindow_drawCircleShape(window, bg->stars[i].shape, NULL);
    }
}
