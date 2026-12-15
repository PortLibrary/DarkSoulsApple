# DarkSoulsApple

Experimental native ARM64 iOS recompilation project for Dark Souls, by [PortLibrary.com](https://portlibrary.com/).

**Current development build: v1.0 RC6 (build 26).**

**Tested on iPhone 17 Pro — 30 FPS achieved in gameplay.**

**PlayCover on Apple Silicon Mac — smooth gameplay at the 30 FPS target.**

## Features
- Metal rendering at original 720p resolution with accurate shaders.
- 30 FPS target, automatic SPU workers and fixed pacing.
- Touch and physical controller support.
- Local game import and persistent shader recipe cache.

## Requirements
- ARM64 iPhone or iPad, iOS/iPadOS 17 or later (deployment target, not a verified compatibility list).
- Legally obtained supported Dark Souls PS3 game data (BLUS30782 v1.00), matching locally prepared executable and required firmware.
- Local development requires macOS, Xcode, CMake, Ninja and upstream recompilation tools.

## Development status
RC6 passed targeted tests and a short local PlayCover gameplay route on an M1 Pro Mac. The project owner reports very smooth gameplay in PlayCover. RC6 has also been tested on a physical iPhone 17 Pro (A19 Pro), with 30 FPS reported during gameplay by the project owner. Sustained frame pacing and performance across all areas have not yet been independently benchmarked. Frame drops and graphical defects may remain. See [release notes](RELEASE_NOTES.md).

## Community contributions

Want to add features, improve performance, fix bugs, or develop your own build? Contributions are welcome. Fork the repository, make improvements and submit a pull request. You can also share reproducible bug reports through [GitHub Issues](https://github.com/PortLibrary/DarkSoulsApple/issues).

- [Contribution guidelines](CONTRIBUTING.md)
- [Build environment and development guide](BUILDING.md)
- [Selected RC6 runtime source and tests](runtime-samples/)

The public source is currently partial; the full reproducible iOS build pipeline is not yet available.

## Credits and rights
- [dark-souls-ps3-recomp](https://github.com/timboat/dark-souls-ps3-recomp) — timboat (MIT).
- [ps3recomp](https://github.com/sp00nznet/ps3recomp) — Ned Heller / sp00nznet (MIT).

Unofficial project, not affiliated with FromSoftware or Bandai Namco. Dark Souls and its game code, assets and trademarks belong to their respective rights holders. The upstream MIT licenses do not license the original game. The main source branch excludes game files, firmware, generated game code and precompiled game executables.
