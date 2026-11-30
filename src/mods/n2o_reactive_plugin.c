/* n2o_reactive_plugin.c v1.06 -- audio-reactive tube glow for N2O.
 * v1.06: the beat (0..1) also drives the u_beat uniform of a loaded post-effect chain
 * (postfx/n2o_neon.pfx, the launcher's Neon look): the screen glow pulses with the music.
 * Style "screen" leaves the tube itself untouched and only drives that uniform.
 * Presentation only: the uniform never reaches guest state.
 * v1.05: inert in netplay. The glow follows host audio timing and edits guest
 * GTE registers and packets, so in a match (where both players' mods run in the
 * shared simulation) it would desync the peers; it stays off there.
 * v1.04: adaptive beat scale: a kick is measured against the strongest recent kick
 * (~3 s memory), so only the biggest hits reach full glow (stock tracks: full
 * glow 2-6% of frames instead of 20-28%; dark between beats).
 * v1.03: "trigger" option -- "music" (default) follows the CD-audio bus only
 * (psx_mod_register_cd_pcm_plugin), so gunfire and explosions no longer pulse
 * the tube; "mix" keeps the old full-output tap. Both taps are followed; the
 * mod command reports each one's bass envelope (mix minus music = effects).
 * v1.02: "tube only" -- the pulse skips everything but the tube, found per
 * frame as the texture page(s) carrying most textured Gouraud polygons;
 * TCP {"cmd":"mod_cmd","name":"n2o_reactive"} reports that histogram.
 * v1.01: "pulse" style -- the whole tube (every Gouraud polygon) brightens on
 * the beat, via the frame's GPU packet list at DrawOTag; style option.
 *
 * N2O fades the tube into the distance with GTE depth cueing toward the far
 * colour (RFC/GFC/BFC), which the game sets to black via libgte SetFarColor
 * (func_80075CAC) at level start. This plugin follows the bass of the game's
 * audio (the CD-audio bus, or with trigger=mix the full SPU output) and, once per frame
 * at PutDispEnv (0x80073718, listed in game.toml mod_function_entry_funcs),
 * pushes the far colour toward the chosen colour in time with the kicks, so
 * the far end of the tube flashes with the music. Colour only; gameplay and
 * timing are untouched.
 *
 * Models must not glow: func_80045214 (generic model draw, 35 callers) fades
 * effects such as the ship's shock ring by depth-cueing them fully to the far
 * colour, relying on it being black, and resets it to black after drawing.
 * The tube is drawn before any model each frame, so a second entry hook on
 * func_80045214 restores black for every model and only the tube keeps the glow.
 *
 * Pulse: at DrawOTag (func_800734DC, a0 = the frame's packet list) the plugin
 * walks the list and scales the vertex colours of Gouraud polygons (G3/GT3/
 * G4/GT4) up toward the glow colour by the beat envelope -- multiplicative,
 * so effects faded to black stay hidden. The original words are restored at
 * the next DrawOTag unless the game has rewritten them meanwhile.
 */
#include "mod_plugins.h"
#include "host_overlay.h"
#include "psx_netplay.h"
#include "cpu_state.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N2O_PUTDISPENV   0x80073718u
#define N2O_MODEL_DRAW   0x80045214u
#define N2O_DRAWOTAG     0x800734DCu
#define OT_END           0x00FFFFFFu
#define MAX_PACKETS      20000u
#define MAX_EDITS        32768u
#define MAX_PAGES        32u
#define TUBE_SHARE       0.3f   /* a page is tube when it has >= 30% of the top page's polys */
#define GTE_RFC          21
#define GTE_GFC          22
#define GTE_BFC          23

/* Bass envelope state; written only on the emulation thread (PCM + entry hook). */
enum { TAP_MUSIC, TAP_MIX };
static struct {
    float lp;             /* one-pole low-pass of the mono signal (~150 Hz) */
    float fast;           /* fast bass energy envelope */
    float slow;           /* slow average, the beat reference */
} s_env[2];               /* per tap: CD-audio bus, full mix */
static float s_glow;      /* 0..1 output, decays between beats */
static float s_peak;      /* strongest recent fast/slow ratio, decays per frame */

