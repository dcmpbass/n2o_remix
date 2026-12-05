/* n2o_vr_plugin.c v1.04 -- stereo 3D / VR for N2O through the runtime's atomic stereo renderer
 * (docs/STEREO_RENDERING.md) and its OpenXR backend (docs/OPENXR_RENDERING.md).
 *
 * N2O's main loop (func_800223B0) draws a gameplay frame as:
 *   func_80021C9C(a0..a3)   update + build the frame's packets into draw buffer B
 *                           (it clears B's ordering table itself: ClearOTag func_800733D4)
 *   VSync, DrawSync, PutDispEnv(B + 0x5C)
 *   PutDrawEnv(B) func_8007354C, DrawOTag(B + 0x758) func_800734DC
 * with B = s3 + 0x15FEC + 0xE3C * (s5 & 1), s3/s5 being the main loop's callee-saved registers
 * (from the decomp's func_800223B0.s). The plugin hooks func_80021C9C's entry (listed in
 * game.toml mod_function_entry_funcs) and, before the real call runs, asks the runtime for a
 * stereo pair: each eye starts from the same checkpoint, re-runs func_80021C9C with the same
 * arguments under that eye's camera (psx_mod_render_view_offset, or the headset pose through
 * psx_mod_render_view), then PutDrawEnv + DrawOTag + DrawSync to put the eye on screen. The
 * runtime restores CPU, RAM, devices and VRAM after each eye, so the game logic inside the eye
 * replays never advances the real game; the real func_80021C9C then runs once as usual.
 * Menus, movies and anything outside func_80021C9C stay flat (the runtime shows the normal
 * image when no fresh pair exists).
 *
 * Modes: "sbs" shows the pair side by side in the desktop window (any build; for testing and
 * cross-eye viewing); "headset" drives the OpenXR backend (Windows build with PSX_OPENXR, a
 * PC VR runtime such as Quest Link) and falls back to side by side when no headset session
 * is running. Inert in netplay (eye replays are host-only work). Depth option scales the eye
 * separation; the units-per-metre calibration (N2O_UNITS_PER_M) is a first estimate.
 * TCP {"cmd":"mod_cmd","name":"n2o_vr"} reports pair counts and the last refusal reason.
 *
 * v1.01: eye replays skip the device work inside the frame (first Mac test: 208 pairs, then an
 * uncheckpointed SPU read and a VSync-wait watchdog disabled stereo for the session). Filter hooks
 * finish these functions at once (v0 = 0) only while an eye runs: func_8004D384 (audio/CD update;
 * its func_80077790 waits on VSync, which never comes with guest time frozen) and the sound-effect
 * calls func_8004C110 / func_8004C1B8 / func_8004C308 (they reach the SPU via func_8007B7DC). The
 * real frame still runs them once, so sound is unchanged.
 * v1.02: also func_8007B7DC itself (the SPU access every sound path ends in): a caller outside
 * the static call graph still reached it from an eye (second test: 1179 pairs, then 8 faults).
 * v1.03: Depth means the same in both modes (higher = stronger 3D, smaller-feeling world): the headset
 * scale was units_per_m / depth (higher = weaker 3D, the opposite of side by side); now units_per_m * depth.
 * Scale check from the exports: at 256 units/m (depth 5) the hull is ~1.5 m wide in a ~7 m tube.
 * v1.04 (headset mode): recenter -- once on the first headset pair, then whenever a Touch thumbstick is
 * clicked or B/Y is pressed (the game reads no XR buttons). Menus, movies and loading screens show on a
 * floating screen (the runtime's native surface, 2.5 m ahead, 3.2 m wide) whenever no gameplay frame has
 * run for 8 PutDispEnv calls (hook 0x80073718, shared with n2o.reactive); a gameplay frame turns it off.
 */
#include "mod_plugins.h"
#include "psx_netplay.h"
#include "cpu_state.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N2O_GAME_FRAME 0x80021C9Cu
#define N2O_PUTDRAWENV 0x8007354Cu
#define N2O_DRAWOTAG   0x800734DCu
#define N2O_DRAWSYNC   0x80072EE8u
#define N2O_PUTDISPENV 0x80073718u     /* once per displayed frame, gameplay or not */
static const uint32_t k_eye_skip[] = { 0x8004D384u, 0x8004C110u, 0x8004C1B8u, 0x8004C308u,
                                       0x8007B7DCu };
