/* KEYMAP: your Corne Choc Pro BT layers, with the active key highlighted.
 * Sharp MiP 68x160. The preset API has no keymap or held-key matrix, so the
 * layers are copied into KEYS[]. Highlighted: the last key, and the thumb
 * holding the current layer. Shift shows shifted characters. Combos are not
 * drawn. Glyphs: DejaVu Sans (https://dejavu-fonts.github.io), Bitstream
 * Vera / DejaVu font license.
 */
#include "mip_canvas.h"

typedef struct {
    const char *cap, *match;   /* text cap and last_key labels ('|' separated) */
    uint8_t glyph;             /* 1-based GLYPHS index, 0 = use cap */
    const char *scap;          /* shown while Shift is held */
    uint8_t sglyph;
} kmk_key_t;
typedef struct { kmk_key_t row[3][5], thumb[3]; } kmk_half_t;

/* 1-bit glyphs rasterized from DejaVu Sans (see header), MSB = left */
static const struct { uint8_t w, h; uint16_t row[13]; } GLYPHS[] = {
    {6, 10, {0x4000, 0x2000, 0x0000, 0xF800, 0x0800, 0x0C00, 0x7C00, 0x8C00, 0x8C00, 0xFC00}},
    {6, 10, {0x1800, 0x1000, 0x0000, 0x7800, 0xCC00, 0x8400, 0xFC00, 0x8000, 0xC400, 0x7800}},
    {6, 10, {0x6000, 0x3000, 0x0000, 0x7800, 0xCC00, 0x8400, 0xFC00, 0x8000, 0xC400, 0x7800}},
    {6, 10, {0x3000, 0x4800, 0x0000, 0x8400, 0x8400, 0x8400, 0x8400, 0x8400, 0xCC00, 0x7C00}},
    {6, 10, {0x6000, 0x3000, 0x0000, 0x8400, 0x8400, 0x8400, 0x8400, 0x8400, 0xCC00, 0x7C00}},
    {6, 10, {0x3000, 0x4800, 0x0000, 0x7800, 0xCC00, 0x8400, 0x8400, 0x8400, 0xCC00, 0x7800}},
    {11, 7, {0x7B80, 0xCE40, 0x8C60, 0x8FE0, 0x8C00, 0xCE40, 0x7BC0}},
    {5, 10, {0x7800, 0xC800, 0x8000, 0x8000, 0x8000, 0xC800, 0x7800, 0x1000, 0x1000, 0x3000}},
    {6, 10, {0x3000, 0x6800, 0x0000, 0x7800, 0xCC00, 0x8400, 0xFC00, 0x8000, 0xC400, 0x7800}},
    {4, 10, {0x6000, 0xB000, 0x0000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000}},
    {4, 5, {0x2000, 0x3000, 0x1000, 0x3000, 0xE000}},
    {4, 8, {0x4000, 0x0000, 0x0000, 0x2000, 0x3000, 0x1000, 0x3000, 0xE000}},
    {11, 7, {0x00E0, 0x0120, 0x8620, 0x87C0, 0x8C00, 0xD800, 0x7000}},
    {11, 8, {0x0200, 0x00E0, 0x0120, 0x8620, 0x87C0, 0x8C00, 0xD800, 0x7000}},
    {10, 7, {0x0800, 0x0000, 0x1400, 0x8040, 0x8040, 0xC1C0, 0x7F00}},
    {9, 11, {0x0180, 0x0180, 0x0300, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF000}},
    {8, 11, {0x0A00, 0x0000, 0x0E00, 0x0900, 0x0F00, 0x8700, 0x8100, 0x8300, 0x8600, 0xFC00, 0x7000}},
    {9, 11, {0x0180, 0x0180, 0x0300, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF000}},
    {11, 9, {0x0040, 0x0000, 0x00E0, 0x01A0, 0x81A0, 0x80E0, 0x8060, 0xFFC0, 0x3E00}},
    {9, 11, {0x0180, 0x0580, 0x0780, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF000}},
    {10, 7, {0x0600, 0x0000, 0x0940, 0x8940, 0x8FC0, 0x8800, 0xF000}},
    {9, 3, {0xF000, 0x0080, 0x0600}},
    {10, 5, {0x0940, 0x8940, 0x8FC0, 0x8800, 0xF000}},
    {9, 4, {0xF000, 0x0180, 0x0000, 0x0780}},
    {8, 8, {0x0F00, 0x1800, 0x0E00, 0x8300, 0x8300, 0xFE00, 0x7800, 0x2800}},
    {9, 9, {0x0380, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF000}},
    {7, 12, {0x0200, 0x0200, 0x0200, 0x0200, 0x0200, 0x0200, 0x0200, 0x0200, 0x8200, 0x8600, 0xCC00, 0x7800}},
    {4, 12, {0xF000, 0x0000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000}},
    {8, 7, {0x0F00, 0x1800, 0x0E00, 0x8300, 0x8300, 0xFE00, 0x7800}},
    {9, 11, {0x0380, 0x0480, 0x0380, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF000}},
    {8, 9, {0x6000, 0x6000, 0x4F00, 0x1800, 0x0E00, 0x8300, 0x8300, 0xFE00, 0x7800}},
    {10, 10, {0x2000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3380, 0x37C0, 0x3C40, 0x39C0, 0xFF80}},
    {10, 10, {0x2000, 0x3000, 0x3000, 0x3000, 0x3400, 0x3380, 0x37C0, 0x3C40, 0x39C0, 0xFF80}},
    {7, 7, {0x0400, 0x0600, 0x0600, 0x0400, 0x0C00, 0x1800, 0xF000}},
    {7, 9, {0x0400, 0x0000, 0x0400, 0x0600, 0x0600, 0x0400, 0x0C00, 0x1800, 0xF000}},
    {7, 11, {0x1000, 0x0000, 0x3800, 0xFC00, 0x3000, 0x4000, 0xC000, 0xC000, 0xC000, 0x6000, 0x3E00}},
    {11, 2, {0xC460, 0xC460}},
    {4, 5, {0x7000, 0xC000, 0xC000, 0x7000, 0xE000}},
    {2, 13, {0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x0000, 0x8000, 0xC000}},
    {7, 10, {0x3000, 0x6000, 0xC000, 0xFC00, 0x7000, 0xC000, 0x8000, 0x8000, 0xC000, 0x7E00}},
    {7, 12, {0x4000, 0x0000, 0x3000, 0x6000, 0xC000, 0xFC00, 0x7000, 0xC000, 0x8000, 0x8000, 0xC000, 0x7E00}},
    {5, 5, {0x6000, 0xF000, 0x9800, 0x9800, 0xF000}},
    {6, 7, {0x1C00, 0x3400, 0x3400, 0x1C00, 0x0400, 0x1C00, 0xF000}},
    {6, 10, {0x1000, 0x1800, 0x1000, 0x1C00, 0x3400, 0x3400, 0x1C00, 0x0400, 0x1C00, 0xF000}},
    {5, 7, {0x6000, 0x0000, 0x6000, 0xF000, 0x9800, 0x9800, 0xF000}},
    {2, 8, {0x4000, 0xC000, 0xC000, 0x0000, 0x0000, 0x0000, 0x4000, 0xC000}},
    {1, 10, {0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000}},
    {2, 12, {0x8000, 0xC000, 0xC000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000}},
    {8, 8, {0x1000, 0x0200, 0x0200, 0x8300, 0x8300, 0x8200, 0xC600, 0x7C00}},
    {6, 8, {0x1800, 0x3C00, 0x2400, 0xFC00, 0x9800, 0x8000, 0x8000, 0x8000}},
    {11, 8, {0x00E0, 0x01A0, 0x81A0, 0x80E0, 0x8060, 0xFFC0, 0x3E00, 0x0C00}},
    {8, 10, {0x0100, 0x0100, 0x0100, 0x0900, 0x0900, 0x1900, 0x0100, 0x8100, 0x8300, 0xFE00}},
    {2, 7, {0xC000, 0xC000, 0x0000, 0x0000, 0x0000, 0xC000, 0xC000}},
    {7, 9, {0x3800, 0xFC00, 0x3000, 0x4000, 0xC000, 0xC000, 0xC000, 0x6000, 0x3E00}},
    {10, 8, {0x8040, 0x8040, 0xC1C0, 0x7F00, 0x0000, 0x1400, 0x0000, 0x0800}},
    {7, 9, {0x3800, 0xFC00, 0x3000, 0x4000, 0xC000, 0xC800, 0xC000, 0x6000, 0x3E00}},
    {8, 13, {0x0400, 0x0000, 0x0A00, 0x0000, 0x0E00, 0x0900, 0x0F00, 0x8700, 0x8100, 0x8300, 0x8600, 0xFC00, 0x7000}},
    {2, 2, {0xC000, 0xC000}},
    {2, 3, {0x4000, 0xC000, 0xC000}},
    {5, 10, {0x7000, 0xF800, 0x8000, 0xC000, 0x6000, 0x2000, 0x2000, 0x0000, 0x2000, 0x3000}},
    {1, 9, {0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x0000, 0x8000, 0x8000}},
};