static uint8_t s_rgb[3] = { 255, 0, 160 };
static float s_gain = 0.6f;
static int s_fog = 1, s_pulse = 1, s_tube_only = 1;
static int s_trigger = TAP_MUSIC;   /* which tap drives the glow */

/* Texture-page histogram of textured Gouraud polygons: built while walking,
 * read on the next frame to pick the tube pages. */
static struct { uint16_t page; uint32_t count; } s_hist[MAX_PAGES], s_last[MAX_PAGES];
static uint32_t s_hist_n, s_last_n, s_tube_min;

static void n2o_count_page(uint16_t page)
{
    for (uint32_t i = 0; i < s_hist_n; i++)
        if (s_hist[i].page == page) { s_hist[i].count++; return; }
    if (s_hist_n < MAX_PAGES) { s_hist[s_hist_n].page = page; s_hist[s_hist_n++].count = 1; }
}

static uint32_t n2o_last_count(uint16_t page)
{
    for (uint32_t i = 0; i < s_last_n; i++)
        if (s_last[i].page == page) return s_last[i].count;
    return 0;
}

/* Frame boundary (PutDispEnv): publish this frame's histogram and its tube threshold. */
static void n2o_publish_histogram(void)
{
    uint32_t top = 0;
    memcpy(s_last, s_hist, sizeof s_hist);
    s_last_n = s_hist_n;
    s_hist_n = 0;
    for (uint32_t i = 0; i < s_last_n; i++)
        if (s_last[i].count > top) top = s_last[i].count;
    s_tube_min = top ? (uint32_t)(top * TUBE_SHARE) + 1 : UINT32_MAX;
}

/* Colour words changed in guest packets, restored at the next DrawOTag. */
static struct { uint32_t addr, orig, mod; } s_edits[MAX_EDITS];
static uint32_t s_edit_count;

static void n2o_reactive_follow(int tap, const int16_t* stereo, uint32_t frames)
{
    float lp = s_env[tap].lp, fast = s_env[tap].fast, slow = s_env[tap].slow;
    for (uint32_t i = 0; i < frames; i++) {
        const float mono = (stereo[2 * i] + stereo[2 * i + 1]) * (0.5f / 32768.0f);
        lp += 0.021f * (mono - lp);                     /* 150 Hz at 44.1 kHz */
        const float e = lp * lp;
        fast += (e > fast ? 0.01f : 0.0005f) * (e - fast);
        slow += 0.00002f * (e - slow);
    }
    s_env[tap].lp = lp;
    s_env[tap].fast = fast;
    s_env[tap].slow = slow;
}

static void n2o_reactive_pcm(int16_t* stereo, uint32_t frames)
{
    n2o_reactive_follow(TAP_MIX, stereo, frames);
}

static void n2o_reactive_cd_pcm(int16_t* stereo, uint32_t frames)
{
    n2o_reactive_follow(TAP_MUSIC, stereo, frames);
}

static void n2o_reactive_frame(struct CPUState* cpu, uint32_t address)
{
    (void)address;
    if (psx_netplay_active())
        return;
    n2o_publish_histogram();
    /* A kick is bass energy well above its running average, scaled so the
     * strongest recent kick (peak, ~3 s memory) gives full glow. */
    const float fast = s_env[s_trigger].fast, slow = s_env[s_trigger].slow;
    const float ratio = slow > 1e-7f ? fast / slow : 0.0f;
    s_peak = s_peak * 0.995f > ratio ? s_peak * 0.995f : ratio;
    const float span = (s_peak - 1.2f) * 0.8f;
    const float beat = (ratio - 1.2f) / (span > 0.5f ? span : 0.5f);
    if (beat > s_glow)
        s_glow = beat > 1.0f ? 1.0f : beat;
    else
        s_glow *= 0.88f;                                 /* ~8 frames to fade */
    psx_host_set_post_uniform("u_beat", s_glow, 0.0f, 0.0f, 0.0f);
    if (!s_fog)
        return;
    const float k = s_glow * s_gain;
    cpu->gte_ctrl[GTE_RFC] = (uint32_t)(s_rgb[0] * k) << 4;
    cpu->gte_ctrl[GTE_GFC] = (uint32_t)(s_rgb[1] * k) << 4;
    cpu->gte_ctrl[GTE_BFC] = (uint32_t)(s_rgb[2] * k) << 4;
}

