# Contributing to DarkSoulsApple

Community contributions are welcome! Developers are encouraged to improve the iOS port, investigate performance issues, add device support, and experiment with their own local builds.

## How to contribute

1. Fork this repository and create a feature branch.
2. Review [BUILDING.md](BUILDING.md), the upstream projects and the available runtime samples.
3. Make a focused change, test it, and open a pull request describing the change and its results.

## Areas where help is welcome

- SPU/PPU performance and scheduling
- Metal shader compilation, texture correctness and frame pacing
- Memory usage and asset streaming
- Audio, touch controls and physical controllers
- Device compatibility, crash fixes and build documentation

Please keep rendering accuracy as a priority. Do not silently skip draws to improve FPS. Include before/after frame-time data where possible.

## Reporting bugs

Open an issue with the app version, device model, OS version, settings, game region/version, affected area, reproduction steps and relevant log excerpts. Include screenshots if they demonstrate the issue. Remove private information, signing credentials, save data and game-derived caches before sharing.

## Source and rights

The repository currently contains documentation and selected RC6 runtime components and tests, not a complete independently buildable iOS source tree. See [BUILDING.md](BUILDING.md) for the current limitations. Contributions must be code or material you have the right to share. Do not submit original game binaries, disc images, firmware, generated game code, or private signing material. Respect upstream licenses and attribution.

Thank you for helping improve DarkSoulsApple!

— PortLibrary.com
