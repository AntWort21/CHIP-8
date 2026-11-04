#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<stdint.h>

#include"SDL2/SDL.h"

typedef struct {
    SDL_Window *window;
} sdl_t;

typedef struct {
    uint32_t window_width;
    uint32_t window_height;
} config_t;

// Initialize SDL
bool init_sdl(sdl_t *sdl, const config_t config) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0 ) {
        SDL_Log("Could not initialize SDL subsystems! %s\n", SDL_GetError());

        return false;
    }

    sdl->window = SDL_CreateWindow(
        "CHIP8 Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, config.window_width, config.window_height, 0
    );

    if (!sdl->window) {
        SDL_Log("Could not create SDL window %s", SDL_GetError());
        return false;
    }

    return true;
}

// Set up initial emulator configuration from passed in arguments
bool set_config_from_args(config_t *config, const int argc, char **argv) {

    // Set defaults
    *config = (config_t) { 
        .window_width = 64, // Original CHIP8 X resolution
        .window_height = 32, // Original CHIP8 Y resolution
    };

    // Override defaults from passed in arguments
    for (int i = 1; i < argc; i++) {
        (void) argv[i]; // Prevent compiler error from unused variables argc/argv
    }

    return true; // Success
}

// Final cleanup
void final_cleanup(const sdl_t sdl){
    SDL_DestroyWindow(sdl.window);
    SDL_Quit(); // Shutdown SDL subsystems
}

int main(int argc, char **argv) {
    (void) argc;
    (void) argv;

    // Initialize emulator configuration/options
    config_t config = {0};
    if (!set_config_from_args(&config, argc, argv)) exit(EXIT_FAILURE);

    // Initialize SDL
    sdl_t sdl = {0};
    if (!init_sdl(&sdl, config)) exit(EXIT_FAILURE);

    // Final cleanup
    final_cleanup(sdl);



    puts("testing on linux");
    exit(EXIT_SUCCESS);
}