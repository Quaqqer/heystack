#include "map.h"
#include "constants.h"
#include <nesdoug.h>
#include <neslib.h>

// NOTE: MAP_TILES_H must be divisible by this constant
const uint8_t ROWS_PER_FRAME = 2;

void upload_map(Map const *map) {

  for (uint8_t row = 0; row < MAP_TILES_H; row += ROWS_PER_FRAME) {
    ppu_wait_nmi();

    for (uint8_t drow = 0; drow < ROWS_PER_FRAME; drow++) {
      multi_vram_buffer_horz(map->tiles[row + drow], MAP_TILES_W,
                             NTADR_A(MAP_BORDER_W, TOP_BAR_H + row + drow));
    }

    ppu_wait_frame();
  }
}
