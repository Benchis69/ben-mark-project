#define SDL_MAIN_USE_CALLBACKS 1

#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "src/ppm-to-texture.h"
#include "src/start-screen.h"
#include "src/load-menu.h"
#include "src/settings-menu.h"
#include "src/text-input.h"
#include "src/create-new-game.h"
#include "src/game-window.h"


typedef struct {
	TTF_Font *font;
	int char_w;
	int char_h;
} Font;

typedef struct {
	Uint8 *wav_data;
	Uint32 wav_data_len;
	char *file_path;
} Music;

typedef struct {
	SDL_Window *window;
	SDL_Renderer *renderer;

    SDL_Event current_event;

	Start_Screen start_screen;
	Load_Menu load_menu;
	Settings_Menu settings_menu;
	Create_New_Game create_new_game;
    Game_Window game_window;

	Font font;
    Font header_font;

	bool left_click;
	bool right_click;
	Text_Input* active_input;


	SDL_AudioStream *stream;

	Music start_screen_music;
	Screen_State screen_state;

} Variables;

bool load_font_from_file(Font *font, char *file_path, int size) {

	int w1, w2, h;

	font->font = TTF_OpenFont(file_path, size);
	if (!font->font) {
		SDL_Log("Could not load font: %s\n", SDL_GetError());
		return false;
	}

	// Get values for char ">" (only for monospace fonts)
	TTF_GetStringSize(font->font, ">", 0, &w1, &h);
	TTF_GetStringSize(font->font, ">>", 0, &w2, &h);

	font->char_w = w2 - w1;
	font->char_h = h;

	return true;
}

