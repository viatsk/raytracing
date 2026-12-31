#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/world.h"

#include "tracer/obj_loader.h"

// TODO: Remove
#include "tracer/square_matrix.h"

int main() {
  world world;
    // ground 
  world.add(sphere(point3(0,-1000,-1), 1000, lambertian(check(0.3, light_green, white))));

  obj_loader loader;
  std::optional<mesh> m = loader.mesh_from_file("obj/horse2.obj");
  if (m.has_value()) {
    // First horse
    for (int i = 0; i  < m.value().num_triangles(); i++) {
      triangle tri = triangle(m.value(), i);
      world.add(triangle(m.value(), i));
    }
    // Second horse: TODO Transform here!
    for (int i = 0; i  < m.value().num_triangles(); i++) {
      triangle tri = triangle(m.value(), i);
      world.add(triangle(m.value(), i));
    }
  }


  world.make_bvh();

  camera cam(/*camera_centre_=*/point3(13, 2, 4), /*vfov_=*/45, 16.0 / 9.0,  800);
  cam.set_max_depth(10);
  cam.set_samples_per_pixel(1); // 5 is a pretty good value
  cam.render(world);

  return 0;
}
