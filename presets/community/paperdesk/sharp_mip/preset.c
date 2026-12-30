// Animation: balanced
/* PAPER DESK: an original desktop of tabbed index cards. 68x160, integer only.
 * Left: layer card, workspace stack (BT profiles), battery jar.
 * Right: speed chart card, sticky notes for modifiers, lock tags, clipping
 * with the last key, battery jar. A pointer wanders while you type.
 * GUI: lamp off (inverted). Link lost: torn card.
 */
#include "mip_canvas.h"

#define BOX(x, y, w, h, on) ksm_fill_rect(fb, (x), (y), (w), (h), (on))

static void text(uint8_t *fb, int x, int y, int sc, const char *str, int max, uint8_t on) {
    for (int i = 0; i < max && str[i]; i++) {
        const uint8_t *g = ksm_font5x7(str[i]);
        for (int col = 0; col < 5; col++)
            for (int row = 0; row < 7; row++)
                if (g[col] & (1u << row)) BOX(x + i * 6 * sc + col * sc, y + row * sc, sc, sc, on);
    }
}

static int slen(const char *s, int max) {
    int n = 0;
    while (n < max && s[n]) n++;
    return n;
}

/* Index card: raised tab on the left, folded corner, soft shadow */
static void card(uint8_t *fb, int y, int h, const char *tab) {
    int tw = slen(tab, 8) * 6 + 5;
    BOX(1, y, tw, 10, 1);
    text(fb, 4, y + 2, 1, tab, 8, 0);
    ksm_rect(fb, 1, y + 9, 65, h - 9, 1);
    BOX(66, y + 12, 2, h - 10, 1);
    BOX(3, y + h, 65, 2, 1);
    for (int i = 0; i < 7; i++) {
        BOX(59 + i, y + 9, 7 - i, 1, 0);
        ksm_px(fb, 59 + i, y + 9 + i, 1);
    }
    BOX(59, y + 9, 1, 7, 1);
    BOX(59, y + 15, 7, 1, 1);
}

static void jar(uint8_t *fb, uint8_t b, int charging, uint32_t t) {
    ksm_rect(fb, 4, 139, 20, 20, 1);
    BOX(8, 135, 12, 4, 1);
    if (b <= 100u) BOX(6, 157 - b * 16 / 100, 16, b * 16 / 100, 1);
    if (charging)
        BOX(13, 126 + (int)(t / 150u % 3u) * 2, 2, 4, 1);  /* drip */
    char n[6] = "--";
    if (b <= 100u) ksm_format_u8(n, b, "%");
    text(fb, 29, 146, 1, n, 4, 1);
}

static void pointer(uint8_t *fb, const ksm_state_t *s) {
    if (!s->wpm) return;
    int x = 10 + (int)(s->now_ms / 90u % 80u);
    if (x > 50) x = 100 - x;
    int y = 40 + (int)(s->now_ms / 130u % 60u);
    for (int i = 0; i < 9; i++) {                      /* round pen nib */
        BOX(x, y + i, i / 2 + 3, 1, 0);
        BOX(x + 1, y + i, i / 2 + 1, 1, 1);
    }
}

static void left(uint8_t *fb, const ksm_state_t *s) {
    card(fb, 2, 48, "LAYER");
    char word[6] = {0};
    int n = slen(s->layer_name, 5);
    for (int i = 0; i < n; i++) word[i] = s->layer_name[i];
    text(fb, (67 - (n * 12 - 2)) / 2, 25, 2, word, n, 1);

    card(fb, 56, 58, "DESKS");
    for (int i = 0; i < (int)KSM_PROFILE_COUNT; i++) {
        int x = 6 + i * 11;
        int on = s->transport == KSM_TRANSPORT_BLE && i == s->active_profile;
        int y = on ? 73 : 82;                          /* active card lifts */
        ksm_rect(fb, x, y, 11, 20, 1);
        if (on) BOX(x, y, 11, 20, 1);
        char d[2] = {(char)('1' + i), 0};
        text(fb, x + 3, y + 3, 1, d, 1, on ? 0 : 1);
        if (s->profiles_bonded & (1u << i)) BOX(x + 3, 105, 5, 2, 1);
    }
    if (s->transport == KSM_TRANSPORT_USB) text(fb, 25, 104, 1, "USB", 3, 1);
    jar(fb, s->central_battery, s->central_charging, s->now_ms);
}

static void note(uint8_t *fb, int x, int y, const char *label, int held) {
    if (held) {
        BOX(x, y, 31, 15, 1);
    } else {
        ksm_rect(fb, x, y, 31, 15, 1);
    }
    text(fb, x + 7, y + 4, 1, label, 3, held ? 0 : 1);
}

static void right_side(uint8_t *fb, const ksm_state_t *s) {
    card(fb, 2, 50, "SPEED");
    char n[6];
    ksm_format_u8(n, s->wpm, "");
    text(fb, 44, 2, 1, n, 3, 1);
    for (int i = 0; i < (int)KSM_WPM_SAMPLES; i++) {
        int h = 2 + (s->wpm_history[i] > 150 ? 150 : s->wpm_history[i]) / 5;
        BOX(6 + i * 6, 48 - h, 4, h, 1);
    }
    note(fb, 2, 58, "SFT", (s->mods & KSM_MOD_SHIFT) != 0);
    note(fb, 35, 58, "CTL", (s->mods & KSM_MOD_CTRL) != 0);
    note(fb, 2, 76, "ALT", (s->mods & KSM_MOD_ALT) != 0);
    note(fb, 35, 76, "GUI", (s->mods & KSM_MOD_GUI) != 0);

    if (s->locks & KSM_LOCK_CAPS) text(fb, 2, 95, 1, "#CAPS", 5, 1);
    if (s->locks & KSM_LOCK_CAPS_WORD) text(fb, 38, 95, 1, "#WORD", 5, 1);
    if (s->locks & KSM_LOCK_NUM) text(fb, 2, 104, 1, "#NUM", 4, 1);
    if (s->locks & KSM_LOCK_SCROLL) text(fb, 38, 104, 1, "#SCR", 4, 1);

    ksm_rect(fb, 2, 113, 64, 13, 1);                   /* clipping */
    text(fb, 6, 116, 1, s->last_key, 9, 1);
    jar(fb, s->peripheral_battery, s->peripheral_charging, s->now_ms);
}

static void lamp(uint8_t *fb, const ksm_state_t *s) {
    if (!(s->mods & KSM_MOD_GUI)) return;
    for (unsigned i = 0; i < KSM_FB_BYTES; i++) fb[i] = (uint8_t)~fb[i];
}

void ksm_preset_render_left(uint8_t fb[KSM_FB_BYTES], const ksm_state_t *s) {
    ksm_clear(fb);
    left(fb, s);
    pointer(fb, s);
    lamp(fb, s);
}

void ksm_preset_render_right(uint8_t fb[KSM_FB_BYTES], const ksm_state_t *s) {
    ksm_clear(fb);
    right_side(fb, s);
    if (!s->peripheral_connected) {                    /* torn card */
        BOX(0, 56, 68, 56, 0);
        for (int x = 0; x < 68; x++) {
            int z = (x % 8 < 4) ? x % 8 : 8 - x % 8;
            BOX(x, 56 + z, 1, 2, 1);
            BOX(x, 106 + z, 1, 2, 1);
        }
        text(fb, 22, 70, 1, "LINK", 4, 1);
        text(fb, 22, 84, 1, "TORN", 4, 1);
    } else {
        pointer(fb, s);
    }
    lamp(fb, s);
}