#define N2O_DB_OFFSET  0x15FECu
#define N2O_DB_STRIDE  0xE3Cu
#define N2O_DB_OT      0x758u
#define N2O_UNITS_PER_M 256.0     /* GTE camera units per metre: estimate, to calibrate in a headset */
#define N2O_IPD_M       0.064
#define N2O_SCREEN_DIST_M  2.5        /* floating menu/movie screen */
#define N2O_SCREEN_WIDTH_M 3.2
#define N2O_MENU_AFTER     8u         /* PutDispEnv calls without a gameplay frame */
#define N2O_RECENTER_KEYS  (PSX_MOD_XR_SECONDARY | PSX_MOD_XR_STICK)

enum { REG_S3 = 19, REG_S5 = 21, REG_RA = 31 };

static int s_headset;
static double s_depth = 1.0;
static int s_busy, s_in_eye;
static uint32_t s_args[4], s_buffer, s_ret;
static uint32_t s_pairs, s_refused, s_last_status, s_xr_frames, s_skips;
static int s_xr_open, s_screen_on, s_recentered;
static uint32_t s_since_gameplay, s_prev_keys, s_recenters;

static int n2o_vr_eye(struct CPUState* cpu, void* user, uint32_t eye)
{
    (void)user;
    if (s_xr_open) {
        PSXModRenderView view;
        memset(&view, 0, sizeof view);
        view.struct_size = sizeof view;
        if (!psx_mod_openxr_view(eye, &view) || !psx_mod_render_view(&view))
            return 0;
    } else {
        const double half = N2O_IPD_M * 0.5 * N2O_UNITS_PER_M * s_depth;
        const int32_t x = (int32_t)(eye == PSX_MOD_EYE_LEFT ? half : -half);
        if (!psx_mod_render_view_offset(x, 0, 0))
            return 0;
    }
    s_in_eye = 1;
    (void)psx_mod_call_guest(cpu, N2O_GAME_FRAME, s_ret, s_args[0], s_args[1], s_args[2], s_args[3]);
    s_in_eye = 0;
    (void)psx_mod_call_guest(cpu, N2O_PUTDRAWENV, s_ret, s_buffer, 0, 0, 0);
    (void)psx_mod_call_guest(cpu, N2O_DRAWOTAG, s_ret, s_buffer + N2O_DB_OT, 0, 0, 0);
    (void)psx_mod_call_guest(cpu, N2O_DRAWSYNC, s_ret, 0, 0, 0, 0);
    return 1;
}

/* Headset only, outside eye replays: recenter on a fresh B/Y or thumbstick click. */
static void n2o_vr_poll_recenter(void)
{
    PSXModOpenXRInput in;
    memset(&in, 0, sizeof in);
    in.struct_size = sizeof in;
    if (!psx_mod_openxr_input(&in) || !in.focused)
        return;
    const uint32_t keys = (in.buttons[0] | in.buttons[1]) & N2O_RECENTER_KEYS;
    if (keys & ~s_prev_keys) {
        psx_mod_openxr_recenter();
        s_recenters++;
    }
    s_prev_keys = keys;
}

static void n2o_vr_set_screen(int on)
{
    if (on == s_screen_on)
        return;
    if (on)
        s_screen_on = psx_mod_openxr_native_surface(N2O_SCREEN_DIST_M, N2O_SCREEN_WIDTH_M,
                                                    N2O_UNITS_PER_M * s_depth) != 0;
    else {
        (void)psx_mod_openxr_native_surface(0.0, 0.0, 0.0);
        s_screen_on = 0;
    }
}

/* PutDispEnv entry: no gameplay frame for a while = menu, movie or loading screen. */
static void n2o_vr_display(struct CPUState* cpu, uint32_t address)
{
    (void)cpu;
    (void)address;
    if (!s_headset || s_busy)
        return;
    if (++s_since_gameplay > N2O_MENU_AFTER) {
        n2o_vr_set_screen(1);
        n2o_vr_poll_recenter();
    }
}

/* Inside an eye replay only: finish the device-touching call at once with v0 = 0. */
static int n2o_vr_eye_skip(struct CPUState* cpu, uint32_t address)
{
    (void)address;
    if (!s_in_eye)
        return 0;
    cpu->gpr[2] = 0;
    s_skips++;
    return 1;
}

