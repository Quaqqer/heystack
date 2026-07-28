#pragma once

#include "constants.h"
#include "tile.h"

typedef struct {
  Tile tiles[MAP_TILES_H][MAP_TILES_W];
} Map;

void upload_map(Map const *map);
