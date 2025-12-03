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
    player->baseSpeed = PLAYER_SPEED;
    player->hasShield = false;
    player->speedLevel = 1;
    player->fireRateLevel = 1;

    // Charger les textures du vaisseau
    player->texture = sfTexture_createFromFile("assets/icons/player_ship.png", NULL);
    player->shieldTexture = sfTexture_createFromFile("assets/icons/player_ship_shield.png", NULL);
    
    if (!player->texture || !player->shieldTexture) {
        printf("Avertissement : Impossible de charger les textures du vaisseau\n");
    }

    // Créer le sprite
    player->sprite = sfSprite_create();
    if (player->texture) {
        sfSprite_setTexture(player->sprite, player->texture, sfTrue);
    }

    // Positionner le vaisseau
    sfVector2f position = {player->x, player->y};
    sfSprite_setPosition(player->sprite, position);

    printf("Joueur créé à la position (%.0f, %.0f)\n", startX, startY);

    return player;
}

/*
 * Détruit le joueur et libère la mémoire
 */
void player_destroy(Player* player)
{
    if (player) {
        if (player->sprite) {
            sfSprite_destroy(player->sprite);
        }
        if (player->texture) {
            sfTexture_destroy(player->texture);
        }
        if (player->shieldTexture) {
            sfTexture_destroy(player->shieldTexture);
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
    if (player->x + 40 > windowWidth) {  // Largeur du sprite
        player->x = windowWidth - 40;
    }

    // Empêcher le joueur de sortir de l'écran (haut/bas)
    if (player->y < 0) {
        player->y = 0;
    }
    if (player->y + 32 > windowHeight) {  // Hauteur du sprite
        player->y = windowHeight - 32;
    }

    // Mettre à jour la position graphique
    sfVector2f position = {player->x, player->y};
    sfSprite_setPosition(player->sprite, position);
}

/*
 * Dessine le joueur à l'écran
 */
void player_draw(Player* player, sfRenderWindow* window)
{
    if (!player || !window) return;
    
    sfRenderWindow_drawSprite(window, player->sprite, NULL);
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

/*
 * Applique un boost de vitesse
 */
void player_apply_speed_boost(Player* player, bool enable)
{
    if (!player) return;
    
    if (enable) {
        player->speed = player->baseSpeed * 1.5f;
    } else {
        player->speed = player->baseSpeed;
    }
}

/*
 * Active/désactive le bouclier
 */
void player_set_shield(Player* player, bool enable)
{
    if (!player) return;
    player->hasShield = enable;
    
    // Changer la texture selon l'état du shield
    if (enable) {
        if (player->shieldTexture) {
            sfSprite_setTexture(player->sprite, player->shieldTexture, sfTrue);
        }
    } else {
        if (player->texture) {
            sfSprite_setTexture(player->sprite, player->texture, sfTrue);
        }
    }
}

/*
 * Vérifie si le joueur a un bouclier actif
 */
bool player_has_shield(Player* player)
{
    return player ? player->hasShield : false;
}

/*
 * Améliore la vitesse de manière permanente
 */
void player_upgrade_speed(Player* player)
{
    if (!player) return;
    
    player->speedLevel++;
    player->speed = player->baseSpeed * (1.0f + (player->speedLevel - 1) * 0.3f);
    printf("⚡ Vitesse améliorée ! Niveau %d (x%.1f)\n", player->speedLevel, player->speed / player->baseSpeed);
}

/*
 * Améliore la cadence de tir de manière permanente
 */
void player_upgrade_fire_rate(Player* player)
{
    if (!player) return;
    
    player->fireRateLevel++;
    printf("🔥 Cadence de tir améliorée ! Niveau %d\n", player->fireRateLevel);
}

/*
 * Récupère le niveau de vitesse
 */
int player_get_speed_level(Player* player)
{
    return player ? player->speedLevel : 1;
}

/*
 * Récupère le niveau de cadence de tir
 */
int player_get_fire_rate_level(Player* player)
{
    return player ? player->fireRateLevel : 1;
}

/*
 * Récupère la vitesse actuelle du joueur
 */
float player_get_speed(Player* player)
{
    return player ? player->speed : PLAYER_SPEED;
}