static void n2o_vr_frame(struct CPUState* cpu, uint32_t address)
{
    (void)address;
    if (s_busy || psx_netplay_active())
        return;
    s_since_gameplay = 0;
    if (s_headset) {
        n2o_vr_set_screen(0);
        n2o_vr_poll_recenter();
    }
    memcpy(s_args, &cpu->gpr[4], sizeof s_args);
    s_ret = cpu->gpr[REG_RA];
    s_buffer = cpu->gpr[REG_S3] + N2O_DB_OFFSET + N2O_DB_STRIDE * (cpu->gpr[REG_S5] & 1u);

    /* Capture rectangle = the buffer's DRAWENV clip (RECT x, y, w, h as s16 at +0). */
    const uint32_t xy = psx_mod_read_word(s_buffer), wh = psx_mod_read_word(s_buffer + 4);
    PSXModStereoFrame frame = { sizeof frame, 2u, (uint16_t)(xy & 0xFFFF), (uint16_t)(xy >> 16),
                                (uint16_t)(wh & 0xFFFF), (uint16_t)(wh >> 16) };
    if (!frame.w || !frame.h)
        return;

    s_xr_open = s_headset && psx_mod_openxr_begin(frame.w, frame.h, N2O_UNITS_PER_M * s_depth);
    s_busy = 1;
    s_in_eye = 0;
    const int pair = psx_mod_render_stereo(cpu, &frame, n2o_vr_eye, NULL) == 1;
    s_busy = 0;
    s_in_eye = 0;   /* an eye abandoned by the watchdog never reached its own reset */
    if (s_xr_open) {
        (void)psx_mod_openxr_end(pair);
        s_xr_frames++;
        s_xr_open = 0;
        if (pair && !s_recentered) {
            psx_mod_openxr_recenter();
            s_recentered = 1;
        }
    }
    if (pair) {
        s_pairs++;
    } else {
        s_refused++;
        s_last_status = psx_mod_render_stereo_status();
    }
}

static int n2o_vr_command(const char* args, char* reply, int cap)
{
    (void)args;
    snprintf(reply, (size_t)cap,
             "{\"headset\":%d,\"depth\":%.2f,\"pairs\":%u,\"refused\":%u,\"last_status\":%u,"
             "\"xr_frames\":%u,\"eye_skips\":%u,\"screen\":%d,\"recenters\":%u}",
             s_headset, s_depth, (unsigned)s_pairs, (unsigned)s_refused,
             (unsigned)s_last_status, (unsigned)s_xr_frames, (unsigned)s_skips,
             s_screen_on, (unsigned)s_recenters);
    return 0;
}

static void n2o_vr_activate(void)
{
    char value[16];
    s_headset = psx_mod_option_value("n2o.vr", "stereo", "mode", value, sizeof value) &&
                strcmp(value, "headset") == 0;
    if (psx_mod_option_value("n2o.vr", "stereo", "depth", value, sizeof value)) {
        const long v = strtol(value, NULL, 10);
        if (v >= 1 && v <= 10)
            s_depth = (double)v / 5.0;     /* 5 = calibrated estimate, 1..10 = 0.2x..2x */
    }
    s_pairs = s_refused = s_last_status = s_xr_frames = s_skips = s_recenters = 0;
    s_recentered = 0;
    s_since_gameplay = N2O_MENU_AFTER;
    (void)psx_mod_set_stereo_presentation(1u);
    if (s_headset) {
        (void)psx_mod_openxr_enable(1);
        n2o_vr_set_screen(1);   /* boot and menus come first */
    }
}

PSX_MOD_CONSTRUCTOR(n2o_register_vr_plugin)
{
    (void)psx_mod_register_activation_plugin("n2o.vr.stereo", n2o_vr_activate);
    (void)psx_mod_register_function_entry_plugin("n2o.vr.stereo", N2O_GAME_FRAME, n2o_vr_frame);
    (void)psx_mod_register_function_entry_plugin("n2o.vr.stereo", N2O_PUTDISPENV, n2o_vr_display);
    for (size_t i = 0; i < sizeof k_eye_skip / sizeof k_eye_skip[0]; i++)
        (void)psx_mod_register_function_filter_plugin("n2o.vr.stereo", k_eye_skip[i], n2o_vr_eye_skip);
    (void)psx_mod_register_command("n2o_vr", n2o_vr_command);
}
