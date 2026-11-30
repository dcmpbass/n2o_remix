/* n2o_gameplay_plugin.c v1.06 -- N2O gameplay tweaks found through the decomp.
 * v1.06: bonus-round pickups (more often).
 * v1.05: enemy-density cap sites corrected: 0x800605F0 (the default cap) added,
 * 0x80060628 removed (it sets game+0x408, not the cap).
 * v1.04: enemy density (more spawn markers per tube, faster waves).
 * v1.03: firewall tuning (surf speed, re-drop cooldown).
 * v1.02: more special-weapon ammo per pickup.
 * v1.01: invincibility.
 *
 * Starting lives: func_8003BD24 (per-player ship reset) loads the lives count
 * with `ori v0, zero, 3` at 0x8003BD94 and stores it to the player's lives byte
 * (+0x1F4) at 0x8003BDD4 (found 2026-11-22 with the debug server's write trace
 * on 0x8011B354). The plugin swaps that immediate for the chosen count while
 * N2O.EXE is resident.
 *
 * Invincibility: func_8003C8B8 (ship hit) only kills the ship when its
 * invulnerability timer, a halfword at player block +0x9C (stride 0x80), is
 * zero; respawn sets it to 750 and it counts down per frame. The plugin keeps
 * both players' timers topped up.
 *
 * Weapon ammo: the weapon pickup (func_8003B784) adds D_8008F4AC[weapon type]
 * shots (stock 5,8,10,10,7,6,8,15,4 for types 0..8) to the player's special-
 * weapon ammo, capped at 99. The plugin scales that data table while N2O.EXE
 * is resident; the stock bytes are checked first.
 *
 * Firewall tuning: after its first ~13 frames a firewall (func_80033690)
 * advances a fixed 0x100 per frame (addiu at 0x80033E70/0x80033E78), so a
 * player "surfs" it until the tube outruns 256; a faster wall surfs longer.
 * Dropping one sets a re-drop cooldown of 0x50 frames (ori at 0x80030900 /
 * 0x8003090C in func_80030108). Both immediates are swapped while N2O.EXE is
 * resident, only where the stock instruction is present.
 *
 * Enemy density: level init (func_80021980) seeds a3-1 spawn markers (a3 =
 * `ori a3, zero, 0x28` at 0x800219E0, 0x30 at 0x80021A64 when game+0x308 == 2);
 * marker k hatches into an enemy when the level clock passes t1*(k+1) (t1 =
 * `ori t1, zero, 0xF0` at 0x80021A44, 0xD2 at 0x80021A48), at most +0x3FC at a
 * time (game+0x3FC, set in func_80060484 by `ori v0, zero, 4/3/4/6/6` at
 * 0x800605F0 / 0x80060618 / 0x80060694 / 0x80060720 / 0x80060738). The level timer must
 * outlast N*t1, so waves speed up at least as much as the count grows; N stays
 * <= 60 so markers leave room in the 104-slot track pool.
 *
 * Bonus-round pickups: a bonus round (five stars at the end of a tube) spawns
 * pickups from func_8003F498 on a countdown (game+0x374) that restarts from an
 * interval (game+0x378) shrinking each spawn down to a floor. func_8006011C sets
 * the first countdown (`ori v0, zero, 0x3C` at 0x800601A8) and the interval
 * (`ori v0, zero, 0xF0` at 0x800601B0); the floor is `sltiu v0, a2, 0x31` at
 * 0x8003F658. All three shrink by the chosen rate. (Not yet seen in a bonus
 * round headless: reaching one needs a real play-through.)
 */
#include "mod_plugins.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define N2O_EXE_ENTRY       0x80021500u
#define N2O_EXE_WORD0       0x3C028009u /* lui   v0, 0x8009     */
#define N2O_EXE_WORD1       0x24421174u /* addiu v0, v0, 0x1174 */

#define N2O_LIVES_INSN_ADDR 0x8003BD94u
#define N2O_ORI_V0_ZERO     0x34020000u /* ori v0, zero, imm    */
#define N2O_STOCK_LIVES     3u

#define N2O_P1_INVULN       0x8011B1FCu
#define N2O_P2_INVULN       0x8011B27Cu
#define N2O_INVULN_HOLD     750u /* the game's own post-respawn value */

#define N2O_AMMO_TABLE      0x8008F4ACu
#define N2O_WEAPON_TYPES    9u
static const uint8_t k_stock_ammo[N2O_WEAPON_TYPES] = { 5, 8, 10, 10, 7, 6, 8, 15, 4 };
static uint8_t s_ammo[N2O_WEAPON_TYPES];

