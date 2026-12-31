#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/obj_loader.h"
#include "tracer/transform.h"
#include "tracer/world.h"

int main() {
  world world;
    // ground 
  world.add(sphere(point3(0,-1000,-1), 1000, lambertian(check(0.3, light_green, white))));

  obj_loader loader;
  // TODO: Rather than load the mesh 4 times, have some sort
  // of solution closer to GPU instancing where I can transform
  // without duplication.
  std::optional<mesh> m = loader.mesh_from_file("obj/horse2.obj");
  std::optional<mesh> m2 = loader.mesh_from_file("obj/horse2.obj");
  std::optional<mesh> m3 = loader.mesh_from_file("obj/horse2.obj");
  std::optional<mesh> m4 = loader.mesh_from_file("obj/horse2.obj");
  if (m.has_value()) {
    // First horse
    for (int i = 0; i  < m.value().num_triangles(); i++) {
      triangle tri = triangle(m.value(), i);
      world.add(triangle(m.value(), i));
    }
    m2.value().add_transform(translate(vec3{3.0, 0.0, 3.0}));
    for (int i = 0; i  < m2.value().num_triangles(); i++) {
      triangle tri = triangle(m2.value(), i);
      world.add(triangle(m2.value(), i));
    }
    m3.value().add_transform(scale(0.5, 0.5, 0.5));
    m3.value().add_transform(translate(vec3{0, 0, -2}));
    for (int i = 0; i  < m3.value().num_triangles(); i++) {
      triangle tri = triangle(m3.value(), i);
      world.add(triangle(m3.value(), i));
    }
    m4.value().add_transform(scale(3.0, 2.0, 1.0));
    m4.value().add_transform(translate(vec3{2, 0, -6}));
    for (int i = 0; i  < m4.value().num_triangles(); i++) {
      triangle tri = triangle(m4.value(), i);
      world.add(triangle(m4.value(), i));
    }
  }


  world.make_bvh();

  camera cam(/*camera_centre_=*/point3(13, 2, 4), /*vfov_=*/75, 16.0 / 9.0,  800);
  cam.set_max_depth(25);
  cam.set_samples_per_pixel(5); // 5 is a pretty good value
  cam.render(world);

  return 0;
}
