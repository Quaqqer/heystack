#include <nesdoug.h>
#include <neslib.h>

#include "constants.h"
#include "map.h"

const uint8_t ROWS_PER_FRAME = 4;

// NOTE: MAP_TILES_H must be divisible by this constant
void upload_map(Map const *map) {

  for (uint8_t row = 0; row < MAP_TILES_H; row += ROWS_PER_FRAME) {
    ppu_wait_nmi();

    for (uint8_t drow = 0; drow < ROWS_PER_FRAME; drow++) {
      multi_vram_buffer_horz(map->tiles[row], MAP_TILES_W,
                             NTADR_A(MAP_BORDER_W, TOP_BAR_H + row + drow));
    }

    ppu_wait_frame();
  }
}
