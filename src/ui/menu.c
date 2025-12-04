/*
 * menu.c
 * Implémentation du menu principal
 */

#include "ui/menu.h"
#include <stdlib.h>
#include <stdio.h>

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
    sfText_setFillColor(menu->titleText, (sfColor){255, 255, 0, 255});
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
    }
    
    menu->selectedOption = 0;
    menu->state = MENU_STATE_MAIN;
    menu->selectedMode = GAME_MODE_CLASSIC;
    menu->selectedBoss = 0;  // 0 = aucun boss sélectionné
    
    return menu;
}

/*
 * Détruit le menu
 */
void menu_destroy(Menu* menu)
{
    if (!menu) return;
    
    if (menu->titleText) sfText_destroy(menu->titleText);
    for (int i = 0; i < 3; i++) {
        if (menu->optionTexts[i]) {
            sfText_destroy(menu->optionTexts[i]);
        }
    }
    if (menu->font) sfFont_destroy(menu->font);
    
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
    
    if (menu->state == MENU_STATE_MAIN) {
        // Dessiner le titre
        sfRenderWindow_drawText(window, menu->titleText, NULL);
        
        // Dessiner les options avec highlighting
        for (int i = 0; i < 4; i++) {
            if (i == menu->selectedOption) {
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 255, 0, 255});
                sfText_setStyle(menu->optionTexts[i], sfTextBold);
            } else {
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 255, 255, 255});
                sfText_setStyle(menu->optionTexts[i], sfTextRegular);
            }
            sfRenderWindow_drawText(window, menu->optionTexts[i], NULL);
        }
    }
    else if (menu->state == MENU_STATE_BOSS_SELECT) {
        // Titre de sélection de boss
        sfText_setString(menu->titleText, "CHOISIR UN BOSS");
        sfText_setPosition(menu->titleText, (sfVector2f){150, 100});
        sfRenderWindow_drawText(window, menu->titleText, NULL);
        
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
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 255, 0, 255});
                sfText_setStyle(menu->optionTexts[i], sfTextBold);
            } else {
                sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 255, 255, 255});
                sfText_setStyle(menu->optionTexts[i], sfTextRegular);
            }
            sfRenderWindow_drawText(window, menu->optionTexts[i], NULL);
        }
        
        // Restaurer le titre et les options originales pour la prochaine fois
        sfText_setString(menu->titleText, "SHOOT'EM UP");
        sfText_setPosition(menu->titleText, (sfVector2f){200, 100});
        
        // Restaurer les textes des options du menu principal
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
    
    // Instructions
    sfText* instructionText = sfText_create();
    sfText_setString(instructionText, "Fleches/ZS pour naviguer - ENTREE/ESPACE pour valider - ESC pour retour");
    sfText_setFont(instructionText, menu->font);
    sfText_setCharacterSize(instructionText, 16);
    sfText_setFillColor(instructionText, (sfColor){150, 150, 150, 255});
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
