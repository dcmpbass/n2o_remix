#include "mod_plugins.h"

/*
 * n2o_widescreen_plugin.c v1.00 -- N2O widescreen activation callbacks.
 * Culling/HUD/scene policy lives in game.toml [widescreen]; these callbacks let
 * the n2o.enhancement.widescreen package pick the presentation aspect before
 * renderer startup.
 */
static void n2o_widescreen_16_9_activate(void) {
    (void)psx_mod_set_fixed_display_aspect(16u, 9u);
}

static void n2o_widescreen_21_9_activate(void) {
    (void)psx_mod_set_fixed_display_aspect(21u, 9u);
}

/* Adaptive follows the live window, capped at 21:9 (the widest tested). */
static void n2o_widescreen_adaptive_activate(void) {
    (void)psx_mod_set_fixed_display_aspect(16u, 9u);
    (void)psx_mod_set_adaptive_display_aspect(21u, 9u);
}

PSX_MOD_CONSTRUCTOR(n2o_register_widescreen_plugins) {
    (void)psx_mod_register_activation_plugin(
        "n2o.widescreen.16-9", n2o_widescreen_16_9_activate);
    (void)psx_mod_register_activation_plugin(
        "n2o.widescreen.21-9", n2o_widescreen_21_9_activate);
    (void)psx_mod_register_activation_plugin(
        "n2o.widescreen.adaptive", n2o_widescreen_adaptive_activate);
}
