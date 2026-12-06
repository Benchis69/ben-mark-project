#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <SDL3/SDL.h>

#include "start-screen.h"

#define ESC_MENU_BUTTONS_AMOUNT 5

typedef struct {
    //Player *player;
    SDL_FRect player;
    
    SDL_FRect esc_menu;
    SDL_Color esc_menu_color;
    Button esc_menu_buttons[ESC_MENU_BUTTONS_AMOUNT];
    SDL_Color esc_button_color;
    SDL_Color esc_text_color;

    bool escape;

    SDL_Texture *background;
} Game_Window;

Screen_State load_game_window(SDL_Renderer *renderer, SDL_Window *window, Game_Window *game_window, TTF_Font *font, TTF_Font *header_font, bool *left_click, SDL_Event *event );
void free_game_window(Game_Window *game_window);

#endif // GAME_WINDOW_H
