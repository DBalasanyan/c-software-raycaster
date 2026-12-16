#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAP_SIZE 8
#define TILE_SIZE 64
#define TEX_SIZE 64

uint32_t wall_texture[TEX_SIZE * TEX_SIZE];

void generate_texture(void) {
	for (int y = 0; y < TEX_SIZE; y++) {
		for (int x = 0; x < TEX_SIZE; x++) {
			bool is_mortar_y = (y % 16 == 0);
			bool is_mortar_x = ((x + (y / 16) * 16) % 32 == 0);

			if (is_mortar_y || is_mortar_x) {
				wall_texture[y * TEX_SIZE + x] = 0xFF444444;
			}
			else {
				uint8_t shade = 160 + ((x ^ y) % 40);
				wall_texture[y * TEX_SIZE + x] = (0xFF << 24) | (shade << 16) | (40 << 8) | 40;
			}
		}
	}
}

int world_map[MAP_SIZE][MAP_SIZE] = {
	{ 1, 1, 1, 1, 1, 1, 1, 1 },
	{ 1, 0, 0, 0, 0, 0, 0, 1 },
	{ 1, 0, 1, 0, 0, 1, 0, 1 },
	{ 1, 0, 1, 0, 0, 0, 0, 1 },
	{ 1, 0, 0, 0, 0, 1, 0, 1 },
	{ 1, 0, 0, 1, 0, 1, 0, 1 },
	{ 1, 0, 0, 0, 0, 0, 0, 1 },
	{ 1, 1, 1, 1, 1, 1, 1, 1 }
};

void put_pixel(uint32_t* pixels, int x, int y, uint32_t color) {
	if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
		pixels[y * WIDTH + x] = color;
	}
}

void draw_rect(uint32_t* pixels, int start_x, int start_y, int w, int h, uint32_t color) {
	for (int y = start_y; y < start_y + h; y++) {
		for (int x = start_x; x < start_x + w; x++) {
			put_pixel(pixels, x, y, color);
		}
	}
}

