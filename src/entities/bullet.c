/*
 * bullet.c
 * Implémentation des projectiles
 */

#include "entities/bullet.h"
#include <stdlib.h>
#include <stdio.h>

/*
 * Crée le gestionnaire de projectiles
 */
BulletManager* bullet_manager_create(void)
{
    BulletManager* manager = (BulletManager*)malloc(sizeof(BulletManager));
    if (!manager) {
        printf("Erreur : Impossible d'allouer la mémoire pour le gestionnaire de projectiles\n");
        return NULL;
    }

    manager->count = 0;

    // Initialiser tous les projectiles
    for (int i = 0; i < MAX_BULLETS; i++) {
        manager->bullets[i].shape = sfRectangleShape_create();
        
        // Définir la taille du projectile
        sfVector2f size = {BULLET_WIDTH, BULLET_HEIGHT};
        sfRectangleShape_setSize(manager->bullets[i].shape, size);
        
        // Couleur cyan/bleu électrique vif pour les projectiles
        sfColor bulletColor = {100, 255, 255, 255};
        sfRectangleShape_setFillColor(manager->bullets[i].shape, bulletColor);
        
        // Contour lumineux
        sfRectangleShape_setOutlineThickness(manager->bullets[i].shape, 1.5f);
        sfColor outlineColor = {200, 255, 255, 255};
        sfRectangleShape_setOutlineColor(manager->bullets[i].shape, outlineColor);
        
        manager->bullets[i].active = false;
        manager->bullets[i].speed = BULLET_SPEED;
    }

    printf("Gestionnaire de projectiles créé (max: %d)\n", MAX_BULLETS);
    return manager;
}

/*
 * Détruit le gestionnaire de projectiles
 */
void bullet_manager_destroy(BulletManager* manager)
{
    if (manager) {
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (manager->bullets[i].shape) {
                sfRectangleShape_destroy(manager->bullets[i].shape);
            }
        }
        free(manager);
        printf("Gestionnaire de projectiles détruit\n");
    }
}

/*
 * Tire un nouveau projectile
 * Paramètres : position de départ (x, y)
 */
void bullet_manager_shoot(BulletManager* manager, float x, float y)
{
    if (!manager) return;

    // Chercher un projectile inactif
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!manager->bullets[i].active) {
            // Activer le projectile
            manager->bullets[i].active = true;
            manager->bullets[i].x = x;
            manager->bullets[i].y = y;
            
            // Positionner graphiquement
            sfVector2f position = {x, y};
            sfRectangleShape_setPosition(manager->bullets[i].shape, position);
            
            manager->count++;
            return;
        }
    }

    // Si on arrive ici, tous les projectiles sont utilisés
    // (On ne fait rien, le joueur devra attendre qu'un projectile se libère)
}

/*
 * Tire trois projectiles (gauche, centre, droite)
 * Paramètres : position de départ (x, y)
 */
void bullet_manager_shoot_triple(BulletManager* manager, float x, float y)
{
    if (!manager) return;

    // Tirer au centre
    bullet_manager_shoot(manager, x, y);
    
    // Tirer à gauche
    bullet_manager_shoot(manager, x - 15, y);
    
    // Tirer à droite
    bullet_manager_shoot(manager, x + 15, y);
}

/*
 * Met à jour tous les projectiles actifs
 */
void bullet_manager_update(BulletManager* manager)
{
    if (!manager) return;

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (manager->bullets[i].active) {
            // Déplacer le projectile vers le haut
            manager->bullets[i].y -= manager->bullets[i].speed;
            
            // Désactiver si le projectile sort de l'écran (en haut)
            if (manager->bullets[i].y < -BULLET_HEIGHT) {
                manager->bullets[i].active = false;
                manager->count--;
            } else {
                // Mettre à jour la position graphique
                sfVector2f position = {
                    manager->bullets[i].x,
                    manager->bullets[i].y
                };
                sfRectangleShape_setPosition(manager->bullets[i].shape, position);
            }
        }
    }
}

/*
 * Dessine tous les projectiles actifs
 */
void bullet_manager_draw(BulletManager* manager, sfRenderWindow* window)
{
    if (!manager || !window) return;

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (manager->bullets[i].active) {
            sfRenderWindow_drawRectangleShape(window, manager->bullets[i].shape, NULL);
        }
    }
}
