#pragma once

#include <stdint.h>

#define SCREEN_W 256
#define SCREEN_H 240

#define SCREEN_TILES_W 32
#define SCREEN_TILES_H 28

#define TOP_BAR_H 8

#define MAP_BORDER_W 4
#define MAP_TILES_W (SCREEN_TILES_W - MAP_BORDER_W * 2)
#define MAP_TILES_H (SCREEN_TILES_H - TOP_BAR_H)