bool init_music(void *appstate, char *file_path, SDL_AudioSpec spec) {
	
	Variables *vars = (Variables *) appstate;
	
	Music music = {NULL, 0, file_path};
	if (!SDL_LoadWAV(file_path, &spec, &music.wav_data, &music.wav_data_len)) {
		SDL_Log("Could not load wav file: %s \n", SDL_GetError());
		return false;
	}

	vars->start_screen_music = music;
	return true;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {

	(void) argc;
	(void) argv;


	SDL_AudioSpec spec =  {SDL_AUDIO_S16, 2, 44100};

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		SDL_Log("Could not initialize SDL: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!TTF_Init()) {
		SDL_Log("Could not initialize TTF: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_Window *window = NULL;
	SDL_Renderer *renderer = NULL;

	Variables *vars = malloc(sizeof(Variables));
	if (!vars) return SDL_APP_FAILURE;
	*appstate = vars;

	if (!SDL_CreateWindowAndRenderer("2d Game", 1600, 900, 0, &window, &renderer)) {
		SDL_Log("Could not create window and renderer: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;	
	}


	// Initialization of variables
	vars->window = window;
	vars->renderer = renderer;

    //vars->current_event = NULL;

	vars->start_screen = (Start_Screen) {0};
	vars->load_menu = (Load_Menu) {0};
	vars->settings_menu = (Settings_Menu) {0};
    vars->settings_menu.vol_slider.value = 0.5f;
    vars->settings_menu.vol_slider.color = (SDL_Color) {30, 50, 50, 255};
	vars->create_new_game = (Create_New_Game) {0};
    vars->game_window = (Game_Window) {0};
	vars->game_window.player = (SDL_FRect) {10, 10, 10, 10};
    vars->game_window.escape = false;

	vars->screen_state = START;
	vars->active_input = nullptr;

	if (!load_font_from_file(&vars->font, "./fonts/Roboto_Mono/RobotoMono-VariableFont_wght.ttf", 20)) return SDL_APP_FAILURE;
	if (!load_font_from_file(&vars->header_font, "./fonts/Roboto_Mono/static/RobotoMono-Bold.ttf", 40)) return SDL_APP_FAILURE;

	vars->left_click = false;
	vars->right_click = false;

	if(!init_music(vars, "./music/background-music.wav", spec)) return SDL_APP_FAILURE; 
	vars->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
	if (!vars->stream) {
		SDL_Log("Could not create audio stream: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_ResumeAudioStreamDevice(vars->stream);

	SDL_StartTextInput(vars->window);

	SDL_SetRenderLogicalPresentation(renderer, 1600, 900, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	SDL_SetRenderVSync(renderer, 1);

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {

	Variables *vars	= (Variables *) appstate;
	vars->left_click = false;

	switch(event->type) {

		case SDL_EVENT_QUIT: {
			return SDL_APP_SUCCESS;
		} break;
		case SDL_EVENT_MOUSE_BUTTON_UP: {
			if (event->button.button == SDL_BUTTON_LEFT){
				vars->left_click = true;
			}
			else if (event->button.button == SDL_BUTTON_RIGHT){
				vars->right_click = true;
			}
		} break;
		case SDL_EVENT_TEXT_INPUT: {
			if (vars->active_input == NULL) {break;}
			if (SDL_strlen(event->text.text) + vars->active_input->len >= sizeof(vars->active_input->text)) {break;}
			SDL_strlcat(vars->active_input->text, event->text.text,32);
			vars->active_input->len = SDL_strlen(vars->active_input->text);
		} break;
        case SDL_EVENT_KEY_DOWN: {
        	vars->current_event = *event;
        	if (vars->active_input == NULL) {break;}

        	if (event->key.key == SDLK_BACKSPACE) {

        		Text_Input *in = vars->active_input;
        		if (in->len > 0) {
        			in->len--;
        			while (in->len > 0 && (in->text[in->len] & 0xC0) == 0x80) {in->len--;}
        			in->text[in->len] = '\0';

        		}
        	}
        	if (event->key.key == SDLK_RETURN || event->key.key == SDLK_KP_ENTER) {}


        } break;
	}
	return SDL_APP_CONTINUE;
}




SDL_AppResult SDL_AppIterate(void *appstate) {

	Variables *vars	= (Variables *) appstate;
	
	if (SDL_GetAudioStreamQueued(vars->stream) < (int)vars->start_screen_music.wav_data_len) {
	        // feed more data to the stream. It will queue at the end, and trickle out as the hardware needs more data.
		SDL_PutAudioStreamData(vars->stream, vars->start_screen_music.wav_data, vars->start_screen_music.wav_data_len);
	}

    if (!SDL_SetAudioStreamGain(vars->stream, vars->settings_menu.vol_slider.value)) {
        SDL_Log("Could not raise / lower volume: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

	SDL_SetRenderDrawColor(vars->renderer, 30, 30, 30, 255);
	SDL_RenderClear(vars->renderer);



	switch (vars->screen_state) {
		case START: {
			vars->screen_state = load_start_screen(vars->window, vars->renderer, vars->font.font, &vars->start_screen, &vars->left_click);
		} break;
		case PLAY: {
			vars->screen_state = load_load_menu(vars->renderer, vars->window, &vars->load_menu, vars->font.font, &vars->left_click);
		} break;
		case SETTINGS: {
			vars->screen_state = load_settings_menu(vars->renderer, vars->window, &vars->settings_menu, vars->font.font, vars->header_font.font, &vars->left_click);
		} break;
		case QUIT: {
			return SDL_APP_SUCCESS;
		} break;
		case NEW_GAME: {
			vars->screen_state = load_create_new_game(vars->renderer, vars->window, &vars->create_new_game, vars->font.font, &vars->left_click, &vars->active_input);
		} break;
        case GAME_RUNNING: {
            vars->screen_state = load_game_window(vars->renderer, vars->window, &vars->game_window, vars->font.font, vars->header_font.font,  &vars->left_click, &vars->current_event);
            vars->current_event = (SDL_Event) {0};
        } break;
		case ERROR: {
			return SDL_APP_CONTINUE;
		} break;
	}
	SDL_RenderPresent(vars->renderer);

	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {

	(void) result;

	Variables *vars = (Variables *) appstate;

	if (vars) {
		free_start_screen(&vars->start_screen);
		free_load_menu(&vars->load_menu);
		free_settings_menu(&vars->settings_menu);
        free_game_window(&vars->game_window);
		free(vars);
	}
}