#define N2O_SURF_INSN_A     0x80033E70u
#define N2O_SURF_INSN_B     0x80033E78u
#define N2O_ADDIU_A0_A0     0x24840000u /* addiu a0, a0, imm */
#define N2O_STOCK_SURF      0x100u
#define N2O_COOLDOWN_INSN_A 0x80030900u
#define N2O_COOLDOWN_INSN_B 0x8003090Cu
#define N2O_STOCK_COOLDOWN  0x50u
static uint32_t s_surf_insn = N2O_ADDIU_A0_A0 | N2O_STOCK_SURF;
static uint32_t s_cooldown_insn = N2O_ORI_V0_ZERO | N2O_STOCK_COOLDOWN;

static uint32_t s_lives_insn = N2O_ORI_V0_ZERO | N2O_STOCK_LIVES;

#define N2O_ORI_A3_ZERO     0x34070000u /* ori a3, zero, imm */
#define N2O_ORI_T1_ZERO     0x34090000u /* ori t1, zero, imm */
#define N2O_MAX_MARKERS     0x3Du       /* a3 - 1 = 60 markers */
typedef struct { uint32_t address, stock, value; } N2oInsn;
static N2oInsn s_density[] = {
    { 0x800219E0u, N2O_ORI_A3_ZERO | 0x28u, 0 }, { 0x80021A64u, N2O_ORI_A3_ZERO | 0x30u, 0 },
    { 0x80021A44u, N2O_ORI_T1_ZERO | 0xF0u, 0 }, { 0x80021A48u, N2O_ORI_T1_ZERO | 0xD2u, 0 },
    { 0x800605F0u, N2O_ORI_V0_ZERO | 4u, 0 },    { 0x80060618u, N2O_ORI_V0_ZERO | 3u, 0 },
    { 0x80060694u, N2O_ORI_V0_ZERO | 4u, 0 },    { 0x80060720u, N2O_ORI_V0_ZERO | 6u, 0 },
    { 0x80060738u, N2O_ORI_V0_ZERO | 6u, 0 },
};
#define N2O_DENSITY_SITES (sizeof s_density / sizeof s_density[0])

static N2oInsn s_pickups[] = {
    { 0x800601A8u, N2O_ORI_V0_ZERO | 0x3Cu, 0 },   /* first pickup delay */
    { 0x800601B0u, N2O_ORI_V0_ZERO | 0xF0u, 0 },   /* pickup interval */
    { 0x8003F658u, 0x2CC20000u | 0x31u, 0 },       /* sltiu v0, a2, imm: interval floor */
};
#define N2O_PICKUP_SITES (sizeof s_pickups / sizeof s_pickups[0])

static int n2o_resident(void)
{
    return psx_mod_game_started() &&
           psx_mod_read_word(N2O_EXE_ENTRY) == N2O_EXE_WORD0 &&
           psx_mod_read_word(N2O_EXE_ENTRY + 4) == N2O_EXE_WORD1;
}

static void n2o_starting_lives_activate(void)
{
    char value[16];
    unsigned long lives = N2O_STOCK_LIVES;
    if (psx_mod_option_value("n2o.gameplay", "starting-lives", "lives", value, sizeof value))
        lives = strtoul(value, NULL, 10);
    if (lives < 1 || lives > 9)
        lives = N2O_STOCK_LIVES;
    s_lives_insn = N2O_ORI_V0_ZERO | (uint32_t)lives;
}

static void n2o_starting_lives_vblank(void)
{
    if (n2o_resident() &&
        psx_mod_read_word(N2O_LIVES_INSN_ADDR) == (N2O_ORI_V0_ZERO | N2O_STOCK_LIVES))
        psx_mod_write_code_word(N2O_LIVES_INSN_ADDR, s_lives_insn);
}

static void n2o_invincible_vblank(void)
{
    if (!n2o_resident())
        return;
    if (psx_mod_read_half(N2O_P1_INVULN) < N2O_INVULN_HOLD)
        psx_mod_write_half(N2O_P1_INVULN, N2O_INVULN_HOLD);
    if (psx_mod_read_half(N2O_P2_INVULN) < N2O_INVULN_HOLD)
        psx_mod_write_half(N2O_P2_INVULN, N2O_INVULN_HOLD);
}

static void n2o_weapon_ammo_activate(void)
{
    char value[16];
    unsigned mul = 2;
    if (psx_mod_option_value("n2o.gameplay", "weapon-ammo", "amount", value, sizeof value))
        mul = strcmp(value, "max") == 0 ? 99u : (unsigned)strtoul(value, NULL, 10);
    if (mul < 1 || mul > 99)
        mul = 2;
    for (uint32_t i = 0; i < N2O_WEAPON_TYPES; i++) {
        const unsigned v = k_stock_ammo[i] * mul;
        s_ammo[i] = (uint8_t)(v > 99 ? 99 : v);
    }
}

static void n2o_weapon_ammo_vblank(void)
{
    if (!n2o_resident())
        return;
    for (uint32_t i = 0; i < N2O_WEAPON_TYPES; i++)
        if (psx_mod_read_byte(N2O_AMMO_TABLE + i) == k_stock_ammo[i])
            psx_mod_write_byte(N2O_AMMO_TABLE + i, s_ammo[i]);
}

