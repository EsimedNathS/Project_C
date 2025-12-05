/*
 * Shoot'Em Up - Projet C avec SFML
 * Version complète avec menu, boss, powerups
 */

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "entities/player.h"
#include "entities/bullet.h"
#include "entities/enemy.h"
#include "entities/powerup.h"
#include "entities/boss.h"
#include "ui/hud.h"
#include "ui/menu.h"
#include "graphics/particles.h"
#include "graphics/background.h"
#include "audio/audio.h"

// Constantes du jeu
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "Shoot'Em Up - Dragon Ball Cell Edition"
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
    srand(time(NULL));
    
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

    sfRenderWindow_setFramerateLimit(window, FPS);


    // Créer le menu
    Menu* menu = menu_create();
    if (!menu) {
        printf("Erreur : Impossible de créer le menu\n");
        sfRenderWindow_destroy(window);
        return 1;
    }
    
    GameMode currentGameMode = GAME_MODE_CLASSIC;
    
start_game:
    // Boucle du menu
    while (sfRenderWindow_isOpen(window) && !menu_is_playing(menu))
    {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed) {
                sfRenderWindow_close(window);
            }
            
            menu_handle_input(menu, event);
            
            // Si l'utilisateur a choisi "Quitter" depuis le menu principal
            if (event.type == sfEvtKeyPressed && 
                event.key.code == sfKeyReturn && 
                menu->state == MENU_STATE_MAIN &&
                menu->selectedOption == 3) {
                sfRenderWindow_close(window);
            }
        }
        
        // Dessiner le menu
        sfRenderWindow_clear(window, (sfColor){0, 0, 0, 255});
        menu_draw(menu, window);
        sfRenderWindow_display(window);
    }
    
    // Récupérer le mode choisi
    // IMPORTANT: Toujours réinitialiser selectedBoss à chaque fois
    int selectedBoss = 0;
    if (menu_is_playing(menu)) {
        currentGameMode = menu_get_game_mode(menu);
        selectedBoss = 0;  // Réinitialiser explicitement
        if (currentGameMode == GAME_MODE_BOSS_TRAINING) {
            selectedBoss = menu_get_selected_boss(menu);
        }
    }
    
    // Si la fenêtre est fermée, quitter
    if (!sfRenderWindow_isOpen(window)) {
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 0;
    }


    // Créer le joueur au centre-bas de l'écran
    Player* player = player_create(
        WINDOW_WIDTH / 2 - 20,
        WINDOW_HEIGHT - 100
    );

    if (!player) {
        printf("Erreur : Impossible de créer le joueur\n");
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 1;
    }
    
    // Réduire la vitesse dans les deux modes (plus lent et plus contrôlable)
    if (currentGameMode == GAME_MODE_BOSS) {
        player->speed = 3.0f;  // Vitesse Boss Rush
        player->baseSpeed = 3.0f;
    } else {
        player->speed = 2.5f;  // Vitesse Classique (encore plus lent)
        player->baseSpeed = 2.5f;
    }

    // Créer le gestionnaire de projectiles
    BulletManager* bulletManager = bullet_manager_create();
    if (!bulletManager) {
        printf("Erreur : Impossible de créer le gestionnaire de projectiles\n");
        player_destroy(player);
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire d'ennemis
    EnemyManager* enemyManager = enemy_manager_create(WINDOW_WIDTH);
    if (!enemyManager) {
        printf("Erreur : Impossible de créer le gestionnaire d'ennemis\n");
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        menu_destroy(menu);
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
        menu_destroy(menu);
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
        menu_destroy(menu);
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
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire de power-ups
    PowerUpManager* powerupManager = powerup_manager_create();
    if (!powerupManager) {
        printf("Erreur : Impossible de créer le gestionnaire de power-ups\n");
        background_destroy(background);
        particle_manager_destroy(particleManager);
        hud_destroy(hud);
        enemy_manager_destroy(enemyManager);
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Créer le gestionnaire audio
    AudioManager* audioManager = audio_manager_create();
    if (!audioManager) {
        printf("Avertissement : Impossible de créer le gestionnaire audio (continuer sans son)\n");
    }

    if (audioManager && hud) {
        hud_update_audio_status(hud, audioManager->enabled);
    }

    // Créer le boss
    Boss* boss = boss_create(WINDOW_WIDTH);
    if (!boss) {
        printf("Erreur : Impossible de créer le boss\n");
        audio_manager_destroy(audioManager);
        powerup_manager_destroy(powerupManager);
        background_destroy(background);
        particle_manager_destroy(particleManager);
        hud_destroy(hud);
        enemy_manager_destroy(enemyManager);
        bullet_manager_destroy(bulletManager);
        player_destroy(player);
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 1;
    }

    // Variables de gameplay
    int score = 0;
    int lives = INITIAL_LIVES;
    GameState gameState = GAME_PLAYING;
    int invincibilityTimer = 0;
    int gameTimeFrames = 0;
    bool heartBonusSpawned = false;
    int shootCooldown = 0;
    int baseShootCooldown = 15;
    
    // Coeur bonus
    sfSprite* heartSprite = NULL;
    sfTexture* heartTexture = NULL;
    float heartX = 0, heartY = -50;
    bool heartActive = false;
    
    // Compteur de boss pour le mode Boss Rush (conservé pour compatibilité future)
    int bossCount = 0;
    (void)bossCount;  // Variable réservée pour évolution future
    int bossesDefeated = 0;  // Nombre de boss battus (pour mode Boss Rush)
    int enemySpawnCooldown = 0;  // Cooldown entre les spawns d'ennemis
    int powerupSpawnCooldown = 300;  // Spawn un bonus toutes les 5 secondes

    // Boucle principale du jeu
    while (sfRenderWindow_isOpen(window))
    {
        // Gestion des événements
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed) {
                // Arrêter la musique avant de fermer
                if (audioManager) {
                    audio_manager_stop_boss_music(audioManager);
                }
                sfRenderWindow_close(window);
            }

            if (event.type == sfEvtKeyPressed)
            {
                if (event.key.code == sfKeyTab) {
                    if (gameState == GAME_PLAYING) {
                        gameState = GAME_PAUSED;
                    } else if (gameState == GAME_PAUSED) {
                        gameState = GAME_PLAYING;
                    }
                }
                
                if (event.key.code == sfKeyEscape) {
                    sfRenderWindow_close(window);
                }
                
                if (event.key.code == sfKeyM && gameState == GAME_PAUSED) {
                    // Nettoyer et retourner au menu principal
                    if (audioManager) {
                        audio_manager_stop_boss_music(audioManager);
                    }
                    
                    // Nettoyer les ressources du jeu
                    if (heartSprite) sfSprite_destroy(heartSprite);
                    if (heartTexture) sfTexture_destroy(heartTexture);
                    heartSprite = NULL;
                    heartTexture = NULL;
                    
                    boss_destroy(boss);
                    audio_manager_destroy(audioManager);
                    powerup_manager_destroy(powerupManager);
                    background_destroy(background);
                    particle_manager_destroy(particleManager);
                    hud_destroy(hud);
                    enemy_manager_destroy(enemyManager);
                    bullet_manager_destroy(bulletManager);
                    player_destroy(player);
                    
                    // Réinitialiser complètement le menu au menu principal
                    menu_set_state(menu, MENU_STATE_MAIN);
                    goto start_game;
                }
                
                if (event.key.code == sfKeyN && (gameState == GAME_PAUSED || gameState == GAME_OVER)) {
                    // En mode entraînement boss, retour au menu principal
                    if (currentGameMode == GAME_MODE_BOSS_TRAINING && gameState == GAME_OVER) {
                        // Nettoyer et retourner au menu principal
                        if (audioManager) {
                            audio_manager_stop_boss_music(audioManager);
                        }
                        
                        if (heartSprite) sfSprite_destroy(heartSprite);
                        if (heartTexture) sfTexture_destroy(heartTexture);
                        heartSprite = NULL;
                        heartTexture = NULL;
                        
                        boss_destroy(boss);
                        audio_manager_destroy(audioManager);
                        powerup_manager_destroy(powerupManager);
                        background_destroy(background);
                        particle_manager_destroy(particleManager);
                        hud_destroy(hud);
                        enemy_manager_destroy(enemyManager);
                        bullet_manager_destroy(bulletManager);
                        player_destroy(player);
                        
                        // Forcer le retour au menu principal
                        menu_set_state(menu, MENU_STATE_MAIN);
                        goto start_game;
                    }
                    
                    // Pour les autres modes, recommencer la partie
                    score = 0;
                    lives = INITIAL_LIVES;
                    gameState = GAME_PLAYING;
                    invincibilityTimer = 0;
                    gameTimeFrames = 0;
                    heartBonusSpawned = false;
                    powerupSpawnCooldown = 300;
                    heartActive = false;
                    bossCount = 0;
                    bossesDefeated = 0;
                    enemySpawnCooldown = 0;
                    
                    // Réinitialiser le boss
                    boss->active = false;
                    boss->defeated = false;
                    
                    // Réajuster la vitesse selon le mode
                    if (currentGameMode == GAME_MODE_BOSS) {
                        player->speed = 3.0f;
                        player->baseSpeed = 3.0f;
                    } else {
                        player->speed = 2.5f;
                        player->baseSpeed = 2.5f;
                    }
                    
                    player->x = WINDOW_WIDTH / 2 - 20;
                    player->y = WINDOW_HEIGHT - 100;
                    
                    player->speedLevel = 1;
                    player->baseSpeed = 5.0f;
                    player->speed = player->baseSpeed;
                    player->fireRateLevel = 1;
                    player->hasShield = false;
                    
                    enemy_manager_destroy(enemyManager);
                    enemyManager = enemy_manager_create(WINDOW_WIDTH);
                    bullet_manager_destroy(bulletManager);
                    bulletManager = bullet_manager_create();
                    
                    boss->active = false;
                    boss->defeated = false;
                    
                    if (audioManager) {
                        audio_manager_stop_boss_music(audioManager);
                    }
                    
                }
                
                // Touche M : Retour au menu principal depuis game over
                if (event.key.code == sfKeyM && gameState == GAME_OVER) {
                    // Nettoyer et retourner au menu principal
                    if (audioManager) {
                        audio_manager_stop_boss_music(audioManager);
                    }
                    
                    if (heartSprite) sfSprite_destroy(heartSprite);
                    if (heartTexture) sfTexture_destroy(heartTexture);
                    heartSprite = NULL;
                    heartTexture = NULL;
                    
                    boss_destroy(boss);
                    audio_manager_destroy(audioManager);
                    powerup_manager_destroy(powerupManager);
                    background_destroy(background);
                    particle_manager_destroy(particleManager);
                    hud_destroy(hud);
                    enemy_manager_destroy(enemyManager);
                    bullet_manager_destroy(bulletManager);
                    player_destroy(player);
                    
                    // Forcer le retour au menu principal
                    menu_set_state(menu, MENU_STATE_MAIN);
                    goto start_game;
                }
                
                if (event.key.code == sfKeyM && audioManager) {
                    audio_manager_set_enabled(audioManager, !audioManager->enabled);
                    if (hud) {
                        hud_update_audio_status(hud, audioManager->enabled);
                    }
                }
            }
        }

        // Mise à jour du jeu
        if (gameState == GAME_PLAYING) {
            gameTimeFrames++;
            
            // Mise à jour de l'arrière-plan
            background_update(background);

            // Gérer les contrôles du joueur
            const float moveSpeed = player->speed;
            if (sfKeyboard_isKeyPressed(sfKeyLeft) || sfKeyboard_isKeyPressed(sfKeyQ)) {
                player_move(player, -moveSpeed, 0);
            }
            if (sfKeyboard_isKeyPressed(sfKeyRight) || sfKeyboard_isKeyPressed(sfKeyD)) {
                player_move(player, moveSpeed, 0);
            }
            if (sfKeyboard_isKeyPressed(sfKeyUp) || sfKeyboard_isKeyPressed(sfKeyZ)) {
                player_move(player, 0, -moveSpeed);
            }
            if (sfKeyboard_isKeyPressed(sfKeyDown) || sfKeyboard_isKeyPressed(sfKeyS)) {
                player_move(player, 0, moveSpeed);
            }
            player_update(player, WINDOW_WIDTH, WINDOW_HEIGHT);

            // Tir automatique avec cooldown
            if (sfKeyboard_isKeyPressed(sfKeySpace) && shootCooldown <= 0) {
                // Utiliser tir triple si le power-up est actif
                if (powerupManager->activePowerups[POWERUP_TRIPLE_SHOT] > 0) {
                    bullet_manager_shoot_triple(bulletManager, player->x + 17, player->y);
                } else {
                    bullet_manager_shoot(bulletManager, player->x + 17, player->y);
                }
                if (audioManager) {
                    audio_manager_play_shoot(audioManager);
                }
                shootCooldown = baseShootCooldown / player->fireRateLevel;
            }
            if (shootCooldown > 0) {
                shootCooldown--;
            }

            // Mise à jour des projectiles
            bullet_manager_update(bulletManager);

            // Mise à jour des ennemis (seulement en mode Classique et si pas de boss actif)
            if (currentGameMode == GAME_MODE_CLASSIC && !boss->active) {
                enemy_manager_update(enemyManager, WINDOW_HEIGHT);
            }

            // Mise à jour des power-ups
            powerup_manager_update(powerupManager, WINDOW_HEIGHT);
            powerup_manager_update_timers(powerupManager);
            
            // Désactiver le shield si le powerup a expiré
            if (player->hasShield && !powerup_manager_is_active(powerupManager, POWERUP_SHIELD)) {
                player_set_shield(player, false);
            }

            // Mise à jour du boss
            if (boss->active) {
                boss_update(boss, WINDOW_WIDTH, WINDOW_HEIGHT);
            }

            // Mise à jour des particules
            particle_manager_update(particleManager);

            // Vérifier les collisions ennemis/projectiles (seulement en mode Classique)
            if (currentGameMode == GAME_MODE_CLASSIC) {
                ExplosionPosition explosions[MAX_ENEMIES];
                int enemiesDestroyed = enemy_manager_check_collisions(enemyManager, bulletManager, explosions, MAX_ENEMIES);
                
                score += enemiesDestroyed;
                
                for (int i = 0; i < enemiesDestroyed; i++) {
                    if (explosions[i].valid) {
                        if (audioManager) {
                            audio_manager_play_explosion(audioManager);
                        }
                        sfColor explosionColor = {255, 150, 50, 255};
                        particle_manager_spawn_explosion(particleManager, explosions[i].x, explosions[i].y, explosionColor);
                        
                        if (rand() % 100 < 25) {  // 25% de chance de drop
                            powerup_manager_spawn(powerupManager, explosions[i].x, explosions[i].y);
                        }
                    }
                }
            }

            // Faire spawner des ennemis (seulement en mode Classique et si pas de boss)
            if (currentGameMode == GAME_MODE_CLASSIC && !boss->active) {
                enemySpawnCooldown--;
                if (enemySpawnCooldown <= 0) {
                    enemy_manager_spawn_based_on_score(enemyManager, score);
                    enemy_manager_increase_difficulty(enemyManager, score);
                    
                    // Cooldown de 60 frames (1 seconde à 60 FPS)
                    // Plus le score est élevé, plus les ennemis spawneront rapidement
                    if (score < 30) {
                        enemySpawnCooldown = 60;  // 1 ennemi par seconde
                    } else if (score < 60) {
                        enemySpawnCooldown = 45;  // Plus rapide
                    } else {
                        enemySpawnCooldown = 30;  // Encore plus rapide
                    }
                }
            }

            // Apparition des boss
            // En mode Entraînement Boss, le boss sélectionné apparaît immédiatement
            if (currentGameMode == GAME_MODE_BOSS_TRAINING && !boss->active && !boss->defeated) {
                // Configurer le boss selon la sélection
                switch (selectedBoss) {
                    case 1:
                        boss->maxHealth = 60;
                        break;
                    case 2:
                        boss->maxHealth = 100;
                        break;
                    case 3:
                        boss->maxHealth = 120;
                        break;
                }
                // 0 = Cell, 1 = Pain, 2 = Amiraux
                BossType bossType;
                if (selectedBoss == 2) {
                    bossType = 1;  // Pain
                } else if (selectedBoss == 3) {
                    bossType = 2;  // Amiraux
                } else {
                    bossType = 0;  // Cell
                }
                boss_spawn(boss, WINDOW_WIDTH, bossType);
                enemy_manager_clear_all(enemyManager);
                bossCount = selectedBoss;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, bossType);
                }
            }
            
            // En mode Boss Rush, le premier boss apparaît immédiatement
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 0 && !boss->active && !boss->defeated) {
                boss->maxHealth = 60;
                boss_spawn(boss, WINDOW_WIDTH, 0);  // 0 = BOSS_TYPE_CELL
                enemy_manager_clear_all(enemyManager);
                bossCount = 1;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 0);
                }
            }
            
            // Mode Classique : boss apparaissent selon le score
            if (currentGameMode == GAME_MODE_CLASSIC && score >= 50 && score < 100 && !boss->active && !boss->defeated) {
                boss->maxHealth = 60;
                boss_spawn(boss, WINDOW_WIDTH, 0);  // 0 = BOSS_TYPE_CELL
                enemy_manager_clear_all(enemyManager);
                bossCount = 1;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 0);
                }
            }
            
            if (score >= 75 && !heartBonusSpawned && boss->defeated && !boss->active) {
                heartBonusSpawned = true;
                heartActive = true;
                heartX = WINDOW_WIDTH / 2 - 15;
                heartY = -30;
                
                heartTexture = sfTexture_createFromFile("assets/icons/heart.png", NULL);
                if (heartTexture) {
                    heartSprite = sfSprite_create();
                    sfSprite_setTexture(heartSprite, heartTexture, sfTrue);
                }
            }
            
            // Mode Boss Rush : Boss 2 après avoir battu le boss 1
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 1 && !boss->active) {
                boss->maxHealth = BOSS_MAX_HEALTH;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH, 1);  // 1 = BOSS_TYPE_PAIN
                enemy_manager_clear_all(enemyManager);
                bossCount = 2;
                bossesDefeated++;  // Incrémenter pour éviter le respawn
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 1);
                }
            }
            
            // Mode Classique : Boss 2 au score 100
            if (currentGameMode == GAME_MODE_CLASSIC && score >= 100 && score < 150 && !boss->active && bossCount < 2) {
                boss->maxHealth = 100;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH, 1);  // 1 = BOSS_TYPE_PAIN
                enemy_manager_clear_all(enemyManager);
                bossCount = 2;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 1);
                }
            }
            
            // Mode Classique : Boss 3 au score 150
            if (currentGameMode == GAME_MODE_CLASSIC && score >= 150 && !boss->active && bossCount < 3) {
                boss->maxHealth = 150;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH, 2);  // 2 = BOSS_TYPE_ADMIRALS
                enemy_manager_clear_all(enemyManager);
                bossCount = 3;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 2);
                }
            }
            
            // Mode Boss Rush : Boss Final après avoir battu 2 boss
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 2 && !boss->active) {
                boss->maxHealth = 200;  // PV augmentés pour le boss final
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH, 2);  // 2 = BOSS_TYPE_ADMIRALS (Les 3 Amiraux)
                enemy_manager_clear_all(enemyManager);
                bossCount = 3;
                bossesDefeated++;  // Incrémenter pour éviter le respawn
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager, 2);
                }
            }

            // Collisions boss/projectiles joueur
            if (boss->active) {
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (bulletManager->bullets[i].active) {
                        if (boss_check_hit(boss, bulletManager->bullets[i].x, bulletManager->bullets[i].y, BULLET_WIDTH)) {
                            bulletManager->bullets[i].active = false;
                            
                            sfColor hitColor = {255, 255, 100, 255};
                            particle_manager_spawn_explosion(particleManager, bulletManager->bullets[i].x, bulletManager->bullets[i].y, hitColor);
                            
                            // Vérifier si le boss vient d'être vaincu (health <= 0)
                            if (boss->health <= 0 && !boss->defeated) {
                                boss->defeated = true;
                                boss->active = false;
                                
                                // En mode Boss Rush, incrémenter le compteur
                                if (currentGameMode == GAME_MODE_BOSS) {
                                    bossesDefeated++;
                                    
                                    // Victoire après avoir battu les 4 boss
                                    if (bossesDefeated >= 4) {
                                        gameState = GAME_OVER;
                                    }
                                } else if (currentGameMode == GAME_MODE_BOSS_TRAINING) {
                                    // Mode entraînement : retour au menu après victoire
                                    gameState = GAME_OVER;
                                }
                                // Les boss ne donnent plus de points
                                
                                if (audioManager) {
                                    audio_manager_stop_boss_music(audioManager);
                                }
                                
                                sfColor bossExplosionColor = {255, 50, 255, 255};
                                for (int k = 0; k < 50; k++) {
                                    float explosionX = boss->x + (rand() % (int)BOSS_WIDTH);
                                    float explosionY = boss->y + (rand() % (int)BOSS_HEIGHT);
                                    particle_manager_spawn_explosion(particleManager, explosionX, explosionY, bossExplosionColor);
                                }
                            }
                        }
                    }
                }
            }

            // Collision joueur/ennemis (seulement en mode Classique)
            if (currentGameMode == GAME_MODE_CLASSIC && invincibilityTimer <= 0) {
                if (enemy_manager_check_player_collision(enemyManager, player->x, player->y, 40)) {
                    if (player->hasShield) {
                        player_set_shield(player, false);
                        powerupManager->activePowerups[POWERUP_SHIELD] = 0;
                        invincibilityTimer = INVINCIBILITY_TIME / 2;
                    } else {
                        lives--;
                        invincibilityTimer = INVINCIBILITY_TIME;
                        
                        if (audioManager) {
                            audio_manager_play_hit(audioManager);
                        }
                        
                        if (lives <= 0) {
                            gameState = GAME_OVER;
                            
                            if (audioManager) {
                                audio_manager_stop_boss_music(audioManager);
                            }
                        }
                    }
                }
            }

            // Collision joueur/projectiles boss
            if (invincibilityTimer <= 0 && boss->active) {
                if (boss_check_bullet_collision(boss, player->x, player->y, 40)) {
                    if (player->hasShield) {
                        player_set_shield(player, false);
                        powerupManager->activePowerups[POWERUP_SHIELD] = 0;
                        invincibilityTimer = INVINCIBILITY_TIME / 2;
                    } else {
                        lives--;
                        invincibilityTimer = INVINCIBILITY_TIME;
                        
                        if (audioManager) {
                            audio_manager_play_hit(audioManager);
                        }
                        
                        if (lives <= 0) {
                            gameState = GAME_OVER;
                            
                            if (audioManager) {
                                audio_manager_stop_boss_music(audioManager);
                            }
                        }
                    }
                }
            }

            // Collision joueur/power-ups
            PowerUpType collectedType;
            if (powerup_manager_check_collision(powerupManager, player->x, player->y, 40, &collectedType)) {
                
                if (collectedType == 0) { // POWERUP_SPEED
                    player_upgrade_speed(player);
                } else if (collectedType == 1) { // POWERUP_FIRE_RATE
                    player_upgrade_fire_rate(player);
                    if (baseShootCooldown > 10) baseShootCooldown -= 0.3f;  // Réduit encore moins, min 10
                } else if (collectedType == 2) { // POWERUP_TRIPLE_SHOT
                    powerupManager->activePowerups[POWERUP_TRIPLE_SHOT] = POWERUP_DURATION;
                } else if (collectedType == 3) { // POWERUP_SHIELD
                    player_set_shield(player, true);
                }
            }

            // Mise à jour coeur bonus
            if (heartActive) {
                heartY += 2.0f;
                
                if (heartSprite) {
                    sfVector2f heartPos = {heartX, heartY};
                    sfSprite_setPosition(heartSprite, heartPos);
                }
                
                float dx = (player->x + 20) - (heartX + 15);
                float dy = (player->y + 16) - (heartY + 15);
                float distance = sqrt(dx * dx + dy * dy);
                
                if (distance < 32) {
                    lives++;
                    heartActive = false;
                    
                    if (heartSprite) {
                        sfSprite_destroy(heartSprite);
                        heartSprite = NULL;
                    }
                    if (heartTexture) {
                        sfTexture_destroy(heartTexture);
                        heartTexture = NULL;
                    }
                }
                
                if (heartY > WINDOW_HEIGHT + 50) {
                    heartActive = false;
                    if (heartSprite) {
                        sfSprite_destroy(heartSprite);
                        heartSprite = NULL;
                    }
                    if (heartTexture) {
                        sfTexture_destroy(heartTexture);
                        heartTexture = NULL;
                    }
                }
            }

            if (invincibilityTimer > 0) {
                invincibilityTimer--;
            }
        }

        // Affichage
        sfRenderWindow_clear(window, (sfColor){0, 0, 0, 255});
        
        background_draw(background, window);
        
        if (gameState == GAME_PLAYING || gameState == GAME_PAUSED) {
            bullet_manager_draw(bulletManager, window);
            enemy_manager_draw(enemyManager, window);
            powerup_manager_draw(powerupManager, window);
            
            if (boss->active) {
                boss_draw(boss, window);
            }
            
            if (heartActive && heartSprite) {
                sfRenderWindow_drawSprite(window, heartSprite, NULL);
            }
            
            particle_manager_draw(particleManager, window);
            
            if (invincibilityTimer <= 0 || (invincibilityTimer / 10) % 2 == 0) {
                player_draw(player, window);
            }
            
            hud_update(hud, score, lives);
            hud_draw(hud, window, false, gameState == GAME_PAUSED, currentGameMode != GAME_MODE_BOSS_TRAINING);
            
            hud_draw_active_powerups(hud, window, powerupManager, player->speedLevel, 
                                    player->fireRateLevel, player->speed, shootCooldown, baseShootCooldown);
        }
        
        if (gameState == GAME_OVER) {
            int playTimeSeconds = gameTimeFrames / FPS;
            hud_update(hud, score, lives);
            hud_draw(hud, window, true, false, currentGameMode != GAME_MODE_BOSS_TRAINING);
            hud_draw_game_over_screen(hud, window, score, playTimeSeconds, player->speedLevel,
                                     player->fireRateLevel, player->speed, shootCooldown, baseShootCooldown, currentGameMode);
        }
        
        sfRenderWindow_display(window);
    }

    // Nettoyage
    if (heartSprite) sfSprite_destroy(heartSprite);
    if (heartTexture) sfTexture_destroy(heartTexture);
    boss_destroy(boss);
    audio_manager_destroy(audioManager);
    powerup_manager_destroy(powerupManager);
    background_destroy(background);
    particle_manager_destroy(particleManager);
    hud_destroy(hud);
    enemy_manager_destroy(enemyManager);
    bullet_manager_destroy(bulletManager);
    player_destroy(player);
    menu_destroy(menu);
    sfRenderWindow_destroy(window);

    printf("\n=== Fin de partie ===\n");
    return 0;
}
