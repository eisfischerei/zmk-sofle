#include <stdlib.h>
#include <zephyr/kernel.h>

#include <zmk/activity.h>
#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>

#include "animation.h"

/*
 * Peripheral art. Upstream nice-view-gem plays a 16-frame crystal continuously; this copy can
 * play the doge spin instead (CONFIG_NICE_VIEW_GEM_ART_DOGE), pauses between loops
 * (CONFIG_NICE_VIEW_GEM_ANIMATION_PAUSE_MS) and stops while this half is idle to save battery.
 */

#if IS_ENABLED(CONFIG_NICE_VIEW_GEM_ART_DOGE)
extern const lv_img_dsc_t *const doge_frames[];
extern const uint8_t doge_frame_count;
#define ANIM_FRAMES doge_frames
#define ANIM_COUNT ((int32_t)doge_frame_count)
#else
LV_IMG_DECLARE(crystal_01);
LV_IMG_DECLARE(crystal_02);
LV_IMG_DECLARE(crystal_03);
LV_IMG_DECLARE(crystal_04);
LV_IMG_DECLARE(crystal_05);
LV_IMG_DECLARE(crystal_06);
LV_IMG_DECLARE(crystal_07);
LV_IMG_DECLARE(crystal_08);
LV_IMG_DECLARE(crystal_09);
LV_IMG_DECLARE(crystal_10);
LV_IMG_DECLARE(crystal_11);
LV_IMG_DECLARE(crystal_12);
LV_IMG_DECLARE(crystal_13);
LV_IMG_DECLARE(crystal_14);
LV_IMG_DECLARE(crystal_15);
LV_IMG_DECLARE(crystal_16);

static const lv_img_dsc_t *const crystal_frames[] = {
    &crystal_01, &crystal_02, &crystal_03, &crystal_04, &crystal_05, &crystal_06,
    &crystal_07, &crystal_08, &crystal_09, &crystal_10, &crystal_11, &crystal_12,
    &crystal_13, &crystal_14, &crystal_15, &crystal_16,
};
#define ANIM_FRAMES crystal_frames
#define ANIM_COUNT ((int32_t)(sizeof(crystal_frames) / sizeof(crystal_frames[0])))
#endif

#if IS_ENABLED(CONFIG_NICE_VIEW_GEM_ANIMATION)

static lv_obj_t *anim_obj;

static void set_frame(void *obj, int32_t v) {
    // Values run 0..ANIM_COUNT so every frame gets an equal slot; the end wraps to frame 0,
    // which is also the pose held during the pause.
    lv_image_set_src((lv_obj_t *)obj, ANIM_FRAMES[v % ANIM_COUNT]);
}

static void anim_stop(void) {
    lv_anim_delete(anim_obj, set_frame);
    lv_image_set_src(anim_obj, ANIM_FRAMES[0]);
}

static void anim_start(void) {
    lv_anim_delete(anim_obj, set_frame);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, anim_obj);
    lv_anim_set_exec_cb(&a, set_frame);
    lv_anim_set_values(&a, 0, ANIM_COUNT);
    lv_anim_set_duration(&a, CONFIG_NICE_VIEW_GEM_ANIMATION_MS);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_repeat_delay(&a, CONFIG_NICE_VIEW_GEM_ANIMATION_PAUSE_MS);
    lv_anim_start(&a);
}

struct anim_activity_state {
    bool active;
};

static void anim_activity_update_cb(struct anim_activity_state state) {
    if (anim_obj == NULL) {
        return;
    }
    if (state.active) {
        anim_start();
    } else {
        anim_stop();
    }
}

static struct anim_activity_state anim_activity_get_state(const zmk_event_t *eh) {
    return (struct anim_activity_state){.active = zmk_activity_get_state() == ZMK_ACTIVITY_ACTIVE};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_anim_activity, struct anim_activity_state,
                            anim_activity_update_cb, anim_activity_get_state)
ZMK_SUBSCRIPTION(widget_anim_activity, zmk_activity_state_changed);

#endif /* CONFIG_NICE_VIEW_GEM_ANIMATION */

void draw_animation(lv_obj_t *canvas) {
    lv_obj_t *art = lv_image_create(canvas);

#if IS_ENABLED(CONFIG_NICE_VIEW_GEM_ANIMATION)
    lv_image_set_src(art, ANIM_FRAMES[0]);
    anim_obj = art;
    widget_anim_activity_init();
#else
    int32_t index;
    if (CONFIG_NICE_VIEW_GEM_ANIMATION_FRAME > 0) {
        index = (CONFIG_NICE_VIEW_GEM_ANIMATION_FRAME - 1) % ANIM_COUNT;
    } else if (IS_ENABLED(CONFIG_NICE_VIEW_GEM_ART_DOGE)) {
        index = 0; // a random doge frame could be the edge-on sliver
    } else {
        srand(k_uptime_get_32());
        index = rand() % ANIM_COUNT;
    }
    lv_image_set_src(art, ANIM_FRAMES[index]);
#endif

    lv_obj_align(art, LV_ALIGN_TOP_LEFT, 36, 0);
}
