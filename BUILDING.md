# Building and development

## Current status

The public repository is a starting point for contributors. The complete RC6 iOS integration, patched runtime tree and reproducible build pipeline have not yet been published. Cloning this repository alone will not produce the RC6 IPA.

## Upstream foundations

- [Unhollowed / Dark Souls PS3 recomp](https://github.com/timboat/dark-souls-ps3-recomp), development baseline 73f54c2.
- [ps3recomp](https://github.com/sp00nznet/ps3recomp), runtime baseline 4e8f3ca8.

Review the upstream setup instructions for generating native code locally from legally obtained supported game data (BLUS30782 v1.00). Do not redistribute the generated game code or firmware without the applicable rights.

## iOS build environment used by the project

- Apple Silicon macOS, Xcode and iPhoneOS SDK
- CMake, Ninja and Python
- SDL2 2.32.10, glslang 16.2.0, SPIRV-Cross vulkan-sdk-1.4.341.0
- ARM64, iOS deployment target 17.0
- Metal rendering and an iOS host layer

The RC6 development build uses a locally patched runtime and host integration. These versions document the environment, not a guaranteed standalone build recipe.

## Available RC6 source samples

The `runtime-samples/` directory contains the SPU ring queue and context initialization helpers plus a standalone queue regression test. The context helper requires the compatible upstream SPU context definitions. These are selected components, not a drop-in replacement for the full runtime.

Run the standalone queue test from this repository's root:

```sh
cc -O2 -std=c11 -pthread -I runtime-samples runtime-samples/test_queue.c -o /tmp/dsjq-test
/tmp/dsjq-test
```

Expected output: one million jobs processed with three consumers, with no lost, duplicate or corrupted descriptors.

For independent development, preserve the guest program's semantics and compare behavior against a known baseline. Start from the upstream source, integrate changes individually, and validate rendering, audio, frame timing and memory before publishing results.

## Recommended test profile

720p, 30 FPS target, accurate shaders, two SPU workers, fixed pacing and 60 ms audio buffer. Record the device, OS, cache state, test area and duration. PlayCover results do not replace physical iOS testing.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Community improvements and independent implementations are welcome.
