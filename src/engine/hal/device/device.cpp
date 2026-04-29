#include "./device.hpp"

#include <cstdlib>

void hal_init () {
    /*LittlevGL init*/
    lv_init();

    lv_wayland_init();

    lv_coord_t hor_res = 1024;
    lv_coord_t ver_res = 600;
    lv_wayland_get_output_size(&hor_res, &ver_res);

    const char * app_id = getenv("LVGLJS_WAYLAND_APP_ID");
    if (app_id == NULL || app_id[0] == '\0') {
        app_id = "com.atlas.app.calculator";
    }

    lv_disp_t * disp = lv_wayland_create_window(hor_res, ver_res, (char *)app_id, NULL);
    if (disp == NULL) {
        LV_LOG_ERROR("failed to create Wayland window");
        return;
    }

    lv_wayland_window_set_fullscreen(disp, true);

    lv_theme_t * th = lv_theme_default_init(disp,
                                            lv_palette_main(LV_PALETTE_BLUE),
                                            lv_palette_main(LV_PALETTE_RED),
                                            LV_THEME_DEFAULT_DARK,
                                            LV_FONT_DEFAULT);
    lv_disp_set_theme(disp, th);

    lv_group_t * group = lv_group_create();
    lv_group_set_default(group);

    lv_indev_t * keyboard = lv_wayland_get_keyboard(disp);
    if (keyboard != NULL) {
        lv_indev_set_group(keyboard, group);
    }
}

uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}