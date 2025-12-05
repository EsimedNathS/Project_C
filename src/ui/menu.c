/*
 * menu.c
 * Implémentation du menu principal
 */

#include "ui/menu.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

/*
 * Crée le menu
 */
Menu* menu_create(void)
{
    Menu* menu = malloc(sizeof(Menu));
    if (!menu) {
        printf("Erreur : Impossible d'allouer le menu\n");
        return NULL;
    }
    
    // Charger la police (on utilise une police système)
    menu->font = sfFont_createFromFile("/System/Library/Fonts/Supplemental/Arial.ttf");
    if (!menu->font) {
        printf("Erreur : Impossible de charger la police\n");
        free(menu);
        return NULL;
    }
    
    // Créer le titre
    menu->titleText = sfText_create();
    sfText_setString(menu->titleText, "SHOOT'EM UP");
    sfText_setFont(menu->titleText, menu->font);
    sfText_setCharacterSize(menu->titleText, 60);
    sfText_setFillColor(menu->titleText, (sfColor){255, 215, 0, 255}); // Or
    sfText_setOutlineColor(menu->titleText, (sfColor){139, 69, 19, 255}); // Contour marron
    sfText_setOutlineThickness(menu->titleText, 3);
    sfText_setPosition(menu->titleText, (sfVector2f){200, 100});
    
    // Créer les options
    const char* options[] = {
        "MODE CLASSIQUE",
        "MODE BOSS RUSH",
        "ENTRAINEMENT BOSS",
        "QUITTER",
        ""  // Pour avoir 5 éléments
    };
    
    for (int i = 0; i < 5; i++) {
        menu->optionTexts[i] = sfText_create();
        sfText_setString(menu->optionTexts[i], options[i]);
        sfText_setFont(menu->optionTexts[i], menu->font);
        sfText_setCharacterSize(menu->optionTexts[i], 30);
        sfText_setPosition(menu->optionTexts[i], (sfVector2f){220, 250 + i * 60});
        menu->pulseScale[i] = 1.0f;
    }
    
    menu->selectedOption = 0;
    menu->state = MENU_STATE_MAIN;
    menu->selectedMode = GAME_MODE_CLASSIC;
    menu->selectedBoss = 0;
    menu->animationTime = 0;
    
    // Créer le fond dégradé
    menu->background = sfRectangleShape_create();
    sfRectangleShape_setSize(menu->background, (sfVector2f){800, 600});
    sfRectangleShape_setFillColor(menu->background, (sfColor){10, 10, 30, 255});
    
    // Créer les particules décoratives
    menu->particleCount = 50;
    for (int i = 0; i < 50; i++) {
        menu->particles[i] = sfCircleShape_create();
        float radius = 1.0f + (rand() % 3);
        sfCircleShape_setRadius(menu->particles[i], radius);
        sfCircleShape_setFillColor(menu->particles[i], (sfColor){
            100 + rand() % 156, 
            100 + rand() % 156, 
            200 + rand() % 56, 
            150 + rand() % 106
        });
        sfCircleShape_setPosition(menu->particles[i], (sfVector2f){
            rand() % 800, 
            rand() % 600
        });
    }
    
    return menu;
}

/*
 * Détruit le menu
 */
void menu_destroy(Menu* menu)
{
    if (!menu) return;
    
    if (menu->titleText) sfText_destroy(menu->titleText);
    for (int i = 0; i < 5; i++) {
        if (menu->optionTexts[i]) {
            sfText_destroy(menu->optionTexts[i]);
        }
    }
    if (menu->font) sfFont_destroy(menu->font);
    if (menu->background) sfRectangleShape_destroy(menu->background);
    
    for (int i = 0; i < 50; i++) {
        if (menu->particles[i]) {
            sfCircleShape_destroy(menu->particles[i]);
        }
    }
    
    free(menu);
}

/*
 * Gère les entrées du menu
 */
