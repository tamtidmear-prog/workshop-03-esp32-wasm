/*
 * ViaLumen LVGL — PlatformIO edition.
 *
 * Same UI as the ESPHome host sim (../esphome-lvgl/vialumen.yaml) and the WASM
 * build (../vialumen-wasm/main.c), here as a PlatformIO project with two envs:
 *
 *   [env:native]   desktop SDL window — `pio run -e native` then run the binary
 *   [env:esp32-s3] ESP32-S3 firmware — `pio run -e esp32-s3` (compiles; a real
 *                  board swaps in its TFT/QSPI flush_cb)
 *
 * Theme Stellae Veritatis: cyan light (#2DD4FF) + gold star (#FFD700) on #0D1117.
 */
#include "lvgl.h"
#ifdef ARDUINO
  #include <Arduino.h>
#else
  #include <SDL.h>
  #include <stdio.h>
#endif

#define SCREEN_W 480
#define SCREEN_H 320

static int       stars_lit = 0;
static lv_obj_t *counter_label;

static void title_opa_cb(void *var, int32_t v)
{
    lv_obj_set_style_text_opa((lv_obj_t *)var, (lv_opa_t)v, 0);
}

static void auto_star_cb(lv_timer_t *t)
{
    (void)t;
    stars_lit++;
    lv_label_set_text_fmt(counter_label, "stars lit: %d", stars_lit);
}

static void star_btn_cb(lv_event_t *e)
{
    (void)e;
    stars_lit++;
    lv_label_set_text_fmt(counter_label, "stars lit: %d", stars_lit);
}

static void create_ui(void)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x0D1117), 0);

    lv_obj_t *card = lv_obj_create(scr);
    lv_obj_set_size(card, 460, 300);
    lv_obj_center(card);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x0D1117), 0);
    lv_obj_set_style_border_color(card, lv_color_hex(0x2DD4FF), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 6, 0);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title = lv_label_create(card);
    lv_label_set_text(title, "* ViaLumen *");
    lv_obj_set_style_text_color(title, lv_color_hex(0x2DD4FF), 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 6);

    lv_obj_t *sub = lv_label_create(card);
    lv_label_set_text(sub, "Via Lucis - the path of light");
    lv_obj_set_style_text_color(sub, lv_color_hex(0x9CA3AF), 0);
    lv_obj_align(sub, LV_ALIGN_TOP_MID, 0, 50);

    counter_label = lv_label_create(card);
    lv_label_set_text(counter_label, "stars lit: 0");
    lv_obj_set_style_text_color(counter_label, lv_color_hex(0xFFD700), 0);
    lv_obj_set_style_text_font(counter_label, &lv_font_montserrat_22, 0);
    lv_obj_align(counter_label, LV_ALIGN_CENTER, 0, -6);

    lv_obj_t *btn = lv_button_create(card);
    lv_obj_set_size(btn, 200, 48);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -16);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x161B22), 0);
    lv_obj_set_style_border_color(btn, lv_color_hex(0xFFD700), 0);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_add_event_cb(btn, star_btn_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "+ light a star");
    lv_obj_set_style_text_color(btn_label, lv_color_hex(0xFFD700), 0);
    lv_obj_center(btn_label);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, title);
    lv_anim_set_exec_cb(&a, title_opa_cb);
    lv_anim_set_values(&a, 110, 255);
    lv_anim_set_time(&a, 700);
    lv_anim_set_playback_time(&a, 700);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);

    lv_timer_create(auto_star_cb, 400, NULL);
}

#ifdef ARDUINO
/* -------- ESP32 (Arduino) -------- */
/* Dummy framebuffer flush so the firmware compiles without a specific panel.
 * A real board replaces disp_flush() with its TFT_eSPI / LovyanGFX driver. */
static lv_color_t lv_buf[SCREEN_W * 40];

static void disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px)
{
    (void)area; (void)px;
    lv_display_flush_ready(disp);
}

static uint32_t tick_cb(void) { return (uint32_t)millis(); }

void setup(void)
{
    lv_init();
    lv_tick_set_cb(tick_cb);

    lv_display_t *disp = lv_display_create(SCREEN_W, SCREEN_H);
    lv_display_set_buffers(disp, lv_buf, NULL, sizeof(lv_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, disp_flush);

    create_ui();
}

void loop(void)
{
    lv_timer_handler();
    delay(5);
}

#else
/* -------- native desktop (SDL) -------- */
int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
    lv_init();

    lv_display_t *disp = lv_sdl_window_create(SCREEN_W, SCREEN_H);
    if (!disp) { fprintf(stderr, "lv_sdl_window_create failed\n"); return 1; }
    lv_sdl_window_set_title(disp, "ViaLumen LVGL (pio native)");
    lv_sdl_mouse_create();

    create_ui();

    while (1) {
        lv_timer_handler();
        SDL_Delay(16);
    }
    return 0;
}
#endif
