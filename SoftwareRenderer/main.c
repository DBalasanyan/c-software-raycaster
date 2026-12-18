#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "map.h"
#include "player.h"
#include "renderer.h"

int main(void) {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		return 1;
	}

	SDL_Window* window = SDL_CreateWindow("Doom-like Software Renderer", WIDTH, HEIGHT, 0);
	SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
	SDL_SetRenderVSync(renderer, 1);
	SDL_Texture* screen_texture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		WIDTH, HEIGHT
	);

	uint32_t* pixels = (uint32_t*)malloc(WIDTH * HEIGHT * sizeof(uint32_t));
	if (!pixels) return 1;

	Player player;
	player_init(&player, 96.0f, 96.0f, 0.0f);
	renderer_init();

	bool running = true;
	SDL_Event event;

	if (!map_load("level1.txt")) return 1;

	while (running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
				running = false;
			}
		}
		
		const bool* keys = SDL_GetKeyboardState(NULL);
		player_update(&player, keys);

		render_frame(pixels, &player, keys[SDL_SCANCODE_TAB]);

		SDL_UpdateTexture(screen_texture, NULL, pixels, WIDTH * sizeof(uint32_t));
		SDL_RenderTexture(renderer, screen_texture, NULL, NULL);
		SDL_RenderPresent(renderer);

		//for (int y = 0; y < MAP_SIZE; y++) {
		//	for (int x = 0; x < MAP_SIZE; x++) {
		//		if (world_map[y][x] == 1) {
		//			draw_rect(pixels, x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE - 1, TILE_SIZE - 1, 0xFFFFFFFF);
		//		}
		//		else {
		//			draw_rect(pixels, x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE - 1, TILE_SIZE - 1, 0xFF333333);
		//		}
		//	}
		//}
		//draw_rect(pixels, (int)player_x - 4, (int)player_y - 4, 8, 8, 0xFFFF0000);

		//for (float dist = 0; dist < 150.0f; dist += 1.0f) {
		//	int ray_x = (int)(player_x + cosf(player_angle) * dist);
		//	int ray_y = (int)(player_y + sinf(player_angle) * dist);
		//	if (world_map[ray_y / TILE_SIZE][ray_x / TILE_SIZE] == 1) break;
		//	put_pixel(pixels, ray_x, ray_y, 0xFF00FF00);
		//}
	}

	free(pixels);
	SDL_DestroyTexture(screen_texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}