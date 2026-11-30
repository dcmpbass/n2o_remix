/* n2o_tubes_plugin.c v1.01 -- custom tubes: mount a rebuilt PSXMAP.TRM level archive.
 * v1.01: optional resource "enemies" (30 stages x 16 enemy classes) replaces the
 * spawner's weighted class tables while N2O.EXE is resident.
 *
 * N2O keeps all 15 tubes (played forwards, then reversed for laps 16-30) in
 * PSXMAP.TRM, which the game reads from disc into a 0x7D000-byte buffer. This
 * plugin swaps that disc file at activation for the verified resource "trm"
 * (built by tools/trm/n2o_trm.py or the launcher), so the game's own loader,
 * decompressor and parser run unchanged. No level data ships with the game.
 *
 * The game verifies its big files against CHECKSUM.BIN: (u32 word count,
 * u32 sum of the file's little-endian words) per file, or it stops at
 * "CHECKSUM FAILED". The PSXMAP.TRM entry is found by the original file's
 * count and sum and rewritten for the new archive.
 *
 * Enemies are not in the archive: the spawner (func_800321F0) rolls a random one
 * of 16 class bytes from the table of the current stage (0x8008EFC0 + 16 * stage,
 * stages 0-14 = tubes, 15-29 = second lap), so the frequency of a class in the
 * 16 bytes is its spawn chance.
 */
#include "mod_plugins.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define N2O_TRM_PATH       "PSXMAP.TRM"
#define N2O_CHECKSUM_PATH  "CHECKSUM.BIN"
#define N2O_TRM_BUFFER     0x7D000u   /* func_800223B0's load buffer */
#define N2O_TRM_HEADER     (30u * 8u) /* 30 (offset, size) pairs */
#define N2O_CHECKSUM_BYTES 96u        /* 12 (count, sum) entries */

#define N2O_EXE_ENTRY      0x80021500u
#define N2O_EXE_WORD0      0x3C028009u /* lui   v0, 0x8009     */
#define N2O_EXE_WORD1      0x24421174u /* addiu v0, v0, 0x1174 */
#define N2O_ENEMY_TABLES   0x8008EFC0u
#define N2O_ENEMY_BYTES    (30u * 16u)

static uint8_t s_enemies[N2O_ENEMY_BYTES];
static int s_have_enemies;

static uint32_t n2o_word_sum(const uint8_t* p, uint32_t size)
{
    uint32_t sum = 0;
    for (uint32_t i = 0; i + 4 <= size; i += 4)
        sum += (uint32_t)p[i] | (uint32_t)p[i + 1] << 8 |
               (uint32_t)p[i + 2] << 16 | (uint32_t)p[i + 3] << 24;
    return sum;
}

static void n2o_put_u32(uint8_t* p, uint32_t v)
{
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

/* Rewrites the CHECKSUM.BIN entry of the disc's PSXMAP.TRM for the new archive. */
static int n2o_patch_checksums(const uint8_t* trm, uint32_t size, uint8_t table[N2O_CHECKSUM_BYTES])
{
    static uint8_t original[N2O_TRM_BUFFER];
    uint32_t orig_size = 0, table_size = 0, orig_count, orig_sum;

    if (!psx_mod_read_disc_file(N2O_CHECKSUM_PATH, table, N2O_CHECKSUM_BYTES, &table_size) ||
        table_size != N2O_CHECKSUM_BYTES ||
        !psx_mod_read_disc_file(N2O_TRM_PATH, original, sizeof original, &orig_size))
        return 0;
    orig_count = orig_size / 4;
    orig_sum = n2o_word_sum(original, orig_size);
    for (uint32_t e = 0; e < N2O_CHECKSUM_BYTES; e += 8) {
        uint8_t want[8];
        n2o_put_u32(want, orig_count);
        n2o_put_u32(want + 4, orig_sum);
        if (memcmp(table + e, want, 8) == 0) {
            n2o_put_u32(table + e, size / 4);
            n2o_put_u32(table + e + 4, n2o_word_sum(trm, size));
            return 1;
        }
    }
    return 0;
}

static void n2o_tubes_activate(void)
{
    static uint8_t table[N2O_CHECKSUM_BYTES];
    const uint8_t* bytes = NULL;
    uint64_t size = 0;
    uint32_t lba = 0;

    s_have_enemies = psx_mod_current_resource_bytes("enemies", &bytes, &size) &&
                     size == N2O_ENEMY_BYTES;
    if (s_have_enemies)
        memcpy(s_enemies, bytes, N2O_ENEMY_BYTES);
    if (!psx_mod_current_resource_bytes("trm", &bytes, &size))
        return;
    if (size <= N2O_TRM_HEADER || size > N2O_TRM_BUFFER || size % 4 != 0) {
        fprintf(stderr, "n2o.tubes: archive is %llu bytes (needs a multiple of 4, at most %u); "
                "disc tubes unchanged\n", (unsigned long long)size, N2O_TRM_BUFFER);
        return;
    }
    if (!n2o_patch_checksums(bytes, (uint32_t)size, table)) {
        fprintf(stderr, "n2o.tubes: " N2O_CHECKSUM_PATH " entry not found; disc tubes unchanged\n");
        return;
    }
    if (!psx_mod_replace_disc_file(N2O_TRM_PATH, bytes, (uint32_t)size, &lba) ||
        !psx_mod_replace_disc_file(N2O_CHECKSUM_PATH, table, N2O_CHECKSUM_BYTES, &lba))
        fprintf(stderr, "n2o.tubes: could not replace the disc files; tubes may be inconsistent\n");
}

static void n2o_tubes_vblank(void)
{
    if (!s_have_enemies || !psx_mod_game_started() ||
        psx_mod_read_word(N2O_EXE_ENTRY) != N2O_EXE_WORD0 ||
        psx_mod_read_word(N2O_EXE_ENTRY + 4) != N2O_EXE_WORD1)
        return;
    for (uint32_t i = 0; i < N2O_ENEMY_BYTES; i++)
        if (psx_mod_read_byte(N2O_ENEMY_TABLES + i) != s_enemies[i])
            psx_mod_write_byte(N2O_ENEMY_TABLES + i, s_enemies[i]);
}

PSX_MOD_CONSTRUCTOR(n2o_register_tubes_plugin)
{
    (void)psx_mod_register_activation_plugin("n2o.tubes.archive", n2o_tubes_activate);
    (void)psx_mod_register_vblank_plugin("n2o.tubes.archive", n2o_tubes_vblank);
}
