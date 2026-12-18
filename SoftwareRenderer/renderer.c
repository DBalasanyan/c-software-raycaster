#include "renderer.h"
#include "map.h"
#include <math.h>
#include <stdbool.h>

static uint32_t wall_texture[TEX_SIZE * TEX_SIZE];
static uint32_t floor_texture[TEX_SIZE * TEX_SIZE];
static uint32_t ceiling_texture[TEX_SIZE * TEX_SIZE];

static void put_pixel(uint32_t* pixels, int x, int y, uint32_t color) {
	if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
		pixels[y * WIDTH + x] = color;
	}
}

static void draw_rect(uint32_t* pixels, int start_x, int start_y, int w, int h, uint32_t color) {
	for (int y = start_y; y < start_y + h; y++) {
		for (int x = start_x; x < start_x + w; x++) {
			put_pixel(pixels, x, y, color);
		}
	}
}

static void draw_minimap(uint32_t* pixels, const Player* player) {
	int mini_tile = 10;
	int offset = 10;

	for (int y = 0; y < MAP_SIZE; y++) {
		for (int x = 0; x < MAP_SIZE; x++) {
			uint32_t color = is_wall(x, y) ? 0xFFFFFFFF : 0xFF333333;
			draw_rect(pixels, offset + x * mini_tile, offset + y * mini_tile, mini_tile - 1, mini_tile - 1, color);
		}
	}

	float mini_px = offset + (player->x / TILE_SIZE) * mini_tile;
	float mini_py = offset + (player->y / TILE_SIZE) * mini_tile;

	draw_rect(pixels, (int)mini_px - 2, (int)mini_py - 2, 4, 4, 0xFFFF0000);

	for (float dist = 0; dist < 25.0f; dist += 1.0f) {
		int ray_x = (int)(mini_px + cosf(player->angle) * dist);
		int ray_y = (int)(mini_py + sinf(player->angle) * dist);
		if (is_wall((ray_x - offset) / mini_tile, (ray_y - offset) / mini_tile)) break;
		put_pixel(pixels, ray_x, ray_y, 0xFF00FF00);
	}
}

static void generate_textures(void) {
	for (int y = 0; y < TEX_SIZE; y++) {
		for (int x = 0; x < TEX_SIZE; x++) {

			// Bricks
			bool is_mortar_y = (y % 16 == 0);
			bool is_mortar_x = ((x + (y / 16) * 16) % 32 == 0);
			if (is_mortar_y || is_mortar_x) {
				wall_texture[y * TEX_SIZE + x] = 0xFF444444;
			}
			else {
				uint8_t shade = 160 + ((x ^ y) % 40);
				wall_texture[y * TEX_SIZE + x] = (0xFF << 24) | (shade << 16) | (40 << 8) | 40;
			}

			// Floor
			uint8_t f_shade = 80 + ((x ^ y) % 30);
			if (x == 0 || y == 0) f_shade = 50;
			floor_texture[y * TEX_SIZE + x] = (0xFF << 24) | (f_shade << 16) | (f_shade << 8) | f_shade;

			// Ceiling
			uint8_t c_shade = 40 + ((x ^ y) % 20);
			if (x % 32 == 0 || y % 32 == 0) c_shade = 25;
			ceiling_texture[y * TEX_SIZE + x] = (0xFF << 24) | (c_shade << 16) | (c_shade << 8) | c_shade;
		}
	}
}

void renderer_init(void) {
	generate_textures();
}

void render_frame(uint32_t* pixels, const Player* player, bool show_minimap) {
	float pos_x = player->x / TILE_SIZE;
	float pos_y = player->y / TILE_SIZE;
	float dir_x = cosf(player->angle);
	float dir_y = sinf(player->angle);
	float aspect = (float)WIDTH / (float)HEIGHT;
	float fov_scale = 1.0f;
	float plane_x = -dir_y * 0.66f;
	float plane_y = dir_x * 0.66f;

	// 1. Floorcasting
	float ray_dir_x0 = dir_x - plane_x;
	float ray_dir_y0 = dir_y - plane_y;
	float ray_dir_x1 = dir_x + plane_x;
	float ray_dir_y1 = dir_y + plane_y;

	for (int y = HEIGHT / 2; y < HEIGHT; y++) {
		int p = y - HEIGHT / 2;
		if (p == 0) p = 1;
		float pos_z = 0.5f * HEIGHT;
		float row_distance = pos_z / p;

		float floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / WIDTH;
		float floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / WIDTH;

		float floor_x = pos_x + row_distance * ray_dir_x0;
		float floor_y = pos_y + row_distance * ray_dir_y0;

		for (int x = 0; x < WIDTH; x++) {
			int cell_x = (int)floor_x;
			int cell_y = (int)floor_y;

			int tx = (int)((floor_x - cell_x) * TEX_SIZE) & (TEX_SIZE - 1);
			int ty = (int)((floor_y - cell_y) * TEX_SIZE) & (TEX_SIZE - 1);

			floor_x += floor_step_x;
			floor_y += floor_step_y;

			put_pixel(pixels, x, y, floor_texture[ty * TEX_SIZE + tx]);
			put_pixel(pixels, x, HEIGHT - y - 1, ceiling_texture[ty * TEX_SIZE + tx]);
		}
	}

	// 2. DDA wall casting
	for (int col = 0; col < WIDTH; col++) {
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

			if (is_wall(map_x, map_y)) {
				hit = 1;
			}
		}

		float perp_wall_dist = (side == 0) ? (side_dist_x - delta_dist_x) : (side_dist_y - delta_dist_y);
		if (perp_wall_dist < 0.05f) perp_wall_dist = 0.05f;

		float wall_x = (side == 0) ? (pos_y + perp_wall_dist * ray_dir_y) : (pos_x + perp_wall_dist * ray_dir_x);
		wall_x -= floorf(wall_x);

		int tex_x = (int)(wall_x * (float)TEX_SIZE);
		if ((side == 0 && ray_dir_x > 0) || (side == 1 && ray_dir_y < 0)) {
			tex_x = TEX_SIZE - tex_x - 1;
		}

		int wall_height = (int)(HEIGHT / perp_wall_dist);
		int draw_start = -wall_height / 2 + HEIGHT / 2;
		int draw_end = wall_height / 2 + HEIGHT / 2;

		float step = (float)TEX_SIZE / (float)wall_height;
		float tex_pos = (draw_start - HEIGHT / 2 + wall_height / 2) * step;

		int y_start = (draw_start < 0) ? 0 : draw_start;
		int y_end = (draw_end >= HEIGHT) ? HEIGHT - 1 : draw_end;

		for (int y = y_start; y <= y_end; y++) {
			int tex_y = (int)tex_pos & (TEX_SIZE - 1);
			tex_pos += step;

			uint32_t color = wall_texture[tex_y * TEX_SIZE + tex_x];
			if (side == 1) {
				color = (color & 0xFF000000) | ((color & 0x00FEFEFE) >> 1);
			}
			put_pixel(pixels, col, y, color);
		}
	}

	if (show_minimap) {
		draw_minimap(pixels, player);
	}
}