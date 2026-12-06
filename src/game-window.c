#include "game-window.h"
#include "ppm-to-texture.h"
#include "layout.h"

#define SET_RENDER_DRAW_COLOR(renderer, color) {SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);}

static void render_esc_menu(SDL_Renderer *renderer, SDL_FRect esc_menu, SDL_Color esc_menu_color) {

    //SDL_SetRenderDrawColor(renderer, esc_menu_color.r, esc_menu_color.g, esc_menu_color.b, esc_menu_color.a);
    SET_RENDER_DRAW_COLOR(renderer, esc_menu_color);
    SDL_RenderFillRect(renderer, &esc_menu);
    
}

Screen_State load_game_window(SDL_Renderer *renderer, SDL_Window *window, Game_Window *game_window, TTF_Font *font, TTF_Font *header_font, bool *left_click,  SDL_Event *event) {
    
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
    SDL_RenderTexture(renderer, game_window->background, NULL, &bck_rect);

    // Set color for esc menu and buttons

    game_window->esc_menu_color = (SDL_Color) {0, 0, 0, 150};
    SDL_Color esc_button_color = {255, 255, 255, 255};
    SDL_Color esc_button_hover_color = {0, 0, 0, 255};
    SDL_Color text_color = {0, 0, 0, 255};
    SDL_Color text_hover_color = {255, 255, 255, 255};
    SDL_Color player_color = {0, 0, 0, 255};

    int sw, sh;
    SDL_GetWindowSize(window, &sw, &sh);

    game_window->esc_menu = layout_anchor(bck_rect, ANCHOR_CENTER, sw/3, 2*sw/3, 0, 0);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (event) {
        if (event->type == SDL_EVENT_KEY_DOWN) {
            switch (event->key.key) {
                case SDLK_ESCAPE: {
                    render_esc_menu(renderer, game_window->esc_menu, game_window->esc_menu_color);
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
