/* n2o_intro_plugin.c v1.00 -- extra boot movie: play the N2O Remixed intro after Crystal Method's.
 *
 * NEW.EXE (the front end, overlay 270AB23A at 0x80021500) plays the boot movies through
 * PlayMovie(index) at 0x80022224: index 0..3 picks a name from the table at 0x8005EB74
 * (FOX, N2O.SXA, N2OEND, CRYSTAL). On the first boot its main (0x80021F7C) plays 0, 1, 3.
 * The game's own player (MDEC 320x240 24-bit, XA filter file 1 / channel 1) plays ours too.
 *
 * The movie is a verified resource "movie" of raw 2336-byte Mode-2 sectors (built by
 * intro/n2o_intro_str.py). It is appended past the end of the disc as-is, so its XA audio
 * subheaders survive (psx_mod_replace_disc_file would rewrite every sector as Form 1 data
 * and lose the audio). An appended extent has no directory record, so the lookup is answered
 * here instead. Both overrides only steer the stock code and keep their state in guest RAM
 * (the slot's name), so no host stack is held while a movie plays:
 *  - PlayMovie, CRYSTAL call: rename slot 1's "\N2O.SXA;1" to "\N2O.STR;1" and point $ra at
 *    0x80022068, main's own "jal PlayMovie" just before the CRYSTAL return; then decline, so
 *    the stock CRYSTAL plays and returns into that call. Its next entry (same return address,
 *    renamed slot) gets index 1: slot 1 ends on the movie's 16x16 end frame, where slot 3
 *    would cut it at 288 frames.
 *  - Search (0x800217EC, NEW.EXE's CdSearchFile front): "\N2O.STR;1" resolves to the
 *    appended extent and the name goes back to "\N2O.SXA;1". No executable names N2O.STR,
 *    so nothing else can ask for it.
 * Both overrides carry a 4-word residency guard: N2O.EXE occupies the same addresses later.
 * Without the resource, with the mod off, or with other code resident, both decline and the
 * stock code runs unchanged.
 */
#include "mod_plugins.h"
#include "func_override.h"
#include "cpu_state.h"

#include <stdint.h>
#include <stdio.h>

#define N2O_INTRO_PLUGIN       "n2o.intro.movie"
#define N2O_INTRO_RESOURCE     "movie"
#define N2O_XA_SECTOR          2336u

#define N2O_PLAY_MOVIE         0x80022224u
#define N2O_SEARCH_FILE        0x800217ECu
#define N2O_PLAY_RETURN        0x80022074u /* return address of main's PlayMovie calls */
#define N2O_PLAY_AGAIN         0x80022068u /* main: move a1,zero; jal PlayMovie */
#define N2O_MOVIE_CRYSTAL      3u
#define N2O_MOVIE_SLOT         1u          /* N2O.SXA slot: no frame cap, ends on the end frame */
#define N2O_SLOT_NAME          0x80071EDCu /* "\N2O.SXA;1" */
#define N2O_SLOT_EXT           (N2O_SLOT_NAME + 5u)

static const uint32_t k_play_movie_guard[4] = { 0x27BDFFE0u, 0xAFB10014u, 0x3C118006u, 0x8E31EB70u };
static const uint32_t k_search_file_guard[4] = { 0x27BDFFC8u, 0xAFB5002Cu, 0x0080A821u, 0x3C048003u };
static const char k_slot_name[] = "\\N2O.SXA;1";
static const char k_movie_name[] = "\\N2O.STR;1";

/* Plan configuration fixed at activation (the extent's place on the disc), not play state. */
static uint32_t s_lba;
static uint32_t s_sectors;

static void n2o_set_ext(const char* ext)
{
    for (uint32_t i = 0; i < 3; i++)
        psx_mod_write_byte(N2O_SLOT_EXT + i, (uint8_t)ext[i]);
}

static int n2o_guest_name_is(uint32_t address, const char* name)
{
    for (uint32_t i = 0;; i++) {
        if (psx_mod_read_byte(address + i) != (uint8_t)name[i])
            return 0;
        if (!name[i])
            return 1;
    }
}

static uint8_t n2o_bcd(uint32_t v)
{
    return (uint8_t)((v / 10u) << 4 | v % 10u);
}

static int n2o_play_movie(struct CPUState* cpu)
{
    if (!s_lba || cpu->gpr[31] != N2O_PLAY_RETURN)
        return 0;
    if (cpu->gpr[4] == N2O_MOVIE_CRYSTAL && n2o_guest_name_is(N2O_SLOT_NAME, k_slot_name)) {
        n2o_set_ext("STR");
        cpu->gpr[31] = N2O_PLAY_AGAIN;
    } else if (n2o_guest_name_is(N2O_SLOT_NAME, k_movie_name)) {
        cpu->gpr[4] = N2O_MOVIE_SLOT;
        psx_mod_counter_add("n2o.intro.played", 1);
    }
    return 0;
}

/* Fills the caller's CdlFILE position (BCD minute/second/sector of LBA + 150) and size,
 * then returns that record like the original does. */
static int n2o_search_file(struct CPUState* cpu)
{
    const uint32_t file = cpu->gpr[4];
    const uint32_t msf = s_lba + 150u;

    if (!s_lba || !n2o_guest_name_is(cpu->gpr[5], k_movie_name))
        return 0;
    n2o_set_ext("SXA");
    psx_mod_write_byte(file + 0, n2o_bcd(msf / 4500u));
    psx_mod_write_byte(file + 1, n2o_bcd(msf / 75u % 60u));
    psx_mod_write_byte(file + 2, n2o_bcd(msf % 75u));
    psx_mod_write_byte(file + 3, 0);
    psx_mod_write_word(file + 4, s_sectors * 2048u);
    cpu->gpr[2] = file;
    return 1;
}

static void n2o_intro_activate(void)
{
    const uint8_t* bytes = NULL;
    uint64_t size = 0;

    s_lba = 0;
    s_sectors = 0;
    if (!psx_mod_current_resource_bytes(N2O_INTRO_RESOURCE, &bytes, &size))
        return;
    if (!size || size % N2O_XA_SECTOR != 0) {
        fprintf(stderr, "n2o.intro: movie is %llu bytes (needs whole %u-byte sectors); "
                "boot movies unchanged\n", (unsigned long long)size, N2O_XA_SECTOR);
        return;
    }
    s_sectors = (uint32_t)(size / N2O_XA_SECTOR);
    if (!psx_mod_append_disc_extent(N2O_INTRO_RESOURCE, 0, s_sectors, &s_lba)) {
        fprintf(stderr, "n2o.intro: could not mount the movie; boot movies unchanged\n");
        s_lba = 0;
        s_sectors = 0;
    }
}

PSX_MOD_CONSTRUCTOR(n2o_register_intro_plugin)
{
    (void)psx_mod_register_activation_plugin(N2O_INTRO_PLUGIN, n2o_intro_activate);
    (void)psx_mod_register_function_override(N2O_INTRO_PLUGIN ":play", N2O_PLAY_MOVIE,
                                             n2o_play_movie, k_play_movie_guard, 4, 0);
    (void)psx_mod_register_function_override(N2O_INTRO_PLUGIN ":search", N2O_SEARCH_FILE,
                                             n2o_search_file, k_search_file_guard, 4, 0);
}
