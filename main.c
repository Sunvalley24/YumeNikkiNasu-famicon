#include "nasu_gfx.h"

extern unsigned char read_pad(void);
extern volatile unsigned char nmi_count;
#pragma zpsym ("nmi_count")

const unsigned char secret_code[8] = {
    BTN_LEFT, BTN_LEFT, BTN_RIGHT, BTN_RIGHT,
    BTN_UP, BTN_DOWN, BTN_UP, BTN_DOWN
};

unsigned char game_state, pad, prev_pad, player_x, player_y, jump_timer, on_ground;
unsigned char facing_left, walk_timer, base_tile, eat_timer, lose_timer;
unsigned char nasu_x, nasu_y, spawn_count, caught_total, fall_tick;
unsigned char bonus_active, bonus_x, bonus_y, bonus_phase, combo_window;
unsigned char rng_seed, score_dirty, title_blink, code_step, eggplant_mode;
unsigned char d0, d1, d2, d3, d4, dx, dy;

void wait_frame(void) { unsigned char s = nmi_count; while (nmi_count == s); }
unsigned char next_rand(void) { rng_seed = (rng_seed << 2) + rng_seed + 17; return rng_seed; }

void set_bg_color(unsigned char c) {
    PPU_STATUS; PPU_ADDR = 0x3F; PPU_ADDR = 0x00; PPU_DATA = c;
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}

void check_high_score(void) {
    unsigned char beat = 0;
    if (d4 != hi4) beat = (d4 > hi4);
    else if (d3 != hi3) beat = (d3 > hi3);
    else if (d2 != hi2) beat = (d2 > hi2);
    else if (d1 != hi1) beat = (d1 > hi1);
    else if (d0 != hi0) beat = (d0 > hi0);
    if (beat) { hi4 = d4; hi3 = d3; hi2 = d2; hi1 = d1; hi0 = d0; }
}

void update_score_hud(void) {
    PPU_STATUS; PPU_ADDR = 0x23; PPU_ADDR = 0x50;
    PPU_DATA = 54; PPU_DATA = 55; PPU_DATA = 56; PPU_DATA = 57; PPU_DATA = 58; PPU_DATA = 40;
    PPU_DATA = 44+d4; PPU_DATA = 44+d3; PPU_DATA = 44+d2; PPU_DATA = 44+d1; PPU_DATA = 44+d0;
    PPU_SCROLL = 0; PPU_SCROLL = 0; score_dirty = 0;
}

void spawn_falling_eggplant(void) {
    unsigned char limit = eggplant_mode ? 2 : 5;
    nasu_y = 20; nasu_x = 32 + (next_rand() & 0x7F) + (rng_seed & 0x3F);
    if (++spawn_count >= limit && !bonus_active) {
        spawn_count = 0;
        bonus_active = 1; bonus_x = 18; bonus_y = 175; bonus_phase = 0;
    }
}

void start_new_game(void) {
    clear_all_sprites(); set_bg_color(0x0F);
    player_x = 120; player_y = 175; jump_timer = 0; on_ground = 1; eat_timer = 0;
    spawn_count = 0; caught_total = 0; fall_tick = 0;
    bonus_active = 0; combo_window = 0;
    nasu_x = 140; nasu_y = 24;
    d0 = 0; d1 = 0; d2 = 0; d3 = 0; d4 = 0;
    bgm_idx = 0; bgm_tick = 14; score_dirty = 1; game_state = 1;
}

