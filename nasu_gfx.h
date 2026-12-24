#define PPU_CTRL    (*(unsigned char*)0x2000)
#define PPU_MASK    (*(unsigned char*)0x2001)
#define PPU_STATUS  (*(unsigned char*)0x2002)
#define PPU_SCROLL  (*(unsigned char*)0x2005)
#define PPU_ADDR    (*(unsigned char*)0x2006)
#define PPU_DATA    (*(unsigned char*)0x2007)

#define APU_P1_CTRL (*(unsigned char*)0x4000)
#define APU_P1_SWP  (*(unsigned char*)0x4001)
#define APU_P1_LO   (*(unsigned char*)0x4002)
#define APU_P1_HI   (*(unsigned char*)0x4003)
#define APU_P2_CTRL (*(unsigned char*)0x4004)
#define APU_P2_SWP  (*(unsigned char*)0x4005)
#define APU_P2_LO   (*(unsigned char*)0x4006)
#define APU_P2_HI   (*(unsigned char*)0x4007)
#define APU_NOISE_C (*(unsigned char*)0x400C)
#define APU_NOISE_P (*(unsigned char*)0x400E)
#define APU_NOISE_L (*(unsigned char*)0x400F)
#define APU_STATUS  (*(unsigned char*)0x4015)

unsigned char* const OAM = (unsigned char*)0x0200;

#define BTN_A       0x80
#define BTN_B       0x40
#define BTN_SELECT  0x20
#define BTN_START   0x10
#define BTN_UP      0x08
#define BTN_DOWN    0x04
#define BTN_LEFT    0x02
#define BTN_RIGHT   0x01

const unsigned char go_tiles[9]    = {59, 60, 61, 62, 0, 63, 64, 62, 65};
const unsigned char push_tiles[10] = {66, 67, 68, 69, 0, 68, 70, 60, 65, 70};
const unsigned char hi_label[10]   = {69, 87, 59, 69, 0, 68, 88, 63, 65, 62};
const unsigned char help_hint[10]  = {67, 0, 88, 63, 89, 70, 65, 63, 90, 68};
// (C)2004 KIKIYAMA -> Tile 96=(C), 44=0..53=9 on grass / 0..9 sky? Let's use 96, 63(O), 63(O), 60(A)? No, let's use crisp sky-style tiles!
const unsigned char copy_tiles[14] = {96, 63, 63, 60, 0, 92, 87, 92, 87, 97, 60, 61, 60, 0};

const unsigned char inst_hdr[8]   = {88, 63, 89, 70, 65, 63, 90, 68};
const unsigned char inst_pc1[11]  = {66, 88, 0, 60, 0, 91, 0, 61, 63, 64, 62};
const unsigned char inst_pc2[11]  = {0, 0, 0, 67, 0, 92, 0, 93, 67, 61, 66};
const unsigned char inst_pc3[10]  = {0, 0, 0, 87, 0, 68, 70, 60, 65, 70};
const unsigned char inst_fc1[11]  = {95, 88, 0, 66, 60, 91, 0, 61, 63, 64, 62};
const unsigned char inst_fc2[11]  = {0, 0, 0, 60, 0, 94, 0, 93, 67, 61, 66};
const unsigned char inst_back[12] = {66, 65, 62, 68, 68, 0, 67, 0, 94, 60, 88, 92};

const unsigned char bgm_lo[32] = {
    0xD5,0xA9,0x8E,0xA9,0x7E,0x8E,0xA9,0, 0xBD,0x9F,0x7E,0x9F,0x8E,0xA9,0xBD,0,
    0xD5,0xA9,0x8E,0x7E,0x6A,0x7E,0x8E,0xA9, 0x9F,0x8E,0xA9,0xBD,0xD5,0,0xD5,0
};
const unsigned char bgm_hi[32] = {
    0,0,0,0,0,0,0,0xFF, 0,0,0,0,0,0,0,0xFF, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0xFF,0,0xFF
};

// Descending Game Over melody (12 steps; returns 1 when finished!)
const unsigned char go_bgm_lo[12] = { 0x8E, 0x9F, 0xA9, 0xBD, 0xD5, 0xE2, 0xFD, 0x1C, 0x3B, 0x5B, 0x5B, 0x00 };
const unsigned char go_bgm_hi[12] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0xFF };

unsigned char spr_oam, spr_x, spr_y, spr_tile, spr_pal, spr_flip;
unsigned char row, col, bgm_idx, bgm_tick, sfx_timer, sfx_type, hi0, hi1, hi2, hi3, hi4;
unsigned char go_idx, go_tick;

void init_audio(void) { APU_STATUS = 0x0B; APU_P2_SWP = 0x08; }
void stop_bgm(void)   { APU_P2_CTRL = 0x30; }

void start_go_tune(void) { go_idx = 0; go_tick = 11; }