void menu_handle_input(Menu* menu, sfEvent event)
{
    if (!menu) return;
    
    if (event.type == sfEvtKeyPressed) {
        // Menu principal
        if (menu->state == MENU_STATE_MAIN) {
            switch (event.key.code) {
                case sfKeyUp:
                case sfKeyZ:
                    menu->selectedOption--;
                    if (menu->selectedOption < 0) menu->selectedOption = 3;
                    break;
                    
                case sfKeyDown:
                case sfKeyS:
                    menu->selectedOption++;
                    if (menu->selectedOption > 3) menu->selectedOption = 0;
                    break;
                    
                case sfKeyReturn:
                case sfKeySpace:
                    if (menu->selectedOption == 0) {
                        menu->selectedMode = GAME_MODE_CLASSIC;
                        menu->state = MENU_STATE_PLAYING;
                    } else if (menu->selectedOption == 1) {
                        menu->selectedMode = GAME_MODE_BOSS;
                        menu->state = MENU_STATE_PLAYING;
                    } else if (menu->selectedOption == 2) {
                        // Aller à la sélection de boss
                        menu->state = MENU_STATE_BOSS_SELECT;
                        menu->selectedOption = 0;
                    }
                    // Option 3 = Quitter (géré dans main.c)
                    break;
                    
                default:
                    break;
            }
        }
        // Menu de sélection de boss
        else if (menu->state == MENU_STATE_BOSS_SELECT) {
            switch (event.key.code) {
                case sfKeyUp:
                case sfKeyZ:
                    menu->selectedOption--;
                    if (menu->selectedOption < 0) menu->selectedOption = 3;
                    break;
                    
                case sfKeyDown:
                case sfKeyS:
                    menu->selectedOption++;
                    if (menu->selectedOption > 3) menu->selectedOption = 0;
                    break;
                    
                case sfKeyReturn:
                case sfKeySpace:
                    if (menu->selectedOption < 3) {
                        // Boss 1, 2 ou 3
                        menu->selectedBoss = menu->selectedOption + 1;
                        menu->selectedMode = GAME_MODE_BOSS_TRAINING;
                        menu->state = MENU_STATE_PLAYING;
                    } else {
                        // Retour
                        menu->state = MENU_STATE_MAIN;
                        menu->selectedOption = 0;
                    }
                    break;
                    
                case sfKeyEscape:
                    // Retour au menu principal
                    menu->state = MENU_STATE_MAIN;
                    menu->selectedOption = 0;
                    break;
                    
                default:
                    break;
            }
        }
    }
}

/*
 * Dessine le menu
 */
