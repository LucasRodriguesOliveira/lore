# LORE

Lightweight Oliveira Rendering Engine. A small 2D engine on top of [owl](https://github.com/LucasRodriguesOliveira/owl), inspired by [Javidx9's olc::ConsoleGameEngine.](https://github.com/OneLoneCoder/Javidx9/tree/master/ConsoleGameEngine)

# What lore is?

- A pixel engine: a low-resolution canvas of RGB pixels, scaled up to the window.
- You write a class, override three functions, and draw with simple calls.
- Everything beyond the basics (sprites, text, audio, debug tools) is opt-in with bit flags.

## What it is not

- A scene graph
- An ECS
- A physics engine
- A 3D renderer.

# Known Limitations

## Integer Scaling

LORE uses integer scaling to preserve the original pixel dimensions and avoid interpolation artifacts.

When the window dimensions are smaller than the internal canvas, the image may be cropped rather than downscaled. This is an intentional limitation of the current rendering implementation.