unsigned char update_go_tune(void) {
    if (++go_tick >= 12) {
        go_tick = 0;
        if (go_idx >= 12) { stop_bgm(); return 1; } // Tune finished!
        if (go_bgm_hi[go_idx] == 0xFF) APU_P2_CTRL = 0x30;
        else { APU_P2_CTRL = 0x87; APU_P2_LO = go_bgm_lo[go_idx]; APU_P2_HI = 0x40 | go_bgm_hi[go_idx]; }
        go_idx++;
    }
    return 0;
}

void update_audio(unsigned char playing) {
    if (sfx_timer > 0) {
        sfx_timer--;
        if (sfx_type == 1 && sfx_timer == 7) { APU_P1_CTRL = 0x9A; APU_P1_SWP = 0x08; APU_P1_LO = 0x47; APU_P1_HI = 0x30; }
        else if (sfx_type == 2) {
            if (sfx_timer == 18) { APU_P1_LO = 0x6A; APU_P1_HI = 0x30; }
            else if (sfx_timer == 12) { APU_P1_LO = 0x54; APU_P1_HI = 0x30; }
            else if (sfx_timer == 6) { APU_P1_LO = 0x35; APU_P1_HI = 0x40; }
        }
    }
    if (!playing) return;
    if (++bgm_tick >= 15) {
        bgm_tick = 0;
        if (bgm_hi[bgm_idx] == 0xFF) APU_P2_CTRL = 0x30;
        else { APU_P2_CTRL = 0x85; APU_P2_LO = bgm_lo[bgm_idx]; APU_P2_HI = 0x38; }
        if (++bgm_idx >= 32) bgm_idx = 0;
    }
}

void sfx_jump(void)  { sfx_type = 0; sfx_timer = 0;  APU_P1_CTRL = 0x8C; APU_P1_SWP = 0x8C; APU_P1_LO = 0x98; APU_P1_HI = 0x30; }
void sfx_eat(void)   { sfx_type = 1; sfx_timer = 14; APU_P1_CTRL = 0x9A; APU_P1_SWP = 0x08; APU_P1_LO = 0x6A; APU_P1_HI = 0x30; }
void sfx_bonus(void) { sfx_type = 2; sfx_timer = 24; APU_P1_CTRL = 0x9A; APU_P1_SWP = 0x08; APU_P1_LO = 0x8E; APU_P1_HI = 0x30; }
void sfx_lose(void)  { stop_bgm(); sfx_type = 0; sfx_timer = 0; APU_P1_CTRL = 0x99; APU_P1_SWP = 0x85; APU_P1_LO = 0xF0; APU_P1_HI = 0x78; APU_NOISE_C = 0x19; APU_NOISE_P = 0x0D; APU_NOISE_L = 0x78; }

void clear_all_sprites(void) { unsigned char i = 0; do { OAM[i] = 0xFF; i += 4; } while (i != 0); }

void draw_metasprite(void) {
    unsigned char a = spr_pal | (spr_flip ? 0x40 : 0);
    OAM[spr_oam+0]=spr_y;   OAM[spr_oam+1]=spr_flip?spr_tile+1:spr_tile;   OAM[spr_oam+2]=a; OAM[spr_oam+3]=spr_x;
    OAM[spr_oam+4]=spr_y;   OAM[spr_oam+5]=spr_flip?spr_tile:spr_tile+1;   OAM[spr_oam+6]=a; OAM[spr_oam+7]=spr_x+8;
    OAM[spr_oam+8]=spr_y+8; OAM[spr_oam+9]=spr_flip?spr_tile+3:spr_tile+2; OAM[spr_oam+10]=a;OAM[spr_oam+11]=spr_x;
    OAM[spr_oam+12]=spr_y+8;OAM[spr_oam+13]=spr_flip?spr_tile+2:spr_tile+3;OAM[spr_oam+14]=a;OAM[spr_oam+15]=spr_x+8;
}

void draw_push_start_bg(unsigned char show) {
    unsigned char i; PPU_STATUS; PPU_ADDR = 0x22; PPU_ADDR = 0x0B;
    for (i = 0; i < 10; i++) PPU_DATA = show ? push_tiles[i] : 0;
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}

void build_game_over_screen(void) {
    unsigned char i; clear_all_sprites(); PPU_STATUS; PPU_ADDR = 0x20; PPU_ADDR = 0x00;
    for (row = 0; row < 30; row++) for (col = 0; col < 32; col++) PPU_DATA = 0;
    PPU_STATUS; PPU_ADDR = 0x21; PPU_ADDR = 0xCB;
    for (i = 0; i < 9; i++) PPU_DATA = go_tiles[i];
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}