static void n2o_reactive_model(struct CPUState* cpu, uint32_t address)
{
    (void)address;
    if (psx_netplay_active())
        return;
    cpu->gte_ctrl[GTE_RFC] = cpu->gte_ctrl[GTE_GFC] = cpu->gte_ctrl[GTE_BFC] = 0;
}

static void n2o_restore_packets(void)
{
    for (uint32_t i = 0; i < s_edit_count; i++)
        if (psx_mod_read_word(s_edits[i].addr) == s_edits[i].mod)
            psx_mod_write_word(s_edits[i].addr, s_edits[i].orig);
    s_edit_count = 0;
}

static uint32_t n2o_scale_colour(uint32_t word, const float mul[3])
{
    uint32_t out = word & 0xFF000000u;
    for (int c = 0; c < 3; c++) {
        const float v = (float)((word >> (8 * c)) & 0xFFu) * mul[c];
        out |= (uint32_t)(v > 255.0f ? 255.0f : v) << (8 * c);
    }
    return out;
}

static void n2o_reactive_drawotag(struct CPUState* cpu, uint32_t address)
{
    (void)address;
    if (psx_netplay_active())
        return;
    n2o_restore_packets();
    const float k = s_glow * s_gain;
    if (!s_pulse)
        return;
    const int apply = k >= 0.02f;   /* quiet frames still walk, to keep the histogram fresh */
    const float mul[3] = { 1.0f + 1.5f * k * s_rgb[0] / 255.0f,
                           1.0f + 1.5f * k * s_rgb[1] / 255.0f,
                           1.0f + 1.5f * k * s_rgb[2] / 255.0f };
    uint32_t tag_addr = cpu->gpr[4] & 0x00FFFFFFu;
    for (uint32_t n = 0; n < MAX_PACKETS && tag_addr != OT_END; n++) {
        const uint32_t base = 0x80000000u | (tag_addr & 0x1FFFFFu);
        const uint32_t tag = psx_mod_read_word(base);
        const uint32_t len = tag >> 24;
        for (uint32_t w = 1; w <= len;) {
            const uint32_t cmd = psx_mod_read_word(base + 4 * w) >> 24;
            uint32_t size, stride, colours;
            if (cmd >= 0x30 && cmd <= 0x33)      { size = 6;  stride = 2; colours = 3; }
            else if (cmd >= 0x34 && cmd <= 0x37) { size = 9;  stride = 3; colours = 3; }
            else if (cmd >= 0x38 && cmd <= 0x3B) { size = 8;  stride = 2; colours = 4; }
            else if (cmd >= 0x3C && cmd <= 0x3F) { size = 12; stride = 3; colours = 4; }
            else if (cmd >= 0x20 && cmd <= 0x2F) {   /* flat F3/FT3/F4/FT4: untouched */
                static const uint8_t flat_size[4] = { 4, 7, 5, 9 };
                size = flat_size[(cmd >> 2) & 3]; stride = 0; colours = 0;
            }
            else if (cmd >= 0xE1 && cmd <= 0xE6) { size = 1;  stride = 0; colours = 0; }
            else break;                          /* lines, sprites, rects: leave the rest */
            if (stride == 3) {                   /* textured: page in the 2nd UV word */
                const uint16_t page = (uint16_t)(psx_mod_read_word(base + 4 * (w + 5)) >> 16);
                n2o_count_page(page);
                if (s_tube_only && n2o_last_count(page) < s_tube_min)
                    colours = 0;
            } else if (s_tube_only) {
                colours = 0;                     /* untextured Gouraud is never tube */
            }
            if (!apply)
                colours = 0;
            for (uint32_t c = 0; c < colours && s_edit_count < MAX_EDITS; c++) {
                const uint32_t at = base + 4 * (w + c * stride);
                const uint32_t orig = psx_mod_read_word(at);
                const uint32_t mod = n2o_scale_colour(orig, mul);
                if (mod != orig) {
                    psx_mod_write_word(at, mod);
                    s_edits[s_edit_count].addr = at;
                    s_edits[s_edit_count].orig = orig;
                    s_edits[s_edit_count].mod = mod;
                    s_edit_count++;
                }
            }
            w += size;
        }
        tag_addr = tag & 0x00FFFFFFu;
    }
}

