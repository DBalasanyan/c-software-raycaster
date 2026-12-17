#pragma once
#include <SDL3/SDL.h>

typedef struct {
	float x;
	float y;
	float angle;
} Player;

void player_init(Player* player, float start_x, float start_y, float start_angle);
void player_update(Player* player, const bool* keys);