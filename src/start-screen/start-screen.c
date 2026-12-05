#include "start-screen.h"
#include "../ppm-to-texture/ppm-to-texture.h"
#include "../mouse-click-logic/mouse-click-logic.h"
#include "../layout/layout.h"
#include "../start-screen/start-screen.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>
#include <string.h>

void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, float x, float y, SDL_Color color, float scale) {
	
	if (text == NULL || text[0] == '\0') return;

	// Convert text to surface
	SDL_Surface *surface = TTF_RenderText_Blended(font, text, 0, color);

	// Convert surface to texture
	SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

	SDL_FRect dstRect = {x, y, (float) surface->w * scale, (float) surface->h * scale};

	SDL_RenderTexture(renderer, texture, NULL, &dstRect);

	// Clean up surface and texture
	SDL_DestroySurface(surface);
	SDL_DestroyTexture(texture);
}

void render_button(SDL_Renderer *renderer, Button button, TTF_Font *font) {
	
	SDL_FRect rect = {button.x, button.y, button.w, button.h};
	int text_w, text_h;
	TTF_GetStringSize(font, button.text, strlen(button.text), &text_w, &text_h);

	SDL_SetRenderDrawColor(renderer, button.color.r, button.color.g, button.color.b, button.color.a);
	SDL_RenderFillRect(renderer, &rect);
	render_text(renderer, font, button.text, button.x + (button.w - text_w) / 2.0f, button.y + (button.h - text_h) / 2.0f, button.text_color, 1.0f);
}

Screen_State load_start_screen(SDL_Window *window, SDL_Renderer *renderer, TTF_Font *font, Start_Screen *start_screen, bool *left_click) {

	// 1. Load background image (only once, the texture is kept in start_screen)

	if (!start_screen->background) {
		start_screen->background = load_ppm_texture("./images/background.ppm", renderer);
		if (!start_screen->background) {
			SDL_Log("Could not load background image!");
			return ERROR;
		}
	}
	float w = 0, h = 0;

	SDL_GetTextureSize(start_screen->background, &w, &h);

	SDL_FRect bck_rect = { .x = 0, .y = 0, .w = w, .h = h};
	SDL_RenderTexture(renderer, start_screen->background, NULL, &bck_rect);

	// 2. Draw three buttons (start, load, quit)

	int sw, sh;
	SDL_GetWindowSize(window,  &sw, &sh);

	SDL_Color button_color = {255, 255, 255, 255};
	SDL_Color button_hover_color = {0, 0, 0, 255};
	SDL_Color text_hover_color = {255, 255, 255, 255};		
	SDL_Color text_color = {0, 0, 0, 255};

	SDL_FRect play_button_rect = layout_anchor((SDL_FRect){0, 0, sw, sh}, ANCHOR_CENTER_TOP, sw/4, sh/9, 0.0, sh/5);
	SDL_FRect settings_button_rect =  layout_anchor((SDL_FRect){0, 0, sw, sh}, ANCHOR_CENTER_TOP, sw/4, sh/9, 0.0, 2*sh/5);
	SDL_FRect quit_button_rect = layout_anchor((SDL_FRect){0, 0, sw, sh}, ANCHOR_CENTER_TOP, sw/4, sh/9, 0.0, 3*sh/5);

	start_screen->play_button = (Button) {play_button_rect.x, play_button_rect.y, play_button_rect.w, play_button_rect.h, .color = button_color, .text_color = text_color, .text = "Play"};
	
	if (checkMouse(start_screen->play_button.x, start_screen->play_button.y, start_screen->play_button.w, start_screen->play_button.h)){
		start_screen->play_button.color = button_hover_color;
		start_screen->play_button.text_color = text_hover_color;
		if (*left_click) {
			*left_click = false;
			return PLAY;
		}
	}

	render_button(renderer, start_screen->play_button, font);
	
	start_screen->settings_button = (Button) {settings_button_rect.x, settings_button_rect.y, settings_button_rect.w, settings_button_rect.h, .color = button_color, .text_color = text_color, .text = "Settings"};

	if (checkMouse(start_screen->settings_button.x, start_screen->settings_button.y, start_screen->settings_button.w, start_screen->settings_button.h)){
		start_screen->settings_button.color = button_hover_color;
		start_screen->settings_button.text_color = text_hover_color;
		if (*left_click) {
			*left_click = false;
			return SETTINGS;
		}
	}
	
	render_button(renderer, start_screen->settings_button, font);
	
	start_screen->quit_button = (Button) {quit_button_rect.x, quit_button_rect.y, quit_button_rect.w, quit_button_rect.h, .color = button_color, .text_color = text_color, .text = "Quit"};
	
	if (checkMouse(start_screen->quit_button.x, start_screen->quit_button.y, start_screen->quit_button.w, start_screen->quit_button.h)){
		start_screen->quit_button.color = button_hover_color;
		start_screen->quit_button.text_color = text_hover_color;
		if (*left_click) {
			*left_click = false;
			return QUIT;
		}
	}
	
	render_button(renderer, start_screen->quit_button, font);
	return START;
}

void free_start_screen(Start_Screen *start_screen) {

	if (start_screen->background) {
		SDL_DestroyTexture(start_screen->background);
		start_screen->background = NULL;
	}
}