static int n2o_reactive_command(const char* args, char* reply, int cap)
{
    (void)args;
    int o = snprintf(reply, (size_t)cap,
                     "{\"trigger\":\"%s\",\"music_fast\":%.9f,\"mix_fast\":%.9f,"
                     "\"glow\":%.4f,\"tube_min\":%u,\"pages\":[",
                     s_trigger == TAP_MUSIC ? "music" : "mix", s_env[TAP_MUSIC].fast,
                     s_env[TAP_MIX].fast, s_glow, (unsigned)s_tube_min);
    for (uint32_t i = 0; i < s_last_n && o < cap - 40; i++)
        o += snprintf(reply + o, (size_t)(cap - o), "%s[%u,%u]", i ? "," : "",
                      (unsigned)s_last[i].page, (unsigned)s_last[i].count);
    if (o < cap - 3)
        snprintf(reply + o, (size_t)(cap - o), "]}");
    return 0;
}

static void n2o_reactive_activate(void)
{
    static const struct { const char* name; uint8_t rgb[3]; } colours[] = {
        { "magenta", { 255, 0, 160 } }, { "cyan", { 0, 200, 255 } },
        { "red", { 255, 32, 0 } },      { "white", { 255, 255, 255 } },
    };
    char value[16];
    if (psx_mod_option_value("n2o.reactive", "glow", "colour", value, sizeof value))
        for (size_t i = 0; i < sizeof colours / sizeof colours[0]; i++)
            if (strcmp(value, colours[i].name) == 0)
                memcpy(s_rgb, colours[i].rgb, sizeof s_rgb);
    if (psx_mod_option_value("n2o.reactive", "glow", "intensity", value, sizeof value)) {
        const long v = strtol(value, NULL, 10);
        if (v >= 1 && v <= 10)
            s_gain = (float)v / 10.0f;
    }
    if (psx_mod_option_value("n2o.reactive", "glow", "style", value, sizeof value)) {
        const int screen = strcmp(value, "screen") == 0;
        s_fog = !screen && strcmp(value, "pulse") != 0;
        s_pulse = !screen && strcmp(value, "fog") != 0;
    }
    if (psx_mod_option_value("n2o.reactive", "glow", "tube_only", value, sizeof value))
        s_tube_only = strcmp(value, "false") != 0;
    if (psx_mod_option_value("n2o.reactive", "glow", "trigger", value, sizeof value))
        s_trigger = strcmp(value, "mix") == 0 ? TAP_MIX : TAP_MUSIC;
    memset(s_env, 0, sizeof s_env);
    s_glow = 0.0f;
    s_peak = 0.0f;
    psx_host_set_post_uniform("u_beat", 0.0f, 0.0f, 0.0f, 0.0f);
    s_edit_count = s_hist_n = s_last_n = 0;
    s_tube_min = UINT32_MAX;
}

PSX_MOD_CONSTRUCTOR(n2o_register_reactive_plugin)
{
    (void)psx_mod_register_activation_plugin("n2o.reactive.glow", n2o_reactive_activate);
    (void)psx_mod_register_pcm_plugin("n2o.reactive.glow", n2o_reactive_pcm);
    (void)psx_mod_register_cd_pcm_plugin("n2o.reactive.glow", n2o_reactive_cd_pcm);
    (void)psx_mod_register_function_entry_plugin("n2o.reactive.glow", N2O_PUTDISPENV,
                                                 n2o_reactive_frame);
    (void)psx_mod_register_function_entry_plugin("n2o.reactive.glow", N2O_MODEL_DRAW,
                                                 n2o_reactive_model);
    (void)psx_mod_register_function_entry_plugin("n2o.reactive.glow", N2O_DRAWOTAG,
                                                 n2o_reactive_drawotag);
    (void)psx_mod_register_command("n2o_reactive", n2o_reactive_command);
}