static unsigned n2o_option_uint(const char* feature, const char* option, unsigned fallback,
                                unsigned lo, unsigned hi)
{
    char value[16];
    unsigned v = fallback;
    if (psx_mod_option_value("n2o.gameplay", feature, option, value, sizeof value))
        v = (unsigned)strtoul(value, NULL, 10);
    return v >= lo && v <= hi ? v : fallback;
}

static void n2o_firewall_activate(void)
{
    s_surf_insn = N2O_ADDIU_A0_A0 | n2o_option_uint("firewall", "surf", N2O_STOCK_SURF, 0x100, 0x400);
    s_cooldown_insn = N2O_ORI_V0_ZERO | n2o_option_uint("firewall", "cooldown", N2O_STOCK_COOLDOWN, 1, 0x50);
}

static void n2o_patch_insn(uint32_t address, uint32_t stock, uint32_t replacement)
{
    if (psx_mod_read_word(address) == stock)
        psx_mod_write_code_word(address, replacement);
}

/* count / pace in percent of stock; pace is raised to count so every marker hatches in time. */
static void n2o_density_activate(void)
{
    const unsigned count = n2o_option_uint("enemy-density", "count", 100, 100, 150);
    unsigned pace = n2o_option_uint("enemy-density", "pace", 100, 100, 200);
    if (pace < count)
        pace = count;
    for (size_t i = 0; i < N2O_DENSITY_SITES; i++) {
        N2oInsn* site = &s_density[i];
        const uint32_t op = site->stock & 0xFFFF0000u, imm = site->stock & 0xFFFFu;
        uint32_t v;
        if (i < 2) {
            v = imm * count / 100;
            if (v > N2O_MAX_MARKERS)
                v = N2O_MAX_MARKERS;
        } else if (i < 4) {
            v = imm * 100 / pace;
        } else {
            v = imm * pace / 100;
        }
        site->value = op | v;
    }
}

static void n2o_density_vblank(void)
{
    if (!n2o_resident())
        return;
    for (size_t i = 0; i < N2O_DENSITY_SITES; i++)
        n2o_patch_insn(s_density[i].address, s_density[i].stock, s_density[i].value);
}

static void n2o_firewall_vblank(void)
{
    if (!n2o_resident())
        return;
    n2o_patch_insn(N2O_SURF_INSN_A, N2O_ADDIU_A0_A0 | N2O_STOCK_SURF, s_surf_insn);
    n2o_patch_insn(N2O_SURF_INSN_B, N2O_ADDIU_A0_A0 | N2O_STOCK_SURF, s_surf_insn);
    n2o_patch_insn(N2O_COOLDOWN_INSN_A, N2O_ORI_V0_ZERO | N2O_STOCK_COOLDOWN, s_cooldown_insn);
    n2o_patch_insn(N2O_COOLDOWN_INSN_B, N2O_ORI_V0_ZERO | N2O_STOCK_COOLDOWN, s_cooldown_insn);
}

/* rate in percent of stock frequency: every delay is divided by it. */
static void n2o_pickups_activate(void)
{
    const unsigned rate = n2o_option_uint("bonus-pickups", "rate", 100, 100, 300);
    for (size_t i = 0; i < N2O_PICKUP_SITES; i++) {
        N2oInsn* site = &s_pickups[i];
        site->value = (site->stock & 0xFFFF0000u) | ((site->stock & 0xFFFFu) * 100 / rate);
    }
}

static void n2o_pickups_vblank(void)
{
    if (!n2o_resident())
        return;
    for (size_t i = 0; i < N2O_PICKUP_SITES; i++)
        n2o_patch_insn(s_pickups[i].address, s_pickups[i].stock, s_pickups[i].value);
}

PSX_MOD_CONSTRUCTOR(n2o_register_gameplay_plugins)
{
    (void)psx_mod_register_activation_plugin("n2o.gameplay.starting-lives", n2o_starting_lives_activate);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.starting-lives", n2o_starting_lives_vblank);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.invincible", n2o_invincible_vblank);
    (void)psx_mod_register_activation_plugin("n2o.gameplay.weapon-ammo", n2o_weapon_ammo_activate);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.weapon-ammo", n2o_weapon_ammo_vblank);
    (void)psx_mod_register_activation_plugin("n2o.gameplay.firewall", n2o_firewall_activate);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.firewall", n2o_firewall_vblank);
    (void)psx_mod_register_activation_plugin("n2o.gameplay.enemy-density", n2o_density_activate);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.enemy-density", n2o_density_vblank);
    (void)psx_mod_register_activation_plugin("n2o.gameplay.bonus-pickups", n2o_pickups_activate);
    (void)psx_mod_register_vblank_plugin("n2o.gameplay.bonus-pickups", n2o_pickups_vblank);
}
