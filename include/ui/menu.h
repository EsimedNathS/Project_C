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
    MENU_STATE_BOSS_SELECT, // Sélection d'un boss à affronter
    MENU_STATE_PLAYING    // En jeu
} MenuState;

// Mode de jeu
typedef enum {
    GAME_MODE_CLASSIC,    // Mode classique
    GAME_MODE_BOSS,       // Mode boss rush
    GAME_MODE_BOSS_TRAINING // Mode entraînement boss
} GameMode;

// Structure du menu
typedef struct {
    sfFont* font;
    sfText* titleText;
    sfText* optionTexts[5];  // Plus d'options pour les boss
    int selectedOption;
    MenuState state;
    GameMode selectedMode;
    int selectedBoss;  // Quel boss est sélectionné (1-4)
    
    // Animations et effets visuels
    float animationTime;     // Temps pour les animations
    float pulseScale[5];     // Échelle de pulsation pour chaque option
    sfRectangleShape* background; // Fond dégradé
    sfCircleShape* particles[50]; // Particules décoratives
    int particleCount;
} Menu;

// Fonctions du menu
Menu* menu_create(void);
void menu_destroy(Menu* menu);
void menu_handle_input(Menu* menu, sfEvent event);
void menu_draw(Menu* menu, sfRenderWindow* window);
bool menu_is_playing(Menu* menu);
GameMode menu_get_game_mode(Menu* menu);
void menu_set_state(Menu* menu, MenuState state);
int menu_get_selected_boss(Menu* menu);

#endif // MENU_H
