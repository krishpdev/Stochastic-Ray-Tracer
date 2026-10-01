# Stochastic Ray Tracer (C++ & OpenGL)

A Monte Carlo stochastic path tracer written in C++17 with an OpenGL 3.3 progressive display pipeline, BVH acceleration, physically based materials, and a low-polygon monkey face scene.

## Features
- **Monte Carlo Path Tracing**: Cosine-weighted hemisphere sampling, GGX-like glossy/metallic reflections, dielectric refraction (Fresnel/Schlick), emissive area lights, and Russian roulette path termination.
- **BVH Acceleration**: Median-split Bounding Volume Hierarchy with AABB slab tests and Möller–Trumbore ray-triangle intersection.
- **OpenGL 3.3 Display Pipeline**: Progressive floating-point (`GL_RGBA32F`) accumulation texture rendered via GLSL shaders with ACES Filmic tone mapping and sRGB gamma correction.
- **Interactive & Headless Modes**: Supports interactive GLFW OpenGL viewing when GLFW3 is installed, plus multi-threaded headless rendering to PNG/PPM.

## Building

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Running

```bash
# Headless render to PNG
./build/stochastic_raytracer --headless --samples 128 --width 800 --height 600 --output renders/monkey_face.png

# Interactive OpenGL mode (requires GLFW3 and a display server)
./build/stochastic_raytracer --samples 256
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```