int main(void) {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		return 1;
	}

	SDL_Window* window = SDL_CreateWindow("Doom-like Software Renderer", WIDTH, HEIGHT, 0);
	SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

	SDL_Texture* screen_texture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		WIDTH, HEIGHT
	);

	uint32_t* pixels = (uint32_t*)malloc(WIDTH * HEIGHT * sizeof(uint32_t));
	if (!pixels) return 1;

	bool running = true;
	SDL_Event event;
	uint32_t offset = 0;

	float player_x = 96.0f;
	float player_y = 96.0f;
	float player_angle = 0.0f;

	generate_texture();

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
		float move_speed = 2.5f;
		float rot_speed = 0.04f;

		float next_x = player_x;
		float next_y = player_y;

		int map_x = (int)(next_x / TILE_SIZE);
		int map_y = (int)(next_y / TILE_SIZE);


		if (keys[SDL_SCANCODE_A]) player_angle -= rot_speed;
		if (keys[SDL_SCANCODE_D]) player_angle += rot_speed;

		if (keys[SDL_SCANCODE_W]) {
			next_x += cosf(player_angle) * move_speed;
			next_y += sinf(player_angle) * move_speed;
		}
		if (keys[SDL_SCANCODE_S]) {
			next_x -= cosf(player_angle) * move_speed;
			next_y -= sinf(player_angle) * move_speed;
		}

		float margin = 16.0f;
		float check_x = next_x + ((next_x > player_x) ? margin : -margin);
		float check_y = next_y + ((next_y > player_y) ? margin : -margin);

		if (world_map[(int)(player_y / TILE_SIZE)][(int)(check_x / TILE_SIZE)] == 0) {
			player_x = next_x;
		}
		if (world_map[(int)(check_y / TILE_SIZE)][(int)(player_x / TILE_SIZE)] == 0) {
			player_y = next_y;
		}

		draw_rect(pixels, 0, 0, WIDTH, HEIGHT / 2, 0xFF222222);
		draw_rect(pixels, 0, HEIGHT / 2, WIDTH, HEIGHT / 2, 0xFF444444);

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

		float pos_x = player_x / TILE_SIZE;
		float pos_y = player_y / TILE_SIZE;
		float dir_x = cosf(player_angle);
		float dir_y = sinf(player_angle);
		float plane_x = -dir_y * 0.66f;
		float plane_y = dir_x * 0.66f;

		for (int col = 0; col < WIDTH; col++) {
			float fov = 3.14159f / 3.0f;
			float camera_x = 2.0f * col / (float)WIDTH - 1.0f;

			float ray_dir_x = dir_x + plane_x * camera_x;
			float ray_dir_y = dir_y + plane_y * camera_x;

			int map_x = (int)pos_x;
			int map_y = (int)pos_y;

			float delta_dist_x = (ray_dir_x == 0) ? 1e30f : fabsf(1.0f / ray_dir_x);
			float delta_dist_y = (ray_dir_y == 0) ? 1e30f : fabsf(1.0f / ray_dir_y);

			int step_x, step_y;
			float side_dist_x, side_dist_y;

			if (ray_dir_x < 0) {
				step_x = -1;
				side_dist_x = (pos_x - map_x) * delta_dist_x;
			}
			else {
				step_x = 1;
				side_dist_x = (map_x + 1.0f - pos_x) * delta_dist_x;
			}

			if (ray_dir_y < 0) {
				step_y = -1;
				side_dist_y = (pos_y - map_y) * delta_dist_y;
			}
			else {
				step_y = 1;
				side_dist_y = (map_y + 1.0f - pos_y) * delta_dist_y;
			}

			int hit = 0;
			int side = 0;

			while (hit == 0) {
				if (side_dist_x < side_dist_y) {
					side_dist_x += delta_dist_x;
					map_x += step_x;
					side = 0;
				}
				else {
					side_dist_y += delta_dist_y;
					map_y += step_y;
					side = 1;
				}

				if (map_x < 0 || map_x >= MAP_SIZE || map_y < 0 || map_y >= MAP_SIZE) {
					hit = 1;
				}
				else if (world_map[map_y][map_x] == 1) {
					hit = 1;
				}
			}

			float wall_x;
			float perp_wall_dist = (side == 0) ? (side_dist_x - delta_dist_x) : (side_dist_y - delta_dist_y);

			if (side == 0) {
				wall_x = pos_y + perp_wall_dist * ray_dir_y;
			}
			else {
				wall_x = pos_x + perp_wall_dist * ray_dir_x;
			}
			wall_x -= floorf(wall_x);

			int tex_x = (int)(wall_x * (float)TEX_SIZE);
			if ((side == 0 && ray_dir_x > 0) || (side == 1 && ray_dir_y < 0)) {
				tex_x = TEX_SIZE - tex_x - 1;
			}

			if (perp_wall_dist < 0.05f) perp_wall_dist = 0.05f;
			int wall_height = (int)(HEIGHT / perp_wall_dist);

			int draw_start = -wall_height / 2 + HEIGHT / 2;
			int draw_end = wall_height / 2 + HEIGHT / 2;

			uint8_t shade = (uint8_t)(255.0f / (1.0f + perp_wall_dist * 0.25f));
			if (side == 1) {
				shade = (uint8_t)(shade * 0.7f);
			}

			uint32_t wall_color = (0xFF << 24) | (shade << 16) | (shade << 8) | shade;

			float step = (float)TEX_SIZE / (float)wall_height;
			
			float tex_pos = (draw_start - HEIGHT / 2 + wall_height / 2) * step;

			int y_start = (draw_start < 0) ? 0 : draw_start;
			int y_end = (draw_end >= HEIGHT) ? HEIGHT - 1 : draw_end;

			for (int y = y_start; y <= y_end; y++) {
				int tex_y = (int)tex_pos & (TEX_SIZE - 1);
				tex_pos += step;

				uint32_t color = wall_texture[tex_y * TEX_SIZE + tex_x];

				float brightness = 1.0f / (1.0f + perp_wall_dist * 0.25f);
				if (side == 1) brightness *= 0.7f;

				uint8_t r = (uint8_t)(((color >> 16) & 0xFF) * brightness);
				uint8_t g = (uint8_t)(((color >> 8) & 0xFF) * brightness);
				uint8_t b = (uint8_t)((color & 0xFF) * brightness);
				color = (0xFF << 24) | (r << 16) | (g << 8) | b;

				put_pixel(pixels, col, y, color);
			}
		}
		offset++;

		SDL_UpdateTexture(screen_texture, NULL, pixels, WIDTH * sizeof(uint32_t));
		SDL_RenderTexture(renderer, screen_texture, NULL, NULL);
		SDL_RenderPresent(renderer);
	}

	free(pixels);
	SDL_DestroyTexture(screen_texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}