void build_instructions_screen(void) {
    unsigned char i; clear_all_sprites(); PPU_STATUS; PPU_ADDR = 0x20; PPU_ADDR = 0x00;
    for (row = 0; row < 30; row++) for (col = 0; col < 32; col++)
        PPU_DATA = (((row==1||row==28)&&col>=1&&col<=30)||((col==1||col==30)&&row>=1&&row<=28)) ? 41 : 0;
    PPU_ADDR = 0x23; PPU_ADDR = 0xC0; for (row = 0; row < 64; row++) PPU_DATA = 0x55;
    PPU_STATUS; PPU_ADDR = 0x20; PPU_ADDR = 0x8C; for (i = 0; i < 8; i++)  PPU_DATA = inst_hdr[i];
    PPU_ADDR = 0x21; PPU_ADDR = 0x07; for (i = 0; i < 11; i++) PPU_DATA = inst_pc1[i];
    PPU_ADDR = 0x21; PPU_ADDR = 0x47; for (i = 0; i < 11; i++) PPU_DATA = inst_pc2[i];
    PPU_ADDR = 0x21; PPU_ADDR = 0x87; for (i = 0; i < 10; i++) PPU_DATA = inst_pc3[i];
    PPU_ADDR = 0x22; PPU_ADDR = 0x07; for (i = 0; i < 11; i++) PPU_DATA = inst_fc1[i];
    PPU_ADDR = 0x22; PPU_ADDR = 0x47; for (i = 0; i < 11; i++) PPU_DATA = inst_fc2[i];
    PPU_ADDR = 0x23; PPU_ADDR = 0x0A; for (i = 0; i < 12; i++) PPU_DATA = inst_back[i];
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}

void build_title_screen(void) {
    unsigned char i; PPU_STATUS; PPU_ADDR = 0x20; PPU_ADDR = 0x00;
    for (row = 0; row < 30; row++) {
        for (col = 0; col < 32; col++) {
            if (((row==1||row==28)&&col>=1&&col<=30)||((col==1||col==30)&&row>=1&&row<=28)) PPU_DATA = 41;
            else if (row==6&&col==10) PPU_DATA=71; else if (row==6&&col==11) PPU_DATA=72;
            else if (row==7&&col==10) PPU_DATA=73; else if (row==7&&col==11) PPU_DATA=74;
            else if (row==6&&col==13) PPU_DATA=75; else if (row==6&&col==14) PPU_DATA=76;
            else if (row==7&&col==13) PPU_DATA=77; else if (row==7&&col==14) PPU_DATA=78;
            else if (row==6&&col==16) PPU_DATA=79; else if (row==6&&col==17) PPU_DATA=80;
            else if (row==7&&col==16) PPU_DATA=81; else if (row==7&&col==17) PPU_DATA=82;
            else if (row==6&&col==19) PPU_DATA=83; else if (row==6&&col==20) PPU_DATA=84;
            else if (row==7&&col==19) PPU_DATA=85; else if (row==7&&col==20) PPU_DATA=86;
            else PPU_DATA = 0;
        }
    }
    PPU_ADDR = 0x23; PPU_ADDR = 0xC0;
    for (row = 0; row < 64; row++) PPU_DATA = (row >= 8 && row <= 23) ? 0xAA : 0x55;
    PPU_STATUS; PPU_ADDR = 0x21; PPU_ADDR = 0x88;
    for (i = 0; i < 10; i++) PPU_DATA = hi_label[i];
    PPU_DATA = 0; PPU_DATA = 87+hi4; PPU_DATA = 87+hi3; PPU_DATA = 87+hi2; PPU_DATA = 87+hi1; PPU_DATA = 87+hi0;
    PPU_STATUS; PPU_ADDR = 0x22; PPU_ADDR = 0x8B;
    for (i = 0; i < 10; i++) PPU_DATA = help_hint[i];
    // (C)2004 KIKIYAMA on Row 25, Col 9 ($2329) -> 96=(C), 98=2, 99=0, 100=4
    PPU_STATUS; PPU_ADDR = 0x23; PPU_ADDR = 0x29;
    PPU_DATA = 96; PPU_DATA = 98; PPU_DATA = 99; PPU_DATA = 99; PPU_DATA = 100; PPU_DATA = 0;
    PPU_DATA = 92; PPU_DATA = 87; PPU_DATA = 92; PPU_DATA = 87; PPU_DATA = 97; PPU_DATA = 60; PPU_DATA = 61; PPU_DATA = 60;
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}

void build_stage(void) {
    PPU_STATUS; PPU_ADDR = 0x20; PPU_ADDR = 0x00;
    for (row = 0; row < 30; row++) {
        for (col = 0; col < 32; col++) {
            if (((row==1||row==28)&&col>=1&&col<=30)||((col==1||col==30)&&row>=1&&row<=28)) PPU_DATA = 41;
            else if (row>=24&&row<=27&&col>=2&&col<=29) PPU_DATA = 40;
            else if (row==10&&col==6) PPU_DATA=42; else if (row==10&&col==7) PPU_DATA=43;
            else if (row==8&&col==21) PPU_DATA=42; else if (row==8&&col==22) PPU_DATA=43;
            else PPU_DATA = 0;
        }
    }
    PPU_ADDR = 0x23; PPU_ADDR = 0xC0;
    for (row = 0; row < 64; row++) PPU_DATA = (row < 48) ? 0x55 : 0x00;
    PPU_SCROLL = 0; PPU_SCROLL = 0;
}
