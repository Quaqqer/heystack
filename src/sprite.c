#include "sprite.h"
#include <stdint.h>

// clang-format off

const Sprite_4_4 player_still = {
  0,  0, 0x00, 0,
  8,  0, 0x01, 0,
  0,  8, 0x10, 0,
  8,  8, 0x11, 0,
  128
};

const Sprite_4_4 player_move[2] = {
  {
    0,  0, 0x00, 0,
    8,  0, 0x01, 0,
    0,  8, 0x10, 0,
    8,  8, 0x11, 0,
    128,
  },
  {
    0,  0, 0x02, 0,
    8,  0, 0x03, 0,
    0,  8, 0x12, 0,
    8,  8, 0x13, 0,
    128,
  },
};

// clang-format on
