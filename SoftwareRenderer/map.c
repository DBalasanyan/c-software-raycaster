#include "map.h"
#include <stdio.h>

int world_map[MAP_SIZE][MAP_SIZE] = { 0 };

bool map_load(const char* filename) {
	FILE* file = NULL;
	if (fopen_s(&file, filename, "r") != 0 || !file) {
		return false;
	}

	char line[MAP_SIZE + 8];
	for (int y = 0; y < MAP_SIZE; y++) {
		if (!fgets(line, sizeof(line), file)) {
			fclose(file);
			return false;
		}
		for (int x = 0; x < MAP_SIZE; x++) {
			if (line[x] == '1') {
				world_map[y][x] = 1;
			}
			else {
				world_map[y][x] = 0;
			}
		}
	}

	fclose(file);
	return true;
}

bool is_wall(int map_x, int map_y) {
	if (map_x < 0 || map_x >= MAP_SIZE || map_y < 0 || map_y >= MAP_SIZE) {
		return true;
	}
	return world_map[map_y][map_x] == 1;
}