void menu_draw(Menu* menu, sfRenderWindow* window)
{
    if (!menu) return;
    
    // Mettre à jour le temps d'animation
    menu->animationTime += 0.016f; // ~60 FPS
    
    // Dessiner le fond dégradé
    sfRenderWindow_drawRectangleShape(window, menu->background, NULL);
    
    // Animer et dessiner les particules
    for (int i = 0; i < menu->particleCount; i++) {
        sfVector2f pos = sfCircleShape_getPosition(menu->particles[i]);
        pos.y += 0.5f + (i % 3) * 0.3f;
        if (pos.y > 600) pos.y = -10;
        sfCircleShape_setPosition(menu->particles[i], pos);
        
        // Effet de scintillement
        sfColor color = sfCircleShape_getFillColor(menu->particles[i]);
        color.a = 100 + (sin(menu->animationTime * 2 + i) + 1) * 77;
        sfCircleShape_setFillColor(menu->particles[i], color);
        
        sfRenderWindow_drawCircleShape(window, menu->particles[i], NULL);
    }
    
    // Changer le titre selon l'état du menu
    if (menu->state == MENU_STATE_BOSS_SELECT) {
        sfText_setString(menu->titleText, "CHOISIR UN BOSS");
        sfText_setPosition(menu->titleText, (sfVector2f){150, 100});
    } else {
        sfText_setString(menu->titleText, "SHOOT'EM UP");
        sfText_setPosition(menu->titleText, (sfVector2f){200, 100});
    }
    
    // Animer le titre avec effet de pulsation
    float titleScale = 1.0f + sin(menu->animationTime * 2) * 0.05f;
    sfText_setScale(menu->titleText, (sfVector2f){titleScale, titleScale});
    
    // Effet d'ombre pour le titre
    sfText* shadowTitle = sfText_copy(menu->titleText);
    sfText_setFillColor(shadowTitle, (sfColor){0, 0, 0, 180});
    sfText_setOutlineThickness(shadowTitle, 0);
    sfVector2f titlePos = sfText_getPosition(menu->titleText);
    sfText_setPosition(shadowTitle, (sfVector2f){titlePos.x + 3, titlePos.y + 3});
    sfRenderWindow_drawText(window, shadowTitle, NULL);
    sfText_destroy(shadowTitle);
    
    // Dessiner le titre
    sfRenderWindow_drawText(window, menu->titleText, NULL);
    
    if (menu->state == MENU_STATE_MAIN) {
        // Dessiner les options avec animations
        for (int i = 0; i < 4; i++) {
            // Animation de pulsation pour l'option sélectionnée
            if (i == menu->selectedOption) {
                menu->pulseScale[i] += (1.15f - menu->pulseScale[i]) * 0.2f;
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 215, 0, 255}); // Or
                sfText_setOutlineColor(menu->optionTexts[i], (sfColor){255, 140, 0, 255}); // Orange
                sfText_setOutlineThickness(menu->optionTexts[i], 2);
                sfText_setStyle(menu->optionTexts[i], sfTextBold);
            } else {
                menu->pulseScale[i] += (1.0f - menu->pulseScale[i]) * 0.2f;
                sfText_setFillColor(menu->optionTexts[i], (sfColor){200, 200, 220, 255});
                sfText_setOutlineThickness(menu->optionTexts[i], 0);
                sfText_setStyle(menu->optionTexts[i], sfTextRegular);
            }
            
            sfText_setScale(menu->optionTexts[i], (sfVector2f){menu->pulseScale[i], menu->pulseScale[i]});
            
            // Ombre pour chaque option
            sfText* shadow = sfText_copy(menu->optionTexts[i]);
            sfText_setFillColor(shadow, (sfColor){0, 0, 0, 150});
            sfText_setOutlineThickness(shadow, 0);
            sfVector2f optPos = sfText_getPosition(menu->optionTexts[i]);
            sfText_setPosition(shadow, (sfVector2f){optPos.x + 2, optPos.y + 2});
            sfRenderWindow_drawText(window, shadow, NULL);
            sfText_destroy(shadow);
            
            sfRenderWindow_drawText(window, menu->optionTexts[i], NULL);
        }
    }
    else if (menu->state == MENU_STATE_BOSS_SELECT) {
        // Options de boss
        const char* bossOptions[] = {
            "BOSS 1 - Cell Forme 1",
            "BOSS 2 - Pain",
            "BOSS 3 - Les 3 Amiraux",
            "RETOUR"
        };
        
        for (int i = 0; i < 4; i++) {
            sfText_setString(menu->optionTexts[i], bossOptions[i]);
            sfText_setPosition(menu->optionTexts[i], (sfVector2f){180, 220 + i * 60});
            
            if (i == menu->selectedOption) {
                menu->pulseScale[i] += (1.15f - menu->pulseScale[i]) * 0.2f;
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 50, 50, 255}); // Rouge pour boss
                sfText_setOutlineColor(menu->optionTexts[i], (sfColor){139, 0, 0, 255});
                sfText_setOutlineThickness(menu->optionTexts[i], 2);
                sfText_setStyle(menu->optionTexts[i], sfTextBold);
            } else {
                menu->pulseScale[i] += (1.0f - menu->pulseScale[i]) * 0.2f;
                sfText_setFillColor(menu->optionTexts[i], (sfColor){200, 200, 220, 255});
                sfText_setOutlineThickness(menu->optionTexts[i], 0);
                sfText_setStyle(menu->optionTexts[i], sfTextRegular);
            }
            
            sfText_setScale(menu->optionTexts[i], (sfVector2f){menu->pulseScale[i], menu->pulseScale[i]});
            
            // Ombre
            sfText* shadow = sfText_copy(menu->optionTexts[i]);
            sfText_setFillColor(shadow, (sfColor){0, 0, 0, 150});
            sfText_setOutlineThickness(shadow, 0);
            sfVector2f optPos = sfText_getPosition(menu->optionTexts[i]);
            sfText_setPosition(shadow, (sfVector2f){optPos.x + 2, optPos.y + 2});
            sfRenderWindow_drawText(window, shadow, NULL);
            sfText_destroy(shadow);
            
            sfRenderWindow_drawText(window, menu->optionTexts[i], NULL);
        }
        
        // Restaurer les textes des options du menu principal pour la prochaine fois
        const char* mainOptions[] = {
            "Mode Classique",
            "Boss Rush",
            "Entrainement Boss",
            "Quitter"
        };
        for (int i = 0; i < 4; i++) {
            sfText_setString(menu->optionTexts[i], mainOptions[i]);
            sfText_setPosition(menu->optionTexts[i], (sfVector2f){250, 220 + i * 60});
        }
    }
    
    // Instructions avec effet de transparence
    sfText* instructionText = sfText_create();
    sfText_setString(instructionText, "Fleches/ZS pour naviguer - ENTREE/ESPACE pour valider - ESC pour retour");
    sfText_setFont(instructionText, menu->font);
    sfText_setCharacterSize(instructionText, 16);
    int alpha = 150 + sin(menu->animationTime * 3) * 50;
    sfText_setFillColor(instructionText, (sfColor){180, 180, 200, alpha});
    sfText_setPosition(instructionText, (sfVector2f){100, 520});
    sfRenderWindow_drawText(window, instructionText, NULL);
    sfText_destroy(instructionText);
}

/*
 * Vérifie si on est en jeu
 */
bool menu_is_playing(Menu* menu)
{
    return menu && menu->state == MENU_STATE_PLAYING;
}

/*
 * Récupère le mode de jeu sélectionné
 */
GameMode menu_get_game_mode(Menu* menu)
{
    return menu ? menu->selectedMode : GAME_MODE_CLASSIC;
}

/*
 * Réinitialise l'état du menu
 */
void menu_set_state(Menu* menu, MenuState state)
{    
    if (!menu) return;
    menu->state = state;
    menu->selectedOption = 0;
    
    // Réinitialiser selectedBoss et selectedMode quand on retourne au menu principal
    if (state == MENU_STATE_MAIN) {
        menu->selectedBoss = 0;
        menu->selectedMode = GAME_MODE_CLASSIC;  // Réinitialiser le mode
    }
}

/*
 * Récupère le boss sélectionné
 */
int menu_get_selected_boss(Menu* menu)
{
    return menu ? menu->selectedBoss : 1;
}
