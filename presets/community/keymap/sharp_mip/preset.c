/* KEYMAP: 5-column split layout with the last pressed key highlighted.
 * Sharp MiP 68x160. The preset API has no keymap or held-key matrix, so edit
 * KEYS[] below to match your layers. A key stays highlighted until the next
 * one. Each entry: {cap (max 2 chars), last_key labels separated by '|'}.
 */
#include "mip_canvas.h"

typedef struct { const char *cap, *match; } kmk_key_t;
typedef struct { kmk_key_t row[3][5], thumb[3]; } kmk_half_t;
#define K(c) {c, c}
#define SPC {"SP", "SPACE"}
#define ENT {"EN", "ENTER|RETURN"}
#define TAB {"TB", "TAB"}
#define BSP {"BS", "BACKSPACE|BSPC"}
#define ESC {"ES", "ESC|ESCAPE"}
#define DEL {"DL", "DELETE|DEL"}
#define NO {"", ""}

#define LAYERS 3
/* [layer][0 = left, 1 = right] */
static const kmk_half_t KEYS[LAYERS][2] = {
    {   /* 0: base (QWERTY) */
        {{{K("Q"), K("W"), K("E"), K("R"), K("T")},
          {K("A"), K("S"), K("D"), K("F"), K("G")},
          {K("Z"), K("X"), K("C"), K("V"), K("B")}},
         {ESC, TAB, SPC}},
        {{{K("Y"), K("U"), K("I"), K("O"), K("P")},
          {K("H"), K("J"), K("K"), K("L"), K(";")},
          {K("N"), K("M"), K(","), K("."), K("/")}},
         {ENT, BSP, DEL}},
    },
    {   /* 1: numbers and arrows */
        {{{K("1"), K("2"), K("3"), K("4"), K("5")},
          {TAB, {"HM", "HOME"}, {"PU", "PAGEUP|PGUP"}, {"PD", "PAGEDOWN|PGDN"}, {"ND", "END"}},
          {NO, NO, NO, NO, NO}},
         {ESC, TAB, SPC}},
        {{{K("6"), K("7"), K("8"), K("9"), K("0")},
          {{"<-", "LEFT|ARROWLEFT"}, {"DN", "DOWN|ARROWDOWN"}, {"UP", "UP|ARROWUP"},
           {"->", "RIGHT|ARROWRIGHT"}, NO},
          {NO, NO, NO, NO, NO}},
         {ENT, BSP, DEL}},
    },
    {   /* 2: symbols */
        {{{K("!"), K("@"), K("#"), K("$"), K("%")},
          {K("`"), K("~"), K("'"), K("\""), K("|")},
          {NO, NO, NO, NO, NO}},
         {ESC, TAB, SPC}},
        {{{K("^"), K("&"), K("*"), K("("), K(")")},
          {K("-"), K("="), K("["), K("]"), K("\\")},
          {K("_"), K("+"), K("{"), K("}"), NO}},
         {ENT, BSP, DEL}},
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

static void key(uint8_t *fb, int x, int y, const kmk_key_t *k, const char *last) {
    int hit = matches(k->match, last);
    if (hit) ksm_fill_rect(fb, x, y + 1, 13, 13, 1);
    else ksm_fill_rect(fb, x + 2, y + 13, 9, 1, 1);      /* keycap base */
    int n = slen(k->cap, 2);
    if (n) text(fb, x + (n == 1 ? 4 : 1), y + 4, 1, k->cap, n, hit ? 0 : 1);
}

static void half(uint8_t *fb, const ksm_state_t *s, int right) {
    /* Column stagger, left to right */
    static const uint8_t STAG[2][5] = {{8, 6, 0, 3, 5}, {5, 3, 0, 6, 8}};
    ksm_clear(fb);
    centered(fb, 3, 1, s->layer_name, 11);
    ksm_fill_rect(fb, 0, 13, 68, 1, 1);

    const char *last = base_key(s->last_key);
    if (s->layer < LAYERS) {
        const kmk_half_t *h = &KEYS[s->layer][right];
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 5; c++)
                key(fb, 1 + c * 13, 24 + r * 15 + STAG[right][c], &h->row[r][c], last);
        for (int i = 0; i < 3; i++)                    /* thumbs, inner side */
            key(fb, (right ? 1 : 27) + i * 13, 80, &h->thumb[i], last);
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
