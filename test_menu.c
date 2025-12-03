/*
 * Test du menu
 */

#include <SFML/Graphics.h>
#include <stdio.h>
#include "ui/menu.h"

int main(void)
{
    sfVideoMode mode = {800, 600, 32};
    sfRenderWindow* window = sfRenderWindow_create(mode, "Test Menu", sfResize | sfClose, NULL);
    sfRenderWindow_setFramerateLimit(window, 60);
    
    Menu* menu = menu_create();
    
    while (sfRenderWindow_isOpen(window) && !menu_is_playing(menu))
    {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
            
            menu_handle_input(menu, event);
            
            if (event.type == sfEvtKeyPressed && 
                event.key.code == sfKeyReturn && 
                menu->selectedOption == 2) {
                sfRenderWindow_close(window);
            }
        }
        
        sfRenderWindow_clear(window, (sfColor){0, 0, 0, 255});
        menu_draw(menu, window);
        sfRenderWindow_display(window);
    }
    
    if (menu_is_playing(menu)) {
        GameMode mode = menu_get_game_mode(menu);
        printf("Mode choisi : %s\n", mode == GAME_MODE_CLASSIC ? "CLASSIQUE" : "BOSS RUSH");
    }
    
    menu_destroy(menu);
    sfRenderWindow_destroy(window);
    
    return 0;
}
