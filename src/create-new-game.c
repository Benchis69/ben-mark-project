#include <SDL3/SDL.h>
#include <stdlib.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "layout.h"
#include "start-screen.h"
#include "mouse-click-logic.h"
#include "create-new-game.h"
#include "ppm-to-texture.h"

Screen_State load_create_new_game(SDL_Renderer *renderer, SDL_Window *window, Create_New_Game *create_new_game, TTF_Font *font, bool *left_click, Text_Input **active_input) {
    
    if (!create_new_game->background) {
        create_new_game->background = load_ppm_texture("./images/load-menu-background.ppm", renderer);
        if (!create_new_game->background) {
            SDL_Log("Could not load background image!");
            return ERROR;
        }
    }
    float w = 0, h = 0;

    //Initialize State of the Menu which is ENTER_NAME
    
    create_new_game->state = ENTER_NAME;
    
    //Draw Background

    SDL_GetTextureSize(create_new_game->background, &w, &h);

    SDL_FRect bck_rect = {.x = 0, .y = 0, .w = w, .h = h};
    SDL_RenderTexture(renderer, create_new_game->background, NULL, &bck_rect);

    //Set Color for Menu and Buttons

    create_new_game->menu_color = (SDL_Color){0, 0, 0, 128};
    create_new_game->button_color = (SDL_Color){255, 255, 255, 255};
    SDL_Color button_hover_color = {0, 0, 0, 255};
    create_new_game->text_color = (SDL_Color){0, 0, 0, 255};
    SDL_Color text_hover_color = {255, 255, 255, 255};

    //Draw Buttons

    int sw, sh;
    SDL_GetWindowSize(window, &sw, &sh);

    SDL_FRect bound = layout_anchor(bck_rect, ANCHOR_CENTER_TOP, sw/2, 2.5*sh/3, 0, sh/7);
    create_new_game->rect = layout_anchor(bound, ANCHOR_CENTER_TOP, sw/2, 2*sh/3, 0, 0);
    SDL_FRect previous_button_rect = layout_anchor(bound, ANCHOR_BOTTOM_LEFT, sw/7, sh/9, 0, 0);
    SDL_FRect next_button_rect = layout_anchor(bound, ANCHOR_BOTTOM_RIGHT, sw/7, sh/9, 0, 0);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, create_new_game->menu_color.r, create_new_game->menu_color.g, create_new_game->menu_color.b, create_new_game->menu_color.a);
    SDL_RenderFillRect(renderer, &create_new_game->rect);

    const char *title = "";

    switch (create_new_game->state) {
        case ENTER_NAME: {
            title = "Enter your name!";
        } break;
        case ENTER_NATION: {
            title = "Choose your nation!";
        } break;
        case ENTER_DIFFICULTY: {
            title = "Choose your difficulty!";
        } break;
    }

    int tw, th;
    TTF_GetStringSize(font, title, 0, &tw, &th);

    float bar_h = th + 2 * sh/50;
    SDL_FRect bar = layout_anchor(create_new_game->rect, ANCHOR_CENTER_TOP, create_new_game->rect.w, bar_h, 0, 0);
    SDL_FRect title_rect = layout_anchor(bar, ANCHOR_CENTER, tw, th, 0, 0 );
    SDL_SetRenderDrawColor(renderer, create_new_game->button_color.r, create_new_game->button_color.g, create_new_game->button_color.b, create_new_game->button_color.a);
    SDL_RenderFillRect(renderer, &bar);

    render_text(renderer, font, title, title_rect.x, title_rect.y, create_new_game->text_color, 1.0f);

    switch (create_new_game->state) {
        case ENTER_NAME: {
            *active_input = &create_new_game->name_input;
            float field_w = create_new_game->rect.w * 0.8f;
            float field_h = th + 2 * sh/50;
            SDL_FRect input_rect = layout_anchor(create_new_game->rect, ANCHOR_CENTER, field_w, field_h, 0, 0);
            SDL_RenderFillRect(renderer, &input_rect);
            float pad = sh/50;
            render_text(renderer, font, create_new_game->name_input.text, input_rect.x + pad, input_rect.y + (input_rect.h - th) / 2.0f, create_new_game->text_color, 1.0f);
        } break;
    }

    create_new_game->previous_button = (Button) {previous_button_rect.x, previous_button_rect.y, previous_button_rect.w, previous_button_rect.h, create_new_game->button_color, create_new_game->text_color, "Previous"};
    
    if (checkMouse(create_new_game->previous_button.x, create_new_game->previous_button.y, create_new_game->previous_button.w, create_new_game->previous_button.h)) {
        create_new_game->previous_button.color = button_hover_color;
        create_new_game->previous_button.text_color = text_hover_color;
        if (*left_click) {
            *left_click = false;
            *active_input = nullptr;
            return PLAY;
        }
    }

    render_button(renderer, create_new_game->previous_button, font);

    create_new_game->next_button = (Button) {next_button_rect.x, next_button_rect.y, next_button_rect.w, next_button_rect.h, create_new_game->button_color, create_new_game->text_color, "Next"};
    
    if (checkMouse(create_new_game->next_button.x, create_new_game->next_button.y, create_new_game->next_button.w, create_new_game->next_button.h)) {
        create_new_game->next_button.color = button_hover_color;
        create_new_game->next_button.text_color = text_hover_color;
        if (*left_click) {
            *left_click = false;
            *active_input = nullptr;
            create_new_game->state = ENTER_NATION;
        }
    }

    render_button(renderer, create_new_game->next_button, font);
    return NEW_GAME;
    
}

//static Create_New_Game enter_text(SDL_Window *window, Create_New_Game *create_new_game) {};