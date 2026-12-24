Ray Tracing (ongoing)
====================================================================================================

This is my raytracer implementation based on the "Ray Tracing In One Weekend" series, the Physically Based Rendering textbook, and other references I found online.

### Latest: Mesh import works

![foo][outrt12]

Mesh import works (ignoring vertex normals and a few other features). Texture mapping remains very primative (solid colours only).


### Bound Volume Hierarchies w/ Surface Area Heuristic

![foo][bvhexample]

[bvhexample]: out/rt11DRAWNBVHBETTER.jpg
Bound Volume Hierarchies enable fast scene traversal.

### Metallic Spheres:

| ![foo][out8_all]  | ![foo][outfinal]  |
|:---------------------------:|:---------------------------:|
|Three metallic spheres (no fuzz)| Showing off all interactions |

### Dielectric:
| ![foo][out9_glass_on_metal] | ![foo][out10] |
|:---------------------------:|:---------------------------:|
|Dielectric sphere on metal|Glass (two-layer dielectric), diffuse, and fuzzy metal|


### Debug Mode (#hit tests):
| ![foo][debugexampleBVH] |![foo][debugexampleLINEAR]  |
|:---------------------------:|:---------------------------:|
| BVH (lightest pix: 32 hits) |  Linear: (lightest pix: 39 hits)|

### And here are some arbitrary camera angles I was proud of (as of rt6): 

| ![foo][out6_far] | ![RT The Next Week][out6_near] | ![foo][out6_side] | ![RT The Next Week][out6_top_left] |
|:----------------------------:|:---------------------------:|:----------------------------:|:---------------------------:|
|   Spheres far    |  Spheres near | spheres from the side | spheres from the top | 

![foo][angles]

## Next Steps
I ~~am~~ was reading and following this [textbook] [and it's follow-up][textbook2] out-of-order, but the spheres are taking too long to render to iterate quickly so my plans are to tackle performance bottlenecks. Roughly, this looks like:

### Performance
  * [x] Add as many threads as there are cores on machine
    * [ ] Benchmark using `std::atomic<int>` (dynamic allocation) vs assigning batching pixels by multiple of thread id (static allocation).
  * [x] Introduce a debug mode that outputs the cost of each tile (time spent rendering that tile mapped by colour)
  * [x] Bound Volume Hierarchy with Surface Area Heuristics
  * [x] Move away from virtual dispatch
      - Cool part: Implement interface concept using C++20 `contract`, `std::varient` and `std::visit` rather than inheriting from an abstract class
      - https://godbolt.org/z/h7Tn9axx7 vs using C++20 https://godbolt.org/z/E3vb5v1n8
  * [ ] Understand stratified sampling (?)

### Features 
  * [x] Factor out the camera implementation to debug the warped effect
    * see [rt5] and [rt5dbg]
  * [x] Understand why the colours are different between the two camera approaches
  * [x] Add a diffuse lighting and shade accordingly
  * [x] Add different sphere materials
  * [x] Anti-aliasing
  * [ ] Understand cosine normal sampling
  * [x] ~~Feature flag to disable reflectance in dielectric materials~~
  * [x] Cubes and exotic knots
  * [x] TRIANGLES? And strap on a mesh importer
  * [x] Defocus blur for more camera-like rendering
  * [x] ~~Parallel Rust implementation?~~
  * [ ] Texture mapping
    * [x] Move reflectance/refractance out of sphere.h and into the general primative interface
    * [x] Add texture to materials classes
    * [x] Add texture parsing to obj_parser
    * [ ] Add texture that takes as input a file and maps it to an object
  * [ ] Improve obj_parser
    * [ ] Split into header and cc files
    * [ ] Have it generate separate meshes for each named object
  * [ ] Coordinate system transformations for meshes (so not everything is at the centre)
  * [ ] Add colour remix thing to meshes so I can render many colourful horses
  * [ ] Add more complex features to mesh rendering (like vertex normals)
    * [ ] Deprecate all shapes which are not triangle
  * [ ] Improvements to BVH
    * [ ] BVH uses triangle centroids rather than triangle bound boxes
    * [ ] BVH can traverse using Morton Curve

### Files
The files in `src/examples` act as "checkpoints" along the journey to render 1001 spheres:

- [rt1] is just a shaded plane
- [rt2] uses vec3 but does the same
- [rt3] draws 1 spheres and shades it according using normals
- [rt4] simplifies the sphere equation and draws 3 spheres, which are warped (zoom out makes this obvious). [rt4dbg] attempts to deal with the warping problem by diverging from the book in terms of camera setup.
- [rt5] introduces the concept of the "world" with objects in the world, checks hit intersections and returns the nearest one. [rt5dbg] diverges in terms of camera setup.
- [rt6] factors out the camera and applies vertial-field-of-view transforms
- [rt7] tries to introduce diffuse lighting and shadow interactions between the spheres, currently breaking camera.
- [rt8] renders metal spheres
- [rt9] adds dielectric spheres. when the metal fuzz factor is 0, they act like spherical mirrors
- [rt10] renders all three materials in one scene
- [rt11] does the same with a slighly more abnormal sphere distribution
- [rtfinal] generates 900 little spheres and 2 big ones
- [rt12] generates a scene with a horse and three spheres. The floor has a check texture.

The spheres will be improving.

### Running this code
[RayTracing in One Weekend][textbook] uses `cmake` so I am as well. To make these on your own you need `imagemagick` and `cmake` and should just be able to run `./makert <rtnumber>`.

[out5]:            out/rt5.png
[out5dbg]:         out/rt5dbg.png
[out6_near]:       out/rt6_near.png
[out6_far]:        out/rt6_far.png
[out6_side]:       out/rt6_side.png
[out6_top_left]:   out/rt6_top_left.png
[out7_FIXED]:      out/rt7_lotsofpixels_onesphere.png
[out7_FIXED3]:     out/rt7_lotsofpixels.png
[out7_side]:       out/rt7_lotsofpixels_side.png
[out8_all]:        out/rt8_maxdepth50_all.png
[out9_glass_on_metal]: out/rt9_highfidelity_onesphere.png
[out10]:          out/rt10_no_reflectance.jpg
[outfinal]:          out/rtfinal.png
[outrt12]:         out/rt12-horse-with-balls.png
[angles]:          out/horses-dbg.png
[rt1]:             src/examples/ray-tracing1.cc
[rt2]:             src/examples/ray-tracing2.cc
[rt3]:             src/examples/ray-tracing3.cc
[rt4]:             src/examples/ray-tracing4.cc
[rt4dbg]:          src/examples/ray-tracing4-debug.cc
[rt5]:             src/examples/ray-tracing5.cc
[rt5dbg]:          src/examples/ray-tracing5-debug.cc
[rt6]:             src/examples/ray-tracing6.cc
[rt7]:             src/examples/ray-tracing7.cc
[rt8]:             src/examples/ray-tracing8.cc
[rt9]:             src/examples/ray-tracing9.cc
[rt10]:            src/examples/ray-tracing10.cc
[rt11]:            src/examples/ray-tracing11.cc
[rtfinal]:         src/examples/ray-tracingfinal.cc
[rt12]:            src/examples/ray-tracing12.cc
[textbook]:        https://raytracing.github.io/books/RayTracingInOneWeekend.html
[textbook2]:       https://raytracing.github.io/books/RayTracingTheNextWeek.html
[debugexampleBVH]:    out/rt11-dbgcolour-bvh.jpg
[debugexamplelinear]: out/rt11-dbgcolour-linear.jpg

