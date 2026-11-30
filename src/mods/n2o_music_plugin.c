/* n2o_music_plugin.c v1.00 -- "bring your own music" for N2O's CD-audio soundtrack.
 *
 * N2O's music is Red Book audio, disc tracks 2..11. At activation this plugin
 * rebuilds the CD-DA playlist through the framework (psx_mod_append_cdda_tracks):
 * each game track whose verified resource "trackNN" is present plays that raw
 * 44.1 kHz stereo PCM file; every other track keeps the disc's own audio. The
 * native CD controller still does playback, looping, volume and save states.
 *
 * The package manifest (resource sizes/SHA-256) and the raw PCM files are made
 * by the launcher from the player's own music, so no audio ships with the game.
 */
#include "mod_plugins.h"

#include <stdint.h>
#include <stdio.h>

#define N2O_FIRST_MUSIC_TRACK 2u
#define N2O_MUSIC_TRACKS      10u
#define CD_SECTOR_BYTES       2352u

static void n2o_music_activate(void)
{
    PSXModCDDATrack tracks[N2O_MUSIC_TRACKS];
    char ids[N2O_MUSIC_TRACKS][8];
    uint32_t first_lbas[N2O_MUSIC_TRACKS], sector_counts[N2O_MUSIC_TRACKS];

    for (uint32_t i = 0; i < N2O_MUSIC_TRACKS; i++) {
        const uint32_t disc_track = N2O_FIRST_MUSIC_TRACK + i;
        const uint8_t* bytes = NULL;
        uint64_t size = 0;
        snprintf(ids[i], sizeof ids[i], "track%02u", (unsigned)disc_track);
        if (psx_mod_current_resource_bytes(ids[i], &bytes, &size) &&
            size >= CD_SECTOR_BYTES) {
            tracks[i] = (PSXModCDDATrack){ ids[i], 0, (uint32_t)(size / CD_SECTOR_BYTES), 0 };
        } else {
            tracks[i] = (PSXModCDDATrack){ NULL, 0, 0, disc_track };
        }
    }
    if (!psx_mod_append_cdda_tracks(tracks, N2O_MUSIC_TRACKS, first_lbas, sector_counts))
        fprintf(stderr, "n2o.music: CD-DA playlist rejected; disc music unchanged\n");
}

PSX_MOD_CONSTRUCTOR(n2o_register_music_plugin)
{
    (void)psx_mod_register_activation_plugin("n2o.music.playlist", n2o_music_activate);
}
