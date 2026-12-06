#include "game-window.h"
#include "ppm-to-texture.h"
#include "layout.h"

#include <string.h>

#define SET_RENDER_DRAW_COLOR(renderer, color) {SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);}
SDL_Color BLACK = {0,0,0,255};
SDL_Color WHITE = {255,255,255,255};

static void render_esc_menu(SDL_Renderer *renderer, Game_Window game_window, TTF_Font *header, TTF_Font *font) {

    const char* header_txt = "Game Paused";
    int w, h;

    // Render black menu
    SET_RENDER_DRAW_COLOR(renderer, game_window.esc_menu_color);
    SDL_RenderFillRect(renderer, &game_window.esc_menu);

    TTF_GetStringSize(header, header_txt, strlen(header_txt), &w, &h);

    // Render header
    render_text(renderer, header, header_txt, game_window.esc_menu.x + (game_window.esc_menu.w - w) / 2, 10, WHITE, 1.0f);

    // Define Buttons
    char* button_texts[ESC_MENU_BUTTONS_AMOUNT] = {"Return", "eier", "fetten", "meine", "leck"};
    
    for (int i = 0; i < ESC_MENU_BUTTONS_AMOUNT; i++) {
        game_window.esc_menu_buttons[i] = (Button) {0, 0, game_window.esc_menu.w - 20, 30, game_window.esc_button_color, game_window.esc_text_color, button_texts[i]};
        game_window.esc_menu_buttons[i].x = game_window.esc_menu.x + (game_window.esc_menu.w - game_window.esc_menu_buttons[i].w) / 2;
        game_window.esc_menu_buttons[i].y = game_window.esc_menu.h - ((game_window.esc_menu_buttons[i].h + 200) * (i + 1) / 2) - 100;
        render_button(renderer, game_window.esc_menu_buttons[i], font);
    }
    
}

static void render_grid(SDL_Renderer *renderer, int distance, int win_width, int win_height, SDL_Color color) {
    
    SET_RENDER_DRAW_COLOR(renderer, color);

    for (int i = 0; i <= win_width; i += distance) {
        SDL_RenderLine(renderer, i, 0, i, win_height);
        for (int j = 0; j <= win_height; j += distance) {
            SDL_RenderLine(renderer, 0, j, win_width, j);
        }
    }
}

Screen_State load_game_window(SDL_Renderer *renderer, SDL_Window *window, Game_Window *game_window, TTF_Font *font, TTF_Font *header_font, bool *left_click,  SDL_Event *event) {
    (void) font;
    (void) header_font;
    (void) left_click;

    if (!game_window->background) {
        game_window->background = load_ppm_texture("./images/settings-menu-background.ppm", renderer);

        if (!game_window->background) {
            SDL_Log("Could not load background texture!: %s", SDL_GetError());
            return ERROR;
        }
    }

    // Draw Background

    float w, h;
    SDL_GetTextureSize(game_window->background, &w, &h);

    SDL_FRect bck_rect = {0, 0, w, h};
    //SDL_RenderTexture(renderer, game_window->background, NULL, &bck_rect);

    int sw, sh;
    SDL_GetWindowSize(window, &sw, &sh);

    // Draw Grid

    render_grid(renderer, sw/20, sw, sh, BLACK);

    // Set color for esc menu and buttons

    game_window->esc_menu_color = (SDL_Color) {0, 0, 0, 150};
    game_window->esc_button_color = WHITE;
    //SDL_Color esc_button_hover_color = BLACK
    game_window->esc_text_color = BLACK;
    //SDL_Color text_hover_color = WHITE
    SDL_Color player_color = BLACK;


    game_window->esc_menu = layout_anchor(bck_rect, ANCHOR_CENTER, sw/3, 2*sw/3, 0, 0);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (event) {
        if (event->type == SDL_EVENT_KEY_DOWN) {
            switch (event->key.key) {
                case SDLK_ESCAPE: {
                    game_window->escape = !game_window->escape;
                } break;
                case SDLK_W: {
                    if (game_window->player.y >= 15) {
                        game_window->player.y -= 15;
                    }
                } break;
                case SDLK_A: {
                    if (game_window->player.x >= 15) {
                        game_window->player.x -= 15;
                    }
                } break;
                case SDLK_S: {
                    if (game_window->player.y <= sh - 15 - game_window->player.h) {
                        game_window->player.y += 15;
                    }
                } break;
                case SDLK_D: {
                    if (game_window->player.x <= sw - 15 - game_window->player.w) {
                        game_window->player.x += 15;
                    }
                } break;
            }
        }
    }
    else return ERROR;

    // Render escape menu
    if (game_window->escape) render_esc_menu(renderer, *game_window, header_font, font);

    //SDL_SetRenderDrawColor(renderer, player_color.r, player_color.g, player_color.b, player_color.a);
    SET_RENDER_DRAW_COLOR(renderer, player_color);
    SDL_RenderFillRect(renderer, &game_window->player);

    return GAME_RUNNING;
    
}

void free_game_window(Game_Window *game_window) {
    
    if (game_window->background) {
        SDL_DestroyTexture(game_window->background);
        game_window->background = NULL;
    }
}
