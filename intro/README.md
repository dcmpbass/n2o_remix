# N2O Remixed intro movie (v1.03 production sheet)

An original cold open that plays at boot as an extra movie after Crystal
Method's (the n2o.intro mod, off by default; all three original boot movies
still play). All art is original and generated for this project; the music
("Busy Child" by The Crystal Method, one of N2O's own CD tracks, track 3 on
the US disc) is never stored here: the cut takes it from the player's own disc.

## Style
1990s alternative-comic ink turned into animation: heavy scratchy black ink
lines with uneven brushy weight and hatching, distorted proportions, deep black
shadows, painterly textured colour with muted moody tones and sudden saturated
neon accents. 2D only, no 3D rendering. Character sheets anchor the style.

## Cast (named after the five ships; the four riders are 17)
| Who | Ship / colour | Look |
|---|---|---|
| Mantis (girl) | red | lanky, spiky black hair, oversized red hoodie, glow sticks in both fists |
| Angel (girl) | cyan | petite, two hair buns, cyan bucket hat, huge wide-leg cyan rave pants |
| Trident (boy) | yellow | stocky, round mirror shades, yellow tracksuit, big headphones round his neck |
| Cobra (boy) | purple | tall, broad shoulders, short purple mohawk, purple bomber jacket, black cargo pants, combat boots, silver chain |
| DJ Speedcore | green (the secret fifth ship) | very tall and thin, bald, green visor goggles, long black coat, spidery fingers |
| The bugs | n/a | chunky beetles with chrome mandibles, spiky legs, a loudspeaker cone on the back and a speaker grille in the chest, glowing green eyes |

## Edit (bar-locked to the music)
Busy Child is 125 BPM: one bar is 1.92 s, phrases are 8 bars. The intro starts
where the beat kicks in, builds 16 bars, the speaker burst lands on the first
drop, 16 bars of chaos follow, and the lens cracks on the first beat of the
next phrase with the music cut dead. `cut.json` holds the shot order, the take
and in-point of each shot and its length in bars; `prompts.json` holds the
style, cast, shot prompts and sound-effect prompts.

## Pipeline
1. `n2o_intro_gen.py` (ComfyUI on a GPU box): character `sheets`, video `shots`
   (MiniMax H3 reference-to-video), `sfx` (MMAudio), `upscale` (4x-UltraSharp).
2. `n2o_intro_cut.py`: assembles the cut with the disc music; `--hd` for a
   1080p preview, default 640x480 for the game movie.
3. `n2o_intro_str.py`: encodes the cut to the PS1 movie format the game's own
   player takes (psxavenc: 320x240 MDEC, XA audio), appends the end frames,
   validates it and installs it as the n2o.intro package's resource.
4. The launcher's "N2O Remixed intro movie" checkbox turns it on.

## How it plays (src/mods/n2o_intro_plugin.c)
The movie is appended past the end of the virtual disc with its audio sectors
intact. Two guarded function overrides steer the game's own front end: after
the Crystal Method movie, its movie player is sent round once more, pointed at
ours. With the mod off, the movie missing or other code loaded, the game runs
exactly as stock.
