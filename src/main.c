#include "color.h"
#include "map.h"
#include "maps/example.h"
#include "sprite.h"
#include <mapper.h>
#include <nes.h>
#include <nesdoug.h>
#include <neslib.h>
#include <stdint.h>
#include <stdio.h>

typedef uint16_t addr;

MAPPER_PRG_ROM_KB(32);
MAPPER_CHR_ROM_KB(128);
MAPPER_PRG_RAM_KB(8);

asm(".section .chr_rom_0,\"a\",@progbits");
asm(".incbin \"res/background-1.chr\"");

asm(".section .chr_rom_1,\"a\",@progbits");
asm(".incbin \"res/sprites.chr\"");

void clear_display() {
  vram_adr(NTADR_A(0, 0));
  for (size_t i = 0; i < 32 * 30; i++) {
    vram_put(0xff); // this tile is empty
  }
}

const uint8_t palette_bg[16] = {
    BLACK, LIGHTGRAY, DARKGRAY,   WHITE,     //
    BLACK, LIGHTGRAY, DARKGRAY,   WHITE,     //
    BLACK, LIGHTGRAY, DARKGRAY,   WHITE,     //
    BLACK, RGBI_RED,  RGBI_GREEN, RGBI_BLUE, //
};

const uint8_t palette_sp[16] = {
    BLACK, RGBI_RED, RGBI_GREEN, RGBI_BLUE, //
    BLACK, BLACK,    BLACK,      BLACK,     //
    BLACK, BLACK,    BLACK,      BLACK,     //
    BLACK, BLACK,    BLACK,      BLACK,     //
};

uint8_t player_x = 10, player_y = 10;

static void move_player(uint8_t pad) {
  if (pad & PAD_DOWN)
    player_y++;
  if (pad & PAD_UP)
    player_y--;
  if (pad & PAD_RIGHT)
    player_x++;
  if (pad & PAD_LEFT)
    player_x--;
}

static void draw_player(uint8_t pad, uint8_t pad_new) {
  static uint16_t frame = 0;
  if (pad_new & PAD_A)
    frame = 0;
  if (pad & PAD_A)
    frame++;

  if (pad & PAD_A) {
    oam_meta_spr(player_x, player_y, player_move[(frame >> 4) & 0b1]);
  } else {
    oam_meta_spr(player_x, player_y, player_still);
  }
}

int main() {
  // Print to extension port, a debugger now.
  printf("Starting...");

  ppu_off();
  // Set the palette
  pal_bg(palette_bg);
  pal_spr(palette_sp);
  // Load .chr data
  bank_bg(0);
  bank_spr(1);
  // Clear the display, initially.
  clear_display();

  // Set the vram buffer to update during nmi
  set_vram_buffer();
  ppu_on_all();

  upload_map(&example);

  for (;;) {
    ppu_wait_nmi();
    const uint8_t pad = pad_poll(0);
    const uint8_t pad_new = get_pad_new(0);
    oam_clear();
    move_player(pad);
    draw_player(pad, pad_new);
  }
}
