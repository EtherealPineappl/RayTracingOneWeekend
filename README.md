# RAY TRACING IN ONE WEEKEND, IN C++
This is a CPU path tracer written in C++17, following the
book [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html) by Peter Shirly, Trevor David Black, and Steve Hollasch

![Final render: a field of random diffuse, metal and glass spheres](docs/renders/final.png)

## Features
- **Path tracing** with recursive ray bounces (configurable max depth)
- **Materials:** Lambertian diffuse, metal with adjustable fuzz, and glass (dielectric) with
  refraction, total internal reflection and Schlick's approximation for reflectance
- **Antialiasing** through multiple random samples per pixel
- **Gamma correction** (gamma 2)
- **Positionable camera** with vertical field of view, look-from / look-at / up vectors
- **Defocus blur** (depth of field) using a thin-lens approximation
- **Sphere primitives** behind an abstract `hittable` interface, so new shapes plug in
  without changing the renderer

## Beyond the book

The book writes a plain-text PPM image to standard output. This version adds:

- **PNG output** using [stb_image_write](https://github.com/nothings/stb) (v1.19). The
  renderer writes both `render.ppm` and `rendered.png` directly to disk, with no shell
  redirection needed.
- **A pixel buffer** that collects the whole image in memory before writing, which also
  sets up multithreaded rendering (see the roadmap)
- **stb compiled in its own translation unit** (`src/stb_implement.cpp`), so the library's
  implementation is built exactly once
- **CMake build** that works with Visual Studio on Windows and with GCC on Linux
- **Project layout** split into `src/`, `third_party/` and `docs/`

## Building

Requires CMake 3.16+ and a C++17 compiler.

**Command line (Windows or Linux):**

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Then run the executable from the folder you want the images written to:

```bash
# Linux
./build/raytracer

# Windows
build\Release\raytracer.exe
```

**Visual Studio:** use *File → Open → CMake…*, select `CMakeLists.txt`, choose the
**x64-Release** configuration and set `raytracer.exe` as the startup item.

> Always render in **Release**. A Debug build of the final scene is many times slower.

## Usage

The scene is defined in `src/main.cpp`. Edit the spheres and materials there, and set the
camera's public settings before calling `render`:

```cpp
camera cam;
cam.image_width       = 1200;
cam.samples_per_pixel = 500;
cam.max_depth         = 50;
cam.vfov              = 20;
cam.lookfrom          = point3(13, 2, 3);
cam.lookat            = point3(0, 0, 0);
cam.defocus_angle     = 0.6;
cam.focus_dist        = 10.0;

cam.render(world);
```

For quick previews, lower `image_width` (around 400) and `samples_per_pixel` (around 50).

## Performance

Final scene: 1200 × 675 pixels, 500 samples per pixel, max depth 50, about 480 spheres.

| Build | Threads | Render time |
| --- | --- | --- |
| Debug | 1 | 6h |



## Project structure

```
src/
  main.cpp            scene setup
  camera.h            image setup, ray generation, rendering and output
  material.h          lambertian, metal and dielectric materials
  hittable.h          hittable interface and hit records
  hittable_list.h     list of objects in the scene
  sphere.h            ray-sphere intersection
  vec3.h ray.h        vector math and rays
  color.h             color conversion and gamma correction
  interval.h          numeric intervals for ray ranges and clamping
  rtweekend.h         shared constants, random numbers and common headers
  stb_implement.cpp   stb_image_write implementation
third_party/
  stb_image_write.h
docs/
  renders/            images used in this README
```

## Roadmap

- [ ] **v1.1: multithreaded rendering** with `std::thread`, per-thread random number
      generators and before/after timings

## Credits

- [*Ray Tracing in One Weekend*](https://raytracing.github.io/) by Peter Shirley,
  Trevor David Black and Steve Hollasch
- [stb_image_write](https://github.com/nothings/stb) by Sean Barrett (public domain / MIT)

## License

MIT. See [LICENSE](LICENSE).