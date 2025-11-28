/*
 * background.h
 * Arrière-plan animé avec étoiles défilantes
 */

#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Constantes de l'arrière-plan
#define NUM_STARS 100

// Structure d'une étoile
typedef struct {
    sfCircleShape* shape;
    float x, y;
    float speed;
    float size;
} Star;

// Structure de l'arrière-plan
typedef struct {
    Star stars[NUM_STARS];
    float windowHeight;
} Background;

// Fonctions de l'arrière-plan
Background* background_create(float windowWidth, float windowHeight);
void background_destroy(Background* bg);
void background_update(Background* bg);
void background_draw(Background* bg, sfRenderWindow* window);

#endif // BACKGROUND_H
