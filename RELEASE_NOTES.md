# DarkSoulsApple v1.0 RC6

Build 26 · ARM64 · Minimum deployment target iOS 17.0

## Changes
- Reduced redundant SPU context initialization while retaining byte-for-byte context equivalence.
- Fixed SPU job queue slot ownership and publication ordering.
- Corrected texture-cache identity for different mip counts and recovery after transient allocation failure.
- Scoped temporary Metal objects during FIFO drains; improved shader prewarming.
- Recommended profile: 720p, 30 FPS target, automatic SPU workers (two in tested profile), fixed pacing, 60 ms audio buffer. Experimental presentation modes disabled by default.

## Validation
- 97 context equivalence comparisons passed.
- One million queue jobs with three consumers: no missing, duplicate or corrupt descriptors in the fixture.
- Short local Undead Burg route: mean display FPS 29.80 (RC5: 28.33), worst hitch 141.67 ms (RC5: 150 ms). Sample duration and camera position differed, so these are not controlled device benchmarks.
- PlayCover on Apple Silicon (M1 Pro): the project owner reports very smooth gameplay at the 30 FPS target. Occasional frame-time spikes were recorded in the short local benchmark above.
- Physical device test: iPhone 17 Pro (A19 Pro) — 30 FPS achieved during gameplay, as reported by the project owner.
- RC6 build and IPA integrity checks passed. Sustained combat, full visual validation and the separate SPU stack fixture remain incomplete.

## Known limitations
Unseen shaders, frame drops, graphical defects and memory pressure can still occur. No universal 30/60 FPS guarantee. This is documentation for a development candidate, not a distributed game binary.
