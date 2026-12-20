#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/world.h"

#include "tracer/obj_loader.h"

int main() {
  world world;
    // ground 
  world.add(sphere(point3(0,-1000,-1), 1000, lambertian(light_green)));

  obj_loader loader;
  std::optional<mesh> m = loader.mesh_from_file("obj/horse2.obj");
  if (m.has_value()) {
    std::cerr << "mesh num triangles " << m.value().num_triangles() << "\n";
    for (int i = 0; i  < m.value().num_triangles(); i++) {
      triangle tri = triangle(m.value(), i);
      world.add(triangle(m.value(), i));
    }
  }

  // Add a glass and a metal sphere adjacent to the horse
  world.add(sphere(point3(4, 1, 0), 1.0, metallic(colour(0.7, 0.6, 0.5), 0.0)));
  world.add(sphere(point3(4, 1, 4), 1.0, dielectric(1.5)));
  world.add(sphere(point3(4, 1, 4), 0.9, dielectric(1.0/1.5)));

  world.make_bvh();

  camera cam(/*camera_centre_=*/point3(13, 2, 4), /*vfov_=*/45);
  // horse 3: camera cam(/*camera_centre_=*/point3(0.4, 0.4, 0.2), /*vfov_=*/20, 16.0 / 9.0, 3840);
  cam.set_max_depth(7);
  cam.set_samples_per_pixel(50);
  cam.render(world);

  return 0;
}
