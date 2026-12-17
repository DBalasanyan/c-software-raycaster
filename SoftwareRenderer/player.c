#include "player.h"
#include "map.h"
#include <math.h>

void player_init(Player* player, float start_x, float start_y, float start_angle) {
	player->x = start_x;
	player->y = start_y;
	player->angle = start_angle;
}

void player_update(Player* player, const bool* keys) {
	float move_speed = 2.5f;
	float rot_speed = 0.04f;

	float next_x = player->x;
	float next_y = player->y;

	if (keys[SDL_SCANCODE_A]) player->angle -= rot_speed;
	if (keys[SDL_SCANCODE_D]) player->angle += rot_speed;

	if (keys[SDL_SCANCODE_W]) {
		next_x += cosf(player->angle) * move_speed;
		next_y += sinf(player->angle) * move_speed;
	}
	if (keys[SDL_SCANCODE_S]) {
		next_x -= cosf(player->angle) * move_speed;
		next_y -= sinf(player->angle) * move_speed;
	}

	float margin = 16.0f;
	float check_x = next_x + ((next_x > player->x) ? margin : -margin);
	float check_y = next_y + ((next_y > player->y) ? margin : -margin);

	if (!is_wall((int)(check_x / TILE_SIZE), (int)(player->y / TILE_SIZE))) {
		player->x = next_x;
	}
	if (!is_wall((int)(player->x / TILE_SIZE), (int)(check_y / TILE_SIZE))) {
		player->y = next_y;
	}
}