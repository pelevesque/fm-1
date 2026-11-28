/* SPDX-License-Identifier: MPL-2.0 */
/* A bare app: the keys play a sine (the last key wins), MASTER sets the volume, the screen shows the name.
 * Part of the unity build (device/unity.c, host/plat_host.c), after the platform: gfx.c and announce.c are in scope. */
#include "fastmath.h"

/* ------------------------------------------------------------------ sound --- */
static volatile int32_t note = -1;      /* MIDI note, -1 = none; set by the UI, played by the audio interrupt */
static float phase, level;

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    uint32_t i;
    int32_t nt = note;
    float target = nt >= 0 ? 0.25f : 0.0f;
    float inc = nt >= 0 ? 440.0f * fm_exp2f((float)(nt - 69) / 12.0f) / 44100.0f : 0.0f;
    float gain = (float)master_q12 / 4096.0f * 8300000.0f;
    for (i = 0; i < n; i++) {
        float s;
        level += (target - level) * 0.002f;           /* ~10 ms attack and release: no clicks */
        phase += inc;
        if (phase >= 1.0f)
            phase -= 1.0f;
        s = fm_sinf(phase * 6.2831853f) * level * gain;
        lr[2 * i] = lr[2 * i + 1] = (int32_t)s;
    }
}

void app_panic(void)
{
    note = -1;
    level = 0.0f;
}

void app_init(void) {}

/* --------------------------------------------------------------------- UI --- */
static uint32_t msg_until;              /* a message from app_say shows until then */
static uint8_t redraw;

static void draw(const char *a, const char *b)
{
    cv_begin(240, 32, C_BLACK);
    {
        int32_t x = cv_text(10, 6, &FONT_B, a, C_WHITE);
        if (b)
            cv_text(x + 8, 6, &FONT_B, b, C_HI);
    }
    cv_blit(0, 104);
}

void app_say(const char *a, const char *b)
{
    draw(a ? a : "", b);
    msg_until = plat_ms() + 1300u;
    if (ann_on() && a)                         /* and to a screen reader (announce.c, fm1-reader) */
        ann_say(a, 0, ANN_NOW);
}

void app_input_only(void)
{
    uint32_t keys = plat_keys(), k;
    int32_t nt = -1;
    for (k = 0; k < NKEYS; k++)                  /* the highest key held; key 0 is F3 (MIDI 53) */
        if (keys >> k & 1u)
            nt = 53 + (int32_t)k;
    note = nt;
    plat_leds(plat_buttons(), keys);
}

void app_ui_init(void)
{
    lcd_fill(0, 0, 240, 240, C_BLACK);
    redraw = 1;
}

void app_frame(void)
{
    app_input_only();
    if (msg_until && plat_ms() >= msg_until) {
        msg_until = 0;
        redraw = 1;
    }
    if (redraw) {
        redraw = 0;
        draw(APP_NAME, 0);
    }
    ann_tick(plat_ms());
}