void main(void) {
    unsigned char moving, pressed;
    rng_seed = 73; game_state = 0; code_step = 0; eggplant_mode = 0;
    hi0 = 0; hi1 = 0; hi2 = 0; hi3 = 0; hi4 = 0;
    init_audio(); clear_all_sprites(); build_title_screen();

    PPU_STATUS; PPU_ADDR = 0x3F; PPU_ADDR = 0x00;
    PPU_DATA = 0x0F; PPU_DATA = 0x1A; PPU_DATA = 0x0A; PPU_DATA = 0x30;
    PPU_DATA = 0x0F; PPU_DATA = 0x16; PPU_DATA = 0x06; PPU_DATA = 0x25;
    PPU_DATA = 0x0F; PPU_DATA = 0x04; PPU_DATA = 0x24; PPU_DATA = 0x30;
    PPU_ADDR = 0x3F; PPU_ADDR = 0x10;
    PPU_DATA = 0x0F; PPU_DATA = 0x06; PPU_DATA = 0x16; PPU_DATA = 0x26;
    PPU_DATA = 0x0F; PPU_DATA = 0x0F; PPU_DATA = 0x14; PPU_DATA = 0x2A;
    PPU_DATA = 0x0F; PPU_DATA = 0x30; PPU_DATA = 0x30; PPU_DATA = 0x30;
    PPU_DATA = 0x0F; PPU_DATA = 0x0F; PPU_DATA = 0x16; PPU_DATA = 0x2A;
    PPU_SCROLL = 0; PPU_SCROLL = 0; PPU_CTRL = 0x80; PPU_MASK = 0x1E;

    while (1) {
        wait_frame();
        update_audio(game_state == 1);
        if (score_dirty && game_state == 1) update_score_hud();
        prev_pad = pad; pad = read_pad();
        pressed = pad & (prev_pad ^ 0xFF); rng_seed++;

        if (game_state == 0) {
            if ((++title_blink & 0x0F) == 0) draw_push_start_bg((title_blink & 0x10) ? 1 : 0);
            if (pressed & (BTN_LEFT | BTN_RIGHT | BTN_UP | BTN_DOWN)) {
                if (pressed & secret_code[code_step]) {
                    if (++code_step >= 8) { eggplant_mode = 1; code_step = 0; sfx_bonus(); }
                } else code_step = (pressed & BTN_LEFT) ? 1 : 0;
            }
            if (pressed & BTN_SELECT) {
                sfx_jump(); wait_frame(); PPU_MASK = 0;
                build_instructions_screen(); game_state = 4; PPU_MASK = 0x1E; continue;
            }
            if (pressed & (BTN_START | BTN_A | BTN_B)) {
                sfx_eat(); wait_frame(); PPU_MASK = 0;
                build_stage(); start_new_game(); update_score_hud(); PPU_MASK = 0x1E;
            }
            continue;
        }

        if (game_state == 4) {
            if (pressed & (BTN_SELECT | BTN_B | BTN_A | BTN_START)) {
                sfx_jump(); wait_frame(); PPU_MASK = 0;
                build_title_screen(); game_state = 0; PPU_MASK = 0x1E;
            }
            continue;
        }

        if (game_state == 3) {
            set_bg_color((--lose_timer & 0x04) ? 0x16 : 0x0F);
            if (lose_timer == 0) {
                check_high_score(); wait_frame(); PPU_MASK = 0;
                set_bg_color(0x0F); build_game_over_screen();
                start_go_tune(); game_state = 2; PPU_MASK = 0x1E;
            }
            continue;
        }

        // State 2: Play Game Over tune, then return to Title Screen automatically!
        if (game_state == 2) {
            if (update_go_tune() || (pressed & (BTN_START | BTN_A | BTN_B))) {
                stop_bgm(); wait_frame(); PPU_MASK = 0;
                build_title_screen(); game_state = 0; PPU_MASK = 0x1E;
            }
            continue;
        }

        moving = 0;
        if ((pad & BTN_LEFT) && player_x > 20)   { player_x -= 2; facing_left = 1; moving = 1; }
        if ((pad & BTN_RIGHT) && player_x < 220) { player_x += 2; facing_left = 0; moving = 1; }
        if ((pressed & (BTN_A | BTN_B | BTN_UP)) && on_ground) { jump_timer = 16; on_ground = 0; sfx_jump(); }

        if (!on_ground) {
            if (jump_timer > 8) { player_y -= 4; jump_timer--; }
            else if (jump_timer > 0) { player_y -= 2; jump_timer--; }
            else { player_y += 3; if (player_y >= 175) { player_y = 175; on_ground = 1; } }
        }

        if (combo_window > 0) combo_window--;

        fall_tick++;
        if (caught_total >= 12) nasu_y += 2;
        else if (caught_total >= 5) nasu_y += (fall_tick & 1) ? 2 : 1;
        else nasu_y += 1;

        dx = player_x - nasu_x; dy = player_y - nasu_y;
        if (!on_ground && (dx < 14 || dx > 242) && (dy < 14 || dy > 242)) {
            sfx_eat(); d1 += 1;
            if (d1 >= 10) { d1 = 0; d2++; }
            if (d2 >= 10) { d2 = 0; d3++; }
            if (d3 >= 10) { d3 = 0; d4++; }
            if (caught_total < 200) caught_total++;
            score_dirty = 1; eat_timer = 15; combo_window = 15;
            spawn_falling_eggplant();
        } else if (nasu_y >= 177) {
            sfx_lose(); lose_timer = 48; game_state = 3; continue;
        }

        if (bonus_active) {
            if (fall_tick & 1) bonus_x += 1;
            if (++bonus_phase >= 28) { bonus_phase = 0; bonus_y = 175; }
            else if (bonus_phase < 7)  bonus_y -= 2;
            else if (bonus_phase < 14) bonus_y -= 1;
            else if (bonus_phase < 21) bonus_y += 1;
            else if (bonus_y < 175)    bonus_y += 2;

            dx = player_x - bonus_x; dy = player_y - bonus_y;
            if (!on_ground && (dx < 15 || dx > 241) && (dy < 15 || dy > 241)) {
                sfx_bonus(); bonus_active = 0; eat_timer = 15;
                if (combo_window > 0) d3 += 1;
                else d2 += 3;
                if (d2 >= 10) { d2 -= 10; d3++; }
                if (d3 >= 10) { d3 -= 10; d4++; }
                if (d4 >= 10) d4 = 9;
                score_dirty = 1;
            } else if (bonus_x >= 224) {
                bonus_active = 0;
            }
        }

        if (!on_ground) base_tile = 20;
        else if (moving) { walk_timer++; base_tile = (walk_timer & 0x08) ? 12 : 16; }
        else { walk_timer = 0; base_tile = 8; }
        if (eggplant_mode) base_tile += 16;
        else if (eat_timer > 0) { eat_timer--; base_tile += 16; }

        spr_oam = 0;  spr_x = player_x; spr_y = player_y; spr_tile = base_tile; spr_pal = 0; spr_flip = facing_left; draw_metasprite();
        spr_oam = 16; spr_x = nasu_x;   spr_y = nasu_y;   spr_tile = 4;         spr_pal = 1; spr_flip = 0; draw_metasprite();
        if (bonus_active) {
            spr_oam = 32; spr_x = bonus_x; spr_y = bonus_y; spr_tile = 4; spr_pal = 3; spr_flip = 0; draw_metasprite();
        } else {
            OAM[32] = 0xFF; OAM[36] = 0xFF; OAM[40] = 0xFF; OAM[44] = 0xFF;
        }
    }
}
