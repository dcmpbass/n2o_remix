#include "mod_plugins.h"
#include "netplay_host_catalog.h"
#include "psx_sha256.h"

#include <string.h>

/*
 * n2o_netplay_plugin.c v1.02 -- N2O's qualified host-simulation catalog.
 * v1.02: revision 2 of both profiles: matches now run the players' own mods
 * (game.toml [netplay] content_negotiation), soaked modded. v1.01: adds
 * n2o-direct-ip (any Direct IP route). v1.00: loopback profile.
 *
 * Since framework PR #996 every netplay start requires a title-owned catalog
 * of host simulation profiles (netplay_host_startup.hpp). Each profile is the
 * title's own trusted claim: "this simulation has been tested to stay in step
 * on these CPU architectures with this execution backend". The framework then
 * adds the hard checks itself: identical executable SHA-256 on every peer,
 * canonical FP environment, sealed overlays, builtin BIOS, and an agreement
 * exchanged before the first guest cycle.
 *
 * N2O registers no gameplay netplay profile: content negotiation runs each
 * player's own mod plan and the peers compare plan fingerprints before the
 * first guest cycle, so the catalog is registered as the vanilla title policy.
 *
 * Profiles: x64 hosts, ENHANCED backend, no required CPU features. Neither is
 * PORTABLE, so a host whose CPU features cannot be detected is not offered
 * one (untested); neither is OBSERVER (spectating untested).
 *  - n2o-direct-loopback: PSX_HOST_PROFILE_DIRECT_LOOPBACK, offered only when
 *    --net-bind and --net-peer are both 127.0.0.1:<port>. Higher priority, so
 *    loopback sessions keep the narrower claim.
 *  - n2o-direct-ip: no route flag, so any Direct IP / LAN route.
 * Widen a scope (arm64, PORTABLE, observers) only with a NEW profile after
 * testing it.
 *
 * Each 32-byte qualification is SHA-256 of that profile's record, which names
 * the profile, its scope and the evidence it rests on. Change the record (and
 * bump the revision) whenever the claim changes. macOS needs the framework's
 * __APPLE__ image anchor in host_executable_identity.cpp.
 */
static const char n2o_loopback_record[] =
    "title=SLUS-00637 N2O\n"
    "profile=n2o-direct-loopback\n"
    "revision=2\n"
    "scope=direct-ip numeric-loopback, 2 players, delay-sync and rollback\n"
    "host=x64, backend=ENHANCED, same executable on both peers\n"
    "evidence=2026-11-23 x64 macOS, two headless instances, split two player:\n"
    "  delay-sync 2246 and rollback 901 runtime core digests identical,\n"
    "  no input desync, equal-frame CPU state and player blocks identical\n"
    "evidence=2026-11-28 content negotiation, both peers modded (custom tubes +\n"
    "  enemy tables, enemy density, firewall, starting lives, reactive glow inert):\n"
    "  rollback 942 digests identical; with a link simulator (40+/-15 ms each way,\n"
    "  3% loss) rollback 668 + 668 digests identical; one option differing is\n"
    "  refused before guest frame 0. Open: one earlier lossy rollback run stalled\n"
    "  in rollback recovery at sim 6200 (digests identical; rerun with the same\n"
    "  seed passed), so lossy-link rollback recovery is not claimed stall-free\n";

static const char n2o_direct_ip_record[] =
    "title=SLUS-00637 N2O\n"
    "profile=n2o-direct-ip\n"
    "revision=2\n"
    "scope=direct-ip any route (LAN / internet), 2 players, delay-sync and rollback\n"
    "host=x64, backend=ENHANCED, same executable on both peers\n"
    "evidence=2026-11-23 x64 macOS, two headless instances on the host's LAN IPv4\n"
    "  (non-loopback route; rollback run with the host learning its peer),\n"
    "  split two player: delay-sync 997 and rollback 879 runtime core digests\n"
    "  identical, no input desync, equal-frame CPU state and player blocks identical\n"
    "evidence=2026-11-28 modded peers under content negotiation (see loopback record)\n";

static PSXHostProfileRule n2o_rules[2];

static void n2o_rule(PSXHostProfileRule *rule, const char *profile, uint32_t priority,
                     uint32_t flags, const char *record, size_t record_size) {
    strcpy(rule->profile, profile);
    rule->revision = 2u;
    rule->priority = priority;
    rule->flags = flags;
    rule->implementation_count = 1u;
    rule->implementations[0].backend = PSX_HOST_BACKEND_ENHANCED;
    rule->implementations[0].architectures = 1u << PSX_HOST_ARCH_X64;
    rule->implementations[0].required_features = 0u;
    psx_sha256_compute((const uint8_t *)record, record_size - 1, rule->qualification);
}

static int n2o_host_profiles(const PSXModNetplayHostStartup *startup,
                             PSXHostProfileCatalog *out) {
    (void)startup; /* The rules' flags/implementations carry the whole scope. */
    if (!n2o_rules[0].revision) {
        n2o_rule(&n2o_rules[0], "n2o-direct-loopback", 2u, PSX_HOST_PROFILE_DIRECT_LOOPBACK,
                 n2o_loopback_record, sizeof n2o_loopback_record);
        n2o_rule(&n2o_rules[1], "n2o-direct-ip", 1u, 0u,
                 n2o_direct_ip_record, sizeof n2o_direct_ip_record);
    }
    out->rules = n2o_rules;
    out->count = 2u;
    return 1;
}

PSX_MOD_CONSTRUCTOR(n2o_register_netplay_plugin) {
    (void)psx_mod_register_vanilla_host_profiles(n2o_host_profiles);
}
