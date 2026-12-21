# Voxel Sandbox — Android native engine foundation

An original Minecraft-inspired voxel sandbox project for Android. The current repository milestone is the native rendering and deterministic terrain foundation; it is not yet a complete survival game.

## Toolchain

- Android Studio / Android SDK 35
- JDK 17
- Android NDK (side-by-side)
- CMake 3.22.1
- Gradle 8.9
- Kotlin 2.0.21
- Android Gradle Plugin 8.7.3

## Build

Open the repository root in Android Studio and allow Gradle sync, then run the `app` configuration on an Android 8.0+ device or emulator that supports OpenGL ES 3.0.

With Gradle 8.9 installed and Android SDK/NDK configured:

```bash
gradle assembleDebug
```

APK output: `app/build/outputs/apk/debug/app-debug.apk`.

## Current milestone

- Kotlin Activity and immersive landscape OpenGL ES surface.
- JNI bridge to a C++20 native engine.
- Deterministic seed-based terrain height and chunk data.
- Visible-face chunk mesh generation.
- OpenGL ES 3 rendering and drag-to-look input.
- GitHub Actions Android debug-build workflow.

## Not implemented yet

Greedy meshing, cross-chunk neighbor sampling, proper camera/player physics, touch HUD/joystick, block interaction, persistence, texture atlases, gameplay systems, mobs, dimensions, audio, multiplayer, and release hardening are future milestones. The current renderer uses temporary per-block face colors and is not a finished game.

## Milestone sequence

1. Android/native engine and first rendered terrain.
2. Chunk streaming, greedy meshing, culling, and texture atlas.
3. Player movement, collision, raycasting, mining, and placement.
4. Inventory, crafting, survival, and world persistence.
5. Biomes, structures, mobs, and AI.
6. Nether/End dimensions and portals.
7. Pixel-art assets, animation, particles, and audio.
8. Multiplayer and dedicated server.
9. Device profiling, optimization, and release packaging.
