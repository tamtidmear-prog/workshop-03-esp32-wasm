/*
 * ViaLumen LVGL — WASM edition.
 *
 * The same UI as the ESPHome host simulator (../esphome-lvgl/vialumen.yaml),
 * hand-written in LVGL v9 C so it compiles to WebAssembly via Emscripten+SDL2
 * and runs in a browser canvas. "Many forms, one soul."
 *
 *   Native:  cmake -B build && cmake --build build && ./build/vialumen_sim
 *   WASM:    emcmake cmake -B build-wasm && cmake --build build-wasm
 *            → build-wasm/vialumen_sim.html  (serve it, screenshot the canvas)
 *
 * Theme Stellae Veritatis: cyan light (#2DD4FF) + gold star (#FFD700)
 * on deep-space blue (#0D1117).
 */
#include "lvgl.h"
#include <SDL.h>
#include <stdio.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define SCREEN_W 480
#define SCREEN_H 320

static int       stars_lit = 0;
static lv_obj_t *counter_label;

/* every click is a step that lights the way */
static void star_btn_cb(lv_event_t *e)
{
    (void)e;
    stars_lit++;
    lv_label_set_text_fmt(counter_label, "stars lit: %d", stars_lit);
}

/* gentle title pulse (opacity) for the demo video */
static void title_opa_cb(void *var, int32_t v)
{
    lv_obj_set_style_text_opa((lv_obj_t *)var, (lv_opa_t)v, 0);
}

/* auto-light a star on a timer so the WASM demo animates without input */
static void auto_star_cb(lv_timer_t *t)
{
    (void)t;
    stars_lit++;
    lv_label_set_text_fmt(counter_label, "stars lit: %d", stars_lit);
}

static void create_ui(void)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x0D1117), 0);

    /* card */
    lv_obj_t *card = lv_obj_create(scr);
    lv_obj_set_size(card, 460, 300);
    lv_obj_center(card);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x0D1117), 0);
    lv_obj_set_style_border_color(card, lv_color_hex(0x2DD4FF), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 6, 0);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    /* title */
    lv_obj_t *title = lv_label_create(card);
    lv_label_set_text(title, "* ViaLumen *");
    lv_obj_set_style_text_color(title, lv_color_hex(0x2DD4FF), 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 6);

    /* subtitle */
    lv_obj_t *sub = lv_label_create(card);
    lv_label_set_text(sub, "Via Lucis - the path of light");
    lv_obj_set_style_text_color(sub, lv_color_hex(0x9CA3AF), 0);
    lv_obj_align(sub, LV_ALIGN_TOP_MID, 0, 50);

    /* counter */
    counter_label = lv_label_create(card);
    lv_label_set_text(counter_label, "stars lit: 0");
    lv_obj_set_style_text_color(counter_label, lv_color_hex(0xFFD700), 0);
    lv_obj_set_style_text_font(counter_label, &lv_font_montserrat_22, 0);
    lv_obj_align(counter_label, LV_ALIGN_CENTER, 0, -6);

    /* button */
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

    /* animate for the demo video: pulse the title, auto-light a star every 0.4s */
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

static void tick_loop(void)
{
    lv_timer_handler();
}

int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
    lv_init();

    lv_display_t *disp = lv_sdl_window_create(SCREEN_W, SCREEN_H);
    if (!disp) { fprintf(stderr, "lv_sdl_window_create failed\n"); return 1; }
    lv_sdl_window_set_title(disp, "ViaLumen LVGL (wasm)");
    lv_sdl_mouse_create();

    create_ui();

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(tick_loop, 0, 1);
#else
    while (1) { tick_loop(); SDL_Delay(16); }
#endif
    return 0;
}
