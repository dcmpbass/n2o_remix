/* n2o_cheats_plugin.c v1.01 -- N2O's own password cheats as Mods-page toggles.
 * v1.01: Speedcore unlock (the "fifth ship" code raises the ship count).
 *
 * The "enter codes" screen sets one byte per cheat in a flag table at
 * 0x8011B471..0x8011B477 (mapped 2026-11-22 by entering each code and diffing
 * guest RAM). Each enabled feature holds its byte at 1 every VBlank, so the
 * game behaves exactly as if the code had been typed in.
 *
 * The fifth-ship code instead raises the selectable ship count (word at
 * 0x8011B4DC) from 4 to 5, adding Speedcore (code handler in func_8006761C).
 *
 * Writes happen only while N2O.EXE is resident (its first two code words are
 * checked), so boot/loader code that reuses that RAM is never touched.
 */
#include "mod_plugins.h"

#include <stdint.h>

#define N2O_EXE_ENTRY      0x80021500u
#define N2O_EXE_WORD0      0x3C028009u /* lui   v0, 0x8009      */
#define N2O_EXE_WORD1      0x24421174u /* addiu v0, v0, 0x1174  */

static int n2o_resident(void)
{
    return psx_mod_game_started() &&
           psx_mod_read_word(N2O_EXE_ENTRY) == N2O_EXE_WORD0 &&
           psx_mod_read_word(N2O_EXE_ENTRY + 4) == N2O_EXE_WORD1;
}

static void n2o_hold_flag(uint32_t address)
{
    if (n2o_resident() && psx_mod_read_byte(address) != 1)
        psx_mod_write_byte(address, 1);
}

#define N2O_SHIP_COUNT     0x8011B4DCu

static void n2o_cheat_speedcore(void)
{
    if (n2o_resident() && psx_mod_read_word(N2O_SHIP_COUNT) == 4)
        psx_mod_write_word(N2O_SHIP_COUNT, 5);
}

#define N2O_CHEAT(name, address) \
    static void n2o_cheat_##name(void) { n2o_hold_flag(address); }

N2O_CHEAT(no_bonus_reset, 0x8011B471u)
N2O_CHEAT(water,          0x8011B472u)
N2O_CHEAT(bonus_levels,   0x8011B473u)
N2O_CHEAT(firewalls,      0x8011B474u)
N2O_CHEAT(weapons,        0x8011B475u)
N2O_CHEAT(lives,          0x8011B476u)
N2O_CHEAT(all_levels,     0x8011B477u)

PSX_MOD_CONSTRUCTOR(n2o_register_cheat_plugins)
{
    (void)psx_mod_register_vblank_plugin("n2o.cheats.no-bonus-reset", n2o_cheat_no_bonus_reset);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.water", n2o_cheat_water);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.bonus-levels", n2o_cheat_bonus_levels);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.firewalls", n2o_cheat_firewalls);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.weapons", n2o_cheat_weapons);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.lives", n2o_cheat_lives);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.all-levels", n2o_cheat_all_levels);
    (void)psx_mod_register_vblank_plugin("n2o.cheats.speedcore", n2o_cheat_speedcore);
}
