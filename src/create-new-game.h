#ifndef BEN_MARK_PROJECT_CREATE_NEW_GAME_H
#define BEN_MARK_PROJECT_CREATE_NEW_GAME_H
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "layout.h"
#include "start-screen.h"
#include "mouse-click-logic.h"
#include "text-input.h"

typedef enum {
    EASY,
    STANDARD,
    HARD,
    DIFFICULTY_COUNT
} Difficulty;

typedef enum {
    ENGLAND,
    CHINA,
    NETHERLANDS,
    SPAIN,
    OTTOMAN,
    NATION_COUNT
} Nation;

typedef enum {
    ENTER_NAME,
    ENTER_NATION,
    ENTER_DIFFICULTY
} Create_Game_State;

typedef struct {
    SDL_Texture *background;
    SDL_FRect rect;
    Text_Input name_input;
    Difficulty difficulty;
    Nation player_nation;
    Difficulty player_difficulty;
    Button next_button;
    Button previous_button;
    Button nation_buttons[NATION_COUNT];
    Button difficulty_buttons[DIFFICULTY_COUNT];
    SDL_Color button_color;
    SDL_Color menu_color;
    SDL_Color text_color;
    Create_Game_State state;
} Create_New_Game;

    Screen_State load_create_new_game(SDL_Renderer *renderer, SDL_Window *window, Create_New_Game *create_new_game, TTF_Font *font, bool *left_click, Text_Input **active_input);


#endif //BEN_MARK_PROJECT_CREATE_NEW_GAME_H
