#pragma once
#include <stdbool.h>

#define MAP_SIZE 8
#define TILE_SIZE 64

extern int world_map[MAP_SIZE][MAP_SIZE];

bool is_wall(int map_x, int map_y);