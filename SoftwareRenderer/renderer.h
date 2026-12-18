#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "player.h"

#define WIDTH 800
#define HEIGHT 600
#define TEX_SIZE 64

void renderer_init(void);
void render_frame(uint32_t* pixels, const Player* player, bool show_minimap);