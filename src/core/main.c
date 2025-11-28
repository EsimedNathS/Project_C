/*
 * Shoot'Em Up - Projet C avec SFML
 * Étape 2 : Ajout du vaisseau joueur et contrôles
 */

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdio.h>
#include <stdbool.h>
#include "entities/player.h"
#include "entities/bullet.h"
#include "entities/enemy.h"
#include "ui/hud.h"
#include "graphics/particles.h"
#include "graphics/background.h"
#include "audio/audio.h"

// Constantes du jeu
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "Shoot'Em Up - Mon Premier Jeu"
#define FPS 60
#define INITIAL_LIVES 3
#define INVINCIBILITY_TIME 120  // 2 secondes à 60 FPS

// États du jeu
typedef enum {
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_OVER
} GameState;

int main(void)
{
    // Création de la fenêtre de jeu
    sfVideoMode mode = {WINDOW_WIDTH, WINDOW_HEIGHT, 32};
    sfRenderWindow* window = sfRenderWindow_create(
        mode,
        WINDOW_TITLE,
        sfResize | sfClose,
        NULL
    );

    if (!window) {
        printf("Erreur : Impossible de créer la fenêtre\n");
        return 1;
    }

    // Limiter le framerate
    sfRenderWindow_setFramerateLimit(window, FPS);

    printf("=== Shoot'Em Up ===\n");
    printf("Fenêtre créée avec succès !\n");
    printf("Dimensions : %dx%d pixels\n", WINDOW_WIDTH, WINDOW_HEIGHT);
    printf("\n🎮 Contrôles :\n");
    printf("  - Flèches directionnelles OU ZQSD : Déplacer le vaisseau\n");
    printf("  - ESPACE : Tirer\n");
    printf("  - M : Activer/Désactiver les sons\n");
    printf("  - ESC : Quitter le jeu\n\n");

    // Créer le joueur au centre-bas de l'écran
    Player* player = player_create(
        WINDOW_WIDTH / 2 - PLAYER_SIZE / 2,
        WINDOW_HEIGHT - 100
    );

    if (!player) {
        printf("Erreur : Impossible de créer le joueur\n");
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire de projectiles
    BulletManager* bulletManager = bullet_manager_create();
    if (!bulletManager) {
        printf("Erreur : Impossible de créer le gestionnaire de projectiles\n");
        player_destroy(player);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire d'ennemis
    EnemyManager* enemyManager = enemy_manager_create(WINDOW_WIDTH);
    if (!enemyManager) {
        printf("Erreur : Impossible de créer le gestionnaire d'ennemis\n");
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le HUD
    HUD* hud = hud_create();
    if (!hud) {
        printf("Erreur : Impossible de créer le HUD\n");
        enemy_manager_destroy(enemyManager);
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire de particules
    ParticleManager* particleManager = particle_manager_create();
    if (!particleManager) {
        printf("Erreur : Impossible de créer le gestionnaire de particules\n");
        hud_destroy(hud);
        enemy_manager_destroy(enemyManager);
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer l'arrière-plan
    Background* background = background_create(WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!background) {
        printf("Erreur : Impossible de créer l'arrière-plan\n");
        particle_manager_destroy(particleManager);
        hud_destroy(hud);
        enemy_manager_destroy(enemyManager);
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire audio
    AudioManager* audioManager = audio_manager_create();
    if (!audioManager) {
        printf("Avertissement : Impossible de créer le gestionnaire audio (continuer sans son)\n");
    }

    // Initialiser l'affichage de l'état audio dans le HUD
    if (audioManager && hud) {
        hud_update_audio_status(hud, audioManager->enabled);
    }

    // Variables de gameplay
    int score = 0;
    int lives = INITIAL_LIVES;
    GameState gameState = GAME_PLAYING;
    int invincibilityTimer = 0;

    // Variable pour éviter le tir en rafale (cooldown)
    bool canShoot = true;

    // Boucle principale du jeu
    while (sfRenderWindow_isOpen(window))
    {
        // Gestion des événements
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            // Fermeture de la fenêtre
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);

            // Gestion des touches
            if (event.type == sfEvtKeyPressed)
            {
                // Touche TAB - Mettre en pause ou reprendre
                if (event.key.code == sfKeyTab) {
                    if (gameState == GAME_PLAYING) {
                        gameState = GAME_PAUSED;
                    } else if (gameState == GAME_PAUSED) {
                        gameState = GAME_PLAYING;
                    }
                }
                
                // Touche ESC - Quitter le jeu
                if (event.key.code == sfKeyEscape) {
                    sfRenderWindow_close(window);
                }
                
                // Touche N - Recommencer
                if (event.key.code == sfKeyN && (gameState == GAME_PAUSED || gameState == GAME_OVER)) {
                    // Réinitialiser le jeu
                    score = 0;
                    lives = INITIAL_LIVES;
                    gameState = GAME_PLAYING;
                    invincibilityTimer = 0;
                    
                    // Réinitialiser la position du joueur
                    player->x = WINDOW_WIDTH / 2 - PLAYER_SIZE / 2;
                    player->y = WINDOW_HEIGHT - 100;
                    
                    // Nettoyer les ennemis et projectiles
                    enemy_manager_destroy(enemyManager);
                    enemyManager = enemy_manager_create(WINDOW_WIDTH);
                    bullet_manager_destroy(bulletManager);
                    bulletManager = bullet_manager_create();
                    
                    printf("\n🔄 Nouveau jeu !\n");
                }
                
                // Touche M pour activer/désactiver les sons
                if (event.key.code == sfKeyM && audioManager)
                {
                    bool currentState = audioManager->enabled;
                    audio_manager_set_enabled(audioManager, !currentState);
                    hud_update_audio_status(hud, !currentState);
                }
            }

            // Relâchement de touche (pour le cooldown du tir)
            if (event.type == sfEvtKeyReleased)
            {
                if (event.key.code == sfKeySpace)
                    canShoot = true;
            }
        }

        // Gestion des déplacements du joueur (contrôle en temps réel)
        float dx = 0, dy = 0;

        // Déplacement gauche : Flèche gauche OU Q
        if (sfKeyboard_isKeyPressed(sfKeyLeft) || sfKeyboard_isKeyPressed(sfKeyQ)) {
            dx = -1;
        }
        // Déplacement droite : Flèche droite OU D
        if (sfKeyboard_isKeyPressed(sfKeyRight) || sfKeyboard_isKeyPressed(sfKeyD)) {
            dx = 1;
        }
        // Déplacement haut : Flèche haut OU Z
        if (sfKeyboard_isKeyPressed(sfKeyUp) || sfKeyboard_isKeyPressed(sfKeyZ)) {
            dy = -1;
        }
        // Déplacement bas : Flèche bas OU S
        if (sfKeyboard_isKeyPressed(sfKeyDown) || sfKeyboard_isKeyPressed(sfKeyS)) {
            dy = 1;
        }

        // Gestion du tir (touche Espace)
        if (sfKeyboard_isKeyPressed(sfKeySpace) && canShoot && gameState == GAME_PLAYING) {
            // Tirer depuis le centre du vaisseau
            float bulletX = player->x + PLAYER_SIZE / 2 - BULLET_WIDTH / 2;
            float bulletY = player->y;
            bullet_manager_shoot(bulletManager, bulletX, bulletY);
            canShoot = false;  // Empêcher le tir en rafale
            
            // Jouer le son de tir
            if (audioManager) {
                audio_manager_play_shoot(audioManager);
            }
        }

        // Appliquer le déplacement seulement si le jeu est en cours
        if (gameState == GAME_PLAYING) {
            player_move(player, dx, dy);
        }

        // Mettre à jour le joueur (limites de l'écran)
        player_update(player, WINDOW_WIDTH, WINDOW_HEIGHT);

        // Mettre à jour les projectiles
        bullet_manager_update(bulletManager);

        // Mettre à jour les ennemis seulement si le jeu est en cours
        if (gameState == GAME_PLAYING) {
            enemy_manager_update(enemyManager, WINDOW_HEIGHT);
        }

        // Vérifier les collisions entre projectiles et ennemis
        ExplosionPosition explosions[MAX_ENEMIES];
        for (int i = 0; i < MAX_ENEMIES; i++) {
            explosions[i].valid = false;
        }
        
        int enemiesDestroyed = enemy_manager_check_collisions(enemyManager, bulletManager, explosions, MAX_ENEMIES);
        score += enemiesDestroyed;
        
        // Créer des explosions de particules pour chaque ennemi détruit
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (explosions[i].valid) {
                sfColor explosionColor = {255, 150, 50, 255};  // Orange
                particle_manager_spawn_explosion(particleManager, explosions[i].x, explosions[i].y, explosionColor);
                
                // Jouer le son d'explosion
                if (audioManager) {
                    audio_manager_play_explosion(audioManager);
                }
            }
        }

        // Augmenter la difficulté progressivement
        if (gameState == GAME_PLAYING) {
            enemy_manager_increase_difficulty(enemyManager, score);
        }

        // Décrémenter le timer d'invincibilité
        if (invincibilityTimer > 0) {
            invincibilityTimer--;
        }

        // Vérifier les collisions entre le joueur et les ennemis
        if (gameState == GAME_PLAYING && invincibilityTimer == 0) {
            if (enemy_manager_check_player_collision(enemyManager, player->x, player->y, PLAYER_SIZE)) {
                lives--;
                invincibilityTimer = INVINCIBILITY_TIME;
                printf("💥 Collision ! Vies restantes : %d\n", lives);
                
                // Jouer le son de dégâts
                if (audioManager) {
                    audio_manager_play_hit(audioManager);
                }
                
                // Game Over si plus de vies
                if (lives <= 0) {
                    gameState = GAME_OVER;
                    printf("\n💀 GAME OVER ! Score final : %d\n", score);
                }
            }
        }

        // Mettre à jour le HUD
        hud_update(hud, score, lives);

        // Mettre à jour l'arrière-plan
        background_update(background);

        // Mettre à jour les particules
        particle_manager_update(particleManager);

        // Effacer l'écran (couleur noire)
        sfRenderWindow_clear(window, sfBlack);

        // Dessiner l'arrière-plan (en premier)
        background_draw(background, window);

        // Dessiner les ennemis
        enemy_manager_draw(enemyManager, window);

        // Dessiner les projectiles
        bullet_manager_draw(bulletManager, window);

        // Dessiner le joueur (avec effet de clignotement si invincible)
        if (invincibilityTimer == 0 || (invincibilityTimer / 10) % 2 == 0) {
            player_draw(player, window);
        }

        // Dessiner les particules (par-dessus tout)
        particle_manager_draw(particleManager, window);

        // Dessiner le HUD
        hud_draw(hud, window, gameState == GAME_OVER, gameState == GAME_PAUSED);

        // Afficher le contenu
        sfRenderWindow_display(window);
    }

    // Nettoyage
    if (audioManager) audio_manager_destroy(audioManager);
    background_destroy(background);
    particle_manager_destroy(particleManager);
    hud_destroy(hud);
    enemy_manager_destroy(enemyManager);
    bullet_manager_destroy(bulletManager);
    player_destroy(player);
    sfRenderWindow_destroy(window);

    printf("\n=== Fin de partie ===\n");
    printf("🎯 Score final : %d ennemis détruits\n", score);
    printf("💖 Vies restantes : %d\n", lives);
    printf("Fermeture du jeu. À bientôt !\n");
    return 0;
}
