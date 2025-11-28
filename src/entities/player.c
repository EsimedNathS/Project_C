/*
 * player.c
 * Implémentation du vaisseau joueur
 */

#include "entities/player.h"
#include <stdlib.h>
#include <stdio.h>

/*
 * Crée un nouveau joueur
 * Paramètres : position de départ (startX, startY)
 * Retour : pointeur vers le joueur créé
 */
Player* player_create(float startX, float startY)
{
    Player* player = (Player*)malloc(sizeof(Player));
    if (!player) {
        printf("Erreur : Impossible d'allouer la mémoire pour le joueur\n");
        return NULL;
    }

    // Initialisation des valeurs
    player->x = startX;
    player->y = startY;
    player->speed = PLAYER_SPEED;

    // Création de la forme du vaisseau (triangle pointant vers le haut)
    player->shape = sfConvexShape_create();
    sfConvexShape_setPointCount(player->shape, 3);

    // Définir les 3 points du triangle
    // Point 1 : Avant du vaisseau (pointe)
    sfVector2f point1 = {PLAYER_SIZE / 2, 0};
    sfConvexShape_setPoint(player->shape, 0, point1);

    // Point 2 : Arrière gauche
    sfVector2f point2 = {0, PLAYER_SIZE};
    sfConvexShape_setPoint(player->shape, 1, point2);

    // Point 3 : Arrière droit
    sfVector2f point3 = {PLAYER_SIZE, PLAYER_SIZE};
    sfConvexShape_setPoint(player->shape, 2, point3);

    // Couleur du vaisseau (cyan/bleu électrique)
    sfColor playerColor = {50, 200, 255, 255};
    sfConvexShape_setFillColor(player->shape, playerColor);

    // Contour lumineux
    sfConvexShape_setOutlineThickness(player->shape, 2.5f);
    sfColor outlineColor = {100, 255, 255, 255};
    sfConvexShape_setOutlineColor(player->shape, outlineColor);

    // Positionner le vaisseau
    sfVector2f position = {player->x, player->y};
    sfConvexShape_setPosition(player->shape, position);

    printf("Joueur créé à la position (%.0f, %.0f)\n", startX, startY);

    return player;
}

/*
 * Détruit le joueur et libère la mémoire
 */
void player_destroy(Player* player)
{
    if (player) {
        if (player->shape) {
            sfConvexShape_destroy(player->shape);
        }
        free(player);
        printf("Joueur détruit\n");
    }
}

/*
 * Déplace le joueur (appelé par les contrôles clavier)
 * Paramètres : déplacement en X (dx) et en Y (dy)
 */
void player_move(Player* player, float dx, float dy)
{
    if (!player) return;

    player->x += dx * player->speed;
    player->y += dy * player->speed;
}

/*
 * Met à jour le joueur (limites de l'écran)
 * Paramètres : dimensions de la fenêtre
 */
void player_update(Player* player, float windowWidth, float windowHeight)
{
    if (!player) return;

    // Empêcher le joueur de sortir de l'écran (gauche/droite)
    if (player->x < 0) {
        player->x = 0;
    }
    if (player->x + PLAYER_SIZE > windowWidth) {
        player->x = windowWidth - PLAYER_SIZE;
    }

    // Empêcher le joueur de sortir de l'écran (haut/bas)
    if (player->y < 0) {
        player->y = 0;
    }
    if (player->y + PLAYER_SIZE > windowHeight) {
        player->y = windowHeight - PLAYER_SIZE;
    }

    // Mettre à jour la position graphique
    sfVector2f position = {player->x, player->y};
    sfConvexShape_setPosition(player->shape, position);
}

/*
 * Dessine le joueur à l'écran
 */
void player_draw(Player* player, sfRenderWindow* window)
{
    if (!player || !window) return;
    
    sfRenderWindow_drawConvexShape(window, player->shape, NULL);
}

/*
 * Retourne la position X du joueur
 */
float player_get_x(Player* player)
{
    return player ? player->x : 0;
}

/*
 * Retourne la position Y du joueur
 */
float player_get_y(Player* player)
{
    return player ? player->y : 0;
}
