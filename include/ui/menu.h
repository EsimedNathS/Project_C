/*
 * menu.h
 * Menu principal du jeu
 */

#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.h>
#include <stdbool.h>

// Types de menu
typedef enum {
    MENU_STATE_MAIN,      // Menu principal
    MENU_STATE_MODE,      // Sélection du mode
    MENU_STATE_PLAYING    // En jeu
} MenuState;

// Mode de jeu
typedef enum {
    GAME_MODE_CLASSIC,    // Mode classique
    GAME_MODE_BOSS        // Mode boss rush
} GameMode;

// Structure du menu
typedef struct {
    sfFont* font;
    sfText* titleText;
    sfText* optionTexts[3];  // Options de menu
    int selectedOption;
    MenuState state;
    GameMode selectedMode;
} Menu;

// Fonctions du menu
Menu* menu_create(void);
void menu_destroy(Menu* menu);
void menu_handle_input(Menu* menu, sfEvent event);
void menu_draw(Menu* menu, sfRenderWindow* window);
bool menu_is_playing(Menu* menu);
GameMode menu_get_game_mode(Menu* menu);

#endif // MENU_H