#define LAYERS 8
/* [layer][0 = left, 1 = right], from corne36bt_0154.keymap */
static const kmk_half_t KEYS[LAYERS][2] = {
    {   /* 0 */
        {{{{"Q","Q",0,NULL,0}, {"W","W",0,NULL,0}, {"E","E",0,NULL,0}, {"R","R",0,NULL,0}, {"T","T",0,NULL,0}},
          {{"A","A",0,NULL,0}, {"S","S",0,NULL,0}, {"D","D",0,NULL,0}, {"F","F",0,NULL,0}, {"G","G",0,NULL,0}},
          {{"Z","Z",0,NULL,0}, {"X","X",0,NULL,0}, {"C","C",0,NULL,0}, {"V","V",0,NULL,0}, {"B","B",0,NULL,0}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {"TB","TAB",0,NULL,0}, {"RT","ENTER|RETURN",0,NULL,0}}},
        {{{{"Y","Y",0,NULL,0}, {"U","U",0,NULL,0}, {"I","I",0,NULL,0}, {"O","O",0,NULL,0}, {"P","P",0,NULL,0}},
          {{"H","H",0,NULL,0}, {"J","J",0,NULL,0}, {"K","K",0,NULL,0}, {"L","L",0,NULL,0}, {"'","'",0,NULL,0}},
          {{"N","N",0,NULL,0}, {"M","M",0,NULL,0}, {",",",",0,NULL,0}, {".",".",0,NULL,0}, {"/","/",0,NULL,0}}},
          {{"SP","SPACE",0,NULL,0}, {"BS","BACKSPACE|BSPC",0,NULL,0}, {0}}},
    },
    {   /* 1 */
        {{{{NULL,"",1,NULL,0}, {NULL,"",2,NULL,0}, {NULL,"",3,NULL,0}, {NULL,"",4,NULL,0}, {NULL,"",5,NULL,0}},
          {{"GU","GU",0,NULL,0}, {"AL","AL",0,NULL,0}, {"CT","CT",0,NULL,0}, {"SH","SH",0,NULL,0}, {NULL,"",6,NULL,0}},
          {{NULL,"",7,NULL,0}, {0}, {NULL,"",8,NULL,0}, {NULL,"",9,NULL,0}, {NULL,"",10,NULL,0}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {"TB","TAB",0,NULL,0}, {"RT","ENTER|RETURN",0,NULL,0}}},
        {{{{"IN","INSERT|INS",0,NULL,0}, {0}, {"SI","SI",0,NULL,0}, {0}, {0}},
          {{"<-","LEFT|ARROWLEFT",0,NULL,0}, {"DN","DOWN|ARROWDOWN",0,NULL,0}, {"UP","UP|ARROWUP",0,NULL,0}, {"->","RIGHT|ARROWRIGHT",0,NULL,0}, {0}},
          {{"HM","HOME",0,NULL,0}, {"PD","PAGEDOWN|PGDN",0,NULL,0}, {"PU","PAGEUP|PGUP",0,NULL,0}, {"ND","END",0,NULL,0}, {0}}},
          {{"SP","SPACE",0,NULL,0}, {"BS","BS",0,"DL",0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 2 */
        {{{{"1","1",0,NULL,0}, {"2","2",0,NULL,0}, {"3","3",0,NULL,0}, {"4","4",0,NULL,0}, {"5","5",0,NULL,0}},
          {{"GU","GU",0,NULL,0}, {"AL","AL",0,NULL,0}, {"CT","CT",0,NULL,0}, {"SH","SH",0,NULL,0}, {"-","-",0,NULL,0}},
          {{"i3","i3",0,NULL,0}, {0}, {0}, {0}, {"`","`",0,NULL,0}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {"TB","TAB",0,NULL,0}, {"RT","ENTER|RETURN",0,NULL,0}}},
        {{{{"6","6",0,NULL,0}, {"7","7",0,NULL,0}, {"8","8",0,NULL,0}, {"9","9",0,NULL,0}, {"0","0",0,NULL,0}},
          {{"=","=",0,NULL,0}, {"SH","SH",0,NULL,0}, {"CT","CT",0,NULL,0}, {"AL","AL",0,NULL,0}, {"GU","GU",0,NULL,0}},
          {{0}, {0}, {0}, {0}, {0}}},
          {{"SP","SPACE",0,NULL,0}, {"BS","BS",0,"DL",0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 3 */
        {{{{0}, {0}, {"RP","RP",0,NULL,0}, {0}, {0}},
          {{0}, {0}, {"CT","CT",0,NULL,0}, {"SH","SH",0,NULL,0}, {"LC","LC",0,NULL,0}},
          {{0}, {"CT","CT",0,NULL,0}, {"CP","CP",0,NULL,0}, {"PS","PS",0,NULL,0}, {0}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {0}, {"RT","ENTER|RETURN",0,NULL,0}}},
        {{{{0}, {"LC","LC",0,NULL,0}, {"MC","MC",0,NULL,0}, {"RC","RC",0,NULL,0}, {"UN","UN",0,NULL,0}},
          {{"M<","M<",0,NULL,0}, {"MD","MD",0,NULL,0}, {"MU","MU",0,NULL,0}, {"M>","M>",0,NULL,0}, {"RE","RE",0,NULL,0}},
          {{"SD","SD",0,NULL,0}, {"SU","SU",0,NULL,0}, {0}, {0}, {0}}},
          {{"LC","LC",0,NULL,0}, {0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 4 */
        {{{{"F1","F1",0,NULL,0}, {"F2","F2",0,NULL,0}, {"F3","F3",0,NULL,0}, {"F4","F4",0,NULL,0}, {"F5","F5",0,NULL,0}},
          {{0}, {"AL","AL",0,NULL,0}, {"CT","CT",0,NULL,0}, {"SH","SH",0,NULL,0}, {"CL","CL",0,NULL,0}},
          {{0}, {0}, {0}, {0}, {"^P","^P",0,NULL,0}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {0}, {0}}},
        {{{{"F6","F6",0,NULL,0}, {"F7","F7",0,NULL,0}, {"F8","F8",0,NULL,0}, {"F9","F9",0,NULL,0}, {"10","F10",0,NULL,0}},
          {{0}, {"SH","SH",0,NULL,0}, {"CT","CT",0,NULL,0}, {"AL","AL",0,NULL,0}, {"11","F11",0,NULL,0}},
          {{"PS","PS",0,NULL,0}, {0}, {0}, {0}, {"12","F12",0,NULL,0}}},
          {{0}, {0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 5 */
        {{{{"B1","B1",0,NULL,0}, {"B2","B2",0,NULL,0}, {"B3","B3",0,NULL,0}, {"B4","B4",0,NULL,0}, {"B5","B5",0,NULL,0}},
          {{0}, {0}, {0}, {0}, {0}},
          {{"RS","RS",0,NULL,0}, {"BL","BL",0,NULL,0}, {0}, {0}, {0}}},
          {{0}, {0}, {0}}},
        {{{{"RT","RT",0,NULL,0}, {"R-","R-",0,NULL,0}, {"R+","R+",0,NULL,0}, {0}, {0}},
          {{0}, {"MU","MU",0,NULL,0}, {"V-","V-",0,NULL,0}, {"V+","V+",0,NULL,0}, {0}},
          {{0}, {"D-","D-",0,NULL,0}, {"D+","D+",0,NULL,0}, {0}, {"BC","BC",0,NULL,0}}},
          {{0}, {0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 6 */
        {{{{NULL,"",11,NULL,12}, {NULL,"",13,NULL,14}, {NULL,"",15,NULL,16}, {NULL,"",17,NULL,18}, {NULL,"",19,NULL,20}},
          {{NULL,"",21,NULL,22}, {NULL,"",23,NULL,24}, {NULL,"",25,NULL,26}, {0}, {NULL,"",27,NULL,28}},
          {{NULL,"",29,NULL,30}, {NULL,"",31,"BSM",0}, {NULL,"",32,NULL,33}, {NULL,"",34,NULL,35}, {NULL,"",36,NULL,37}}},
          {{"ES","ESC|ESCAPE",0,NULL,0}, {"TB","TAB",0,NULL,0}, {"RT","ENTER|RETURN",0,NULL,0}}},
        {{{{NULL,"",38,NULL,39}, {NULL,"",40,NULL,41}, {NULL,"",42,"AS",0}, {NULL,"",43,NULL,44}, {NULL,"",45,NULL,46}},
          {{NULL,"",47,NULL,48}, {0}, {NULL,"",49,"SAW",0}, {NULL,"",50,NULL,51}, {NULL,"",52,NULL,53}},
          {{NULL,"",54,NULL,55}, {NULL,"",56,NULL,57}, {"DU","DU",0,"TGT",0}, {NULL,".",58,NULL,59}, {NULL,"",60,NULL,61}}},
          {{"SP","SPACE",0,NULL,0}, {"BS","BS",0,"DL",0}, {"^0","^0",0,NULL,0}}},
    },
    {   /* 7 */
        {{{{"T1","T1",0,NULL,0}, {"T2","T2",0,NULL,0}, {"T3","T3",0,NULL,0}, {"T4","T4",0,NULL,0}, {"T5","T5",0,NULL,0}},
          {{0}, {0}, {0}, {0}, {0}},
          {{0}, {0}, {0}, {0}, {0}}},
          {{0}, {0}, {0}}},
        {{{{"T6","T6",0,NULL,0}, {"T7","T7",0,NULL,0}, {0}, {0}, {"XK","XK",0,NULL,0}},
          {{0}, {0}, {0}, {0}, {0}},
          {{0}, {0}, {0}, {0}, {"SQ","SQ",0,NULL,0}}},
          {{0}, {0}, {"^0","^0",0,NULL,0}}},
    },
};

static char upper(char c) { return (c >= 'a' && c <= 'z') ? (char)(c - 32) : c; }

static void text(uint8_t *fb, int x, int y, int sc, const char *s, int max, uint8_t on) {
    for (int i = 0; i < max && s[i]; i++) {
        const uint8_t *g = ksm_font5x7(s[i]);
        for (int col = 0; col < 5; col++)
            for (int row = 0; row < 7; row++)
                if (g[col] & (1u << row))
                    ksm_fill_rect(fb, x + i * 6 * sc + col * sc, y + row * sc, sc, sc, on);
    }
}

static int slen(const char *s, int max) {
    int n = 0;
    while (n < max && s[n]) n++;
    return n;
}

static void centered(uint8_t *fb, int y, int sc, const char *s, int max) {
    int n = slen(s, max);
    text(fb, (68 - (n * 6 - 1) * sc) / 2, y, sc, s, n, 1);
}

/* The key part of a label such as "Ctrl+S" ("+" itself stays "+") */
static const char *base_key(const char *s) {
    const char *k = s;
    for (int i = 0; s[i]; i++)
        if (s[i] == '+' && s[i + 1]) k = s + i + 1;
    return k;
}

static int matches(const char *match, const char *key) {
    if (!*key || !*match) return 0;
    if (!key[1]) {                                     /* single character */
        if (!match[1]) return upper(match[0]) == upper(key[0]);
    }
    while (*match) {
        int i = 0;
        while (match[i] && match[i] != '|' && upper(key[i]) == match[i]) i++;
        if ((!match[i] || match[i] == '|') && !key[i]) return 1;
        while (*match && *match != '|') match++;
        if (*match) match++;
    }
    return 0;
}

static void key(uint8_t *fb, int x, int y, const kmk_key_t *k, const char *last,
                int shift, int held) {
    if (!k->cap && !k->glyph) return;                  /* &none */
    int hit = held || (k->match && matches(k->match, last));
    if (hit) ksm_fill_rect(fb, x, y, 13, 14, 1);
    else ksm_fill_rect(fb, x + 2, y + 14, 9, 1, 1);
    const char *cap = k->cap;
    int glyph = k->glyph;
    if (shift && (k->scap || k->sglyph)) { cap = k->scap; glyph = k->sglyph; }
    if (glyph) {
        int w = GLYPHS[glyph - 1].w, h = GLYPHS[glyph - 1].h;
        for (int r = 0; r < h; r++)
            for (int c = 0; c < w; c++)
                if (GLYPHS[glyph - 1].row[r] & (0x8000u >> c))
                    ksm_px(fb, x + (13 - w) / 2 + c, y + (14 - h) / 2 + r, hit ? 0 : 1);
    } else {
        int n = slen(cap, 3);
        if (n == 3) {                                  /* narrow 4 px pitch */
            for (int i = 0; i < 3; i++) {
                const uint8_t *g = ksm_font5x7(cap[i]);
                for (int c = 0; c < 3; c++)
                    for (int r = 0; r < 7; r++)
                        if (g[c * 2] & (1u << r)) ksm_px(fb, x + 1 + i * 4 + c, y + 3 + r, hit ? 0 : 1);
            }
        } else {
            text(fb, x + (n == 1 ? 4 : 1), y + 3, 1, cap, n, hit ? 0 : 1);
        }
    }
}

static void half(uint8_t *fb, const ksm_state_t *s, int right) {
    /* Column stagger, left to right */
    static const uint8_t STAG[2][5] = {{8, 6, 0, 3, 5}, {5, 3, 0, 6, 8}};
    ksm_clear(fb);
    centered(fb, 3, 1, s->layer_name, 11);
    ksm_fill_rect(fb, 0, 13, 68, 1, 1);

    const char *last = base_key(s->last_key);
    int shift = (s->mods & KSM_MOD_SHIFT) != 0;
    /* Thumb that holds each layer on the base layer: {half, thumb}, -1 = none */
    static const int8_t HOLD[LAYERS][2] = {{-1,-1},{0,1},{1,1},{0,2},{1,0},{0,0},{-1,-1},{-1,-1}};
    if (s->layer < LAYERS) {
        const kmk_half_t *h = &KEYS[s->layer][right];
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 5; c++)
                key(fb, 1 + c * 13, 22 + r * 16 + STAG[right][c], &h->row[r][c], last, shift, 0);
        for (int i = 0; i < 3; i++)
            key(fb, (right ? 1 : 27) + i * 13, 82, &h->thumb[i], last, shift,
                HOLD[s->layer][0] == right && HOLD[s->layer][1] == i);
    } else {
        centered(fb, 50, 1, "NO MAP", 6);
    }

    static const uint8_t MOD[4] = {KSM_MOD_SHIFT, KSM_MOD_CTRL, KSM_MOD_ALT, KSM_MOD_GUI};
    static const char *const NAME[4] = {"SFT", "CTL", "ALT", "GUI"};
    for (int i = 0; i < 4; i++) {
        int x = (i % 2) * 36 + 3, y = 102 + (i / 2) * 12;
        int held = (s->mods & MOD[i]) != 0;
        if (held) ksm_fill_rect(fb, x, y, 26, 11, 1);
        text(fb, x + 4, y + 2, 1, NAME[i], 3, held ? 0 : 1);
    }

    int n = slen(s->last_key, 11);                     /* big last key */
    centered(fb, 132, n <= 5 ? 2 : 1, s->last_key, n);

    uint8_t b = right ? s->peripheral_battery : s->central_battery;
    ksm_rect(fb, 4, 152, 60, 7, 1);
    if (b <= 100u) ksm_fill_rect(fb, 4, 152, b * 60 / 100, 7, 1);
}

void ksm_preset_render_left(uint8_t fb[KSM_FB_BYTES], const ksm_state_t *s) { half(fb, s, 0); }
void ksm_preset_render_right(uint8_t fb[KSM_FB_BYTES], const ksm_state_t *s) { half(fb, s, 1); }
