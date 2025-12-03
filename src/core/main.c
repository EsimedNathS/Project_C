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

    printf("=== Shoot'Em Up - Dragon Ball Cell Edition ===\n");
    printf("Fenêtre créée avec succès !\n");
    printf("Dimensions : %dx%d pixels\n\n", WINDOW_WIDTH, WINDOW_HEIGHT);

    // Créer le menu
    Menu* menu = menu_create();
    if (!menu) {
        printf("Erreur : Impossible de créer le menu\n");
        sfRenderWindow_destroy(window);
        return 1;
    }
    
    GameMode currentGameMode = GAME_MODE_CLASSIC;
    
    // Boucle du menu
    while (sfRenderWindow_isOpen(window) && !menu_is_playing(menu))
    {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
            
            menu_handle_input(menu, event);
            
            // Si l'utilisateur a choisi "Quitter"
            if (event.type == sfEvtKeyPressed && 
                event.key.code == sfKeyReturn && 
                menu->selectedOption == 2) {
                sfRenderWindow_close(window);
            }
        }
        
        // Dessiner le menu
        sfRenderWindow_clear(window, (sfColor){0, 0, 0, 255});
        menu_draw(menu, window);
        sfRenderWindow_display(window);
    }
    
    // Récupérer le mode choisi
    if (menu_is_playing(menu)) {
        currentGameMode = menu_get_game_mode(menu);
        printf("🎮 Mode sélectionné : %s\n\n", 
               currentGameMode == GAME_MODE_CLASSIC ? "CLASSIQUE" : "BOSS RUSH");
    }
    
    // Si la fenêtre est fermée, quitter
    if (!sfRenderWindow_isOpen(window)) {
        menu_destroy(menu);
        sfRenderWindow_destroy(window);
        return 0;
    }

    printf("🎮 Contrôles :\n");
    printf("  - Flèches directionnelles OU ZQSD : Déplacer le vaisseau\n");
    printf("  - ESPACE : Tirer\n");
    printf("  - M : Activer/Désactiver les sons\n");
    printf("  - TAB : Pause\n");
    printf("  - ESC : Quitter le jeu\n\n");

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
    
    // Compteur de boss pour le mode Boss Rush
    int bossCount = 0;
    int bossesDefeated = 0;  // Nombre de boss battus (pour mode Boss Rush)
    int enemySpawnCooldown = 0;  // Cooldown entre les spawns d'ennemis

    // Boucle principale du jeu
    while (sfRenderWindow_isOpen(window))
    {
        // Gestion des événements
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);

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
                
                if (event.key.code == sfKeyN && (gameState == GAME_PAUSED || gameState == GAME_OVER)) {
                    score = 0;
                    lives = INITIAL_LIVES;
                    gameState = GAME_PLAYING;
                    invincibilityTimer = 0;
                    gameTimeFrames = 0;
                    heartBonusSpawned = false;
                    heartActive = false;
                    bossCount = 0;
                    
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
                    
                    printf("\n🔄 Nouveau jeu !\n");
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
                bullet_manager_shoot(bulletManager, player->x + 17, player->y);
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
                        
                        if (rand() % 100 < 15) {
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
            // En mode Boss Rush, le premier boss apparaît immédiatement
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 0 && !boss->active && !boss->defeated) {
                boss->maxHealth = 60;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("⚠️ BOSS 1 APPARAÎT ! (1/4) ⚠️\n");
                bossCount = 1;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
                }
            }
            
            // Mode Classique : boss apparaissent selon le score
            if (currentGameMode == GAME_MODE_CLASSIC && score >= 50 && score < 100 && !boss->active && !boss->defeated) {
                boss->maxHealth = 60;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("⚠️ BOSS 1 APPARAÎT ! (50 points) ⚠️\n");
                bossCount = 1;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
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
                    printf("💖 Coeur bonus apparaît !\n");
                }
            }
            
            // Mode Boss Rush : Boss 2 après avoir battu le boss 1
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 1 && !boss->active && boss->defeated) {
                boss->maxHealth = BOSS_MAX_HEALTH;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("🔥 BOSS 2 APPARAÎT ! (2/4) 🔥\n");
                bossCount = 2;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
                }
            }
            
            // Mode Classique : Boss 2 au score 100
            if (currentGameMode == GAME_MODE_CLASSIC && score >= 100 && score < 150 && !boss->active && boss->defeated) {
                boss->maxHealth = BOSS_MAX_HEALTH;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("🔥 BOSS 2 APPARAÎT ! (100 points) 🔥\n");
                bossCount = 2;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
                }
            }
            
            // Mode Boss Rush : Boss 3 après avoir battu 2 boss
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 2 && !boss->active && boss->defeated) {
                boss->maxHealth = BOSS_MAX_HEALTH + 50;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("💀 BOSS 3 APPARAÎT ! (3/4) 💀\n");
                bossCount = 3;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
                }
            }
            
            // Mode Boss Rush : Boss Final après avoir battu 3 boss
            if (currentGameMode == GAME_MODE_BOSS && bossesDefeated == 3 && !boss->active && boss->defeated) {
                boss->maxHealth = BOSS_MAX_HEALTH + 100;
                boss->defeated = false;
                boss_spawn(boss, WINDOW_WIDTH);
                enemy_manager_clear_all(enemyManager);
                printf("👹 BOSS FINAL APPARAÎT ! (4/4) 👹\n");
                bossCount = 4;
                
                if (audioManager) {
                    audio_manager_play_boss_music(audioManager);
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
                            
                            // Vérifier si le boss vient d'être vaincu
                            if (boss->defeated && boss->health <= 0) {
                                printf("💥 BOSS VAINCU ! La voie est libre !\n");
                                
                                // En mode Boss Rush, incrémenter le compteur
                                if (currentGameMode == GAME_MODE_BOSS) {
                                    bossesDefeated++;
                                    printf("✅ Boss %d battu ! (%d/4)\n", bossCount, bossesDefeated);
                                    
                                    // Victoire après avoir battu les 4 boss
                                    if (bossesDefeated >= 4) {
                                        gameState = GAME_OVER;
                                        printf("\n🏆 VICTOIRE ! Tous les boss sont battus ! 🏆\n");
                                    }
                                } else {
                                    // En mode Classique, donner des points
                                    score += 20;
                                }
                                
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
                        player->hasShield = false;
                        printf("🛡️ Bouclier détruit !\n");
                        invincibilityTimer = INVINCIBILITY_TIME / 2;
                    } else {
                        lives--;
                        printf("🔥 Touché par un ennemi ! Vies restantes : %d\n", lives);
                        invincibilityTimer = INVINCIBILITY_TIME;
                        
                        if (audioManager) {
                            audio_manager_play_hit(audioManager);
                        }
                        
                        if (lives <= 0) {
                            gameState = GAME_OVER;
                            printf("\n💀 GAME OVER ! Score final : %d\n", score);
                            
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
                        player->hasShield = false;
                        printf("🛡️ Bouclier détruit par le boss !\n");
                        invincibilityTimer = INVINCIBILITY_TIME / 2;
                    } else {
                        lives--;
                        printf("🔥 Touché par le boss ! Vies restantes : %d\n", lives);
                        invincibilityTimer = INVINCIBILITY_TIME;
                        
                        if (audioManager) {
                            audio_manager_play_hit(audioManager);
                        }
                        
                        if (lives <= 0) {
                            gameState = GAME_OVER;
                            printf("\n💀 GAME OVER ! Score final : %d\n", score);
                            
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
                printf("Power-up collecté : %d\n", collectedType);
                
                if (collectedType == 0) { // POWERUP_SPEED
                    player_upgrade_speed(player);
                } else if (collectedType == 1) { // POWERUP_FIRE_RATE
                    player_upgrade_fire_rate(player);
                    if (baseShootCooldown > 5) baseShootCooldown -= 2;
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
                    printf("💖 Vie bonus collectée ! Vies : %d\n", lives);
                    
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
            hud_draw(hud, window, false, gameState == GAME_PAUSED);
            
            int playTimeSeconds = gameTimeFrames / FPS;
            hud_draw_active_powerups(hud, window, powerupManager, player->speedLevel, 
                                    player->fireRateLevel, player->speed, shootCooldown, baseShootCooldown);
        }
        
        if (gameState == GAME_OVER) {
            int playTimeSeconds = gameTimeFrames / FPS;
            hud_update(hud, score, lives);
            hud_draw(hud, window, true, false);
            hud_draw_game_over_screen(hud, window, score, playTimeSeconds, player->speedLevel,
                                     player->fireRateLevel, player->speed, shootCooldown, baseShootCooldown);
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
    printf("🎯 Score final : %d ennemis détruits\n", score);
    printf("💖 Vies restantes : %d\n", lives);
    printf("🏆 Boss vaincus : %d\n", bossCount);
    printf("Fermeture du jeu. À bientôt !\n");
    return 0;
}
