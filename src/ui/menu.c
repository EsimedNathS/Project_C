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
        "QUITTER"
    };
    
    for (int i = 0; i < 3; i++) {
        menu->optionTexts[i] = sfText_create();
        sfText_setString(menu->optionTexts[i], options[i]);
        sfText_setFont(menu->optionTexts[i], menu->font);
        sfText_setCharacterSize(menu->optionTexts[i], 30);
        sfText_setPosition(menu->optionTexts[i], (sfVector2f){250, 250 + i * 60});
    }
    
    menu->selectedOption = 0;
    menu->state = MENU_STATE_MAIN;
    menu->selectedMode = GAME_MODE_CLASSIC;
    
    printf("Menu créé avec succès\n");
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
    if (!menu || menu->state != MENU_STATE_MAIN) return;
    
    if (event.type == sfEvtKeyPressed) {
        switch (event.key.code) {
            case sfKeyUp:
            case sfKeyZ:
                menu->selectedOption--;
                if (menu->selectedOption < 0) menu->selectedOption = 2;
                printf("Option sélectionnée : %d\n", menu->selectedOption);
                break;
                
            case sfKeyDown:
            case sfKeyS:
                menu->selectedOption++;
                if (menu->selectedOption > 2) menu->selectedOption = 0;
                printf("Option sélectionnée : %d\n", menu->selectedOption);
                break;
                
            case sfKeyReturn:
            case sfKeySpace:
                if (menu->selectedOption == 0) {
                    // Mode classique
                    menu->selectedMode = GAME_MODE_CLASSIC;
                    menu->state = MENU_STATE_PLAYING;
                    printf("🎮 Démarrage du mode CLASSIQUE\n");
                } else if (menu->selectedOption == 1) {
                    // Mode boss rush
                    menu->selectedMode = GAME_MODE_BOSS;
                    menu->state = MENU_STATE_PLAYING;
                    printf("🎮 Démarrage du mode BOSS RUSH\n");
                } else {
                    // Quitter -> géré dans main.c
                    printf("Quitter le jeu\n");
                }
                break;
                
            default:
                break;
        }
    }
}

/*
 * Dessine le menu
 */
void menu_draw(Menu* menu, sfRenderWindow* window)
{
    if (!menu || menu->state != MENU_STATE_MAIN) return;
    
    // Dessiner le titre
    sfRenderWindow_drawText(window, menu->titleText, NULL);
    
    // Dessiner les options avec highlighting
    for (int i = 0; i < 3; i++) {
        if (i == menu->selectedOption) {
            sfText_setFillColor(menu->optionTexts[i], (sfColor){255, 255, 0, 255});
            sfText_setStyle(menu->optionTexts[i], sfTextBold);
        } else {
            sfText_setFillColor(menu->optionTexts[i], (sfColor){200, 200, 200, 255});
            sfText_setStyle(menu->optionTexts[i], sfTextRegular);
        }
        sfRenderWindow_drawText(window, menu->optionTexts[i], NULL);
    }
    
    // Instructions
    sfText* instructionText = sfText_create();
    sfText_setString(instructionText, "Fleches/ZS pour naviguer - ENTREE/ESPACE pour valider");
    sfText_setFont(instructionText, menu->font);
    sfText_setCharacterSize(instructionText, 16);
    sfText_setFillColor(instructionText, (sfColor){150, 150, 150, 255});
    sfText_setPosition(instructionText, (sfVector2f){150, 500});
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
