#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/world.h"

#include "tracer/obj_loader.h"

int main() {
  world world;
  obj_loader loader;
  std::optional<mesh> m = loader.mesh_from_file("obj/horse2.obj");
  if (m.has_value()) {
    std::cerr << "mesh num triangles " << m.value().num_triangles() << "\n";
    for (int i = 0; i  < m.value().num_triangles(); i++) {
      triangle tri = triangle(m.value(), i);
      world.add(triangle(m.value(), i));
    }
  }
  world.make_bvh();
  // world.render_aabbs(true);

  // For humaoid tri: 
  // camera cam(/*camera_centre_=*/point3(20, 0, 5), /*vfov_=*/90);
  camera cam(/*camera_centre_=*/point3(0, 0, 35), /*vfov_=*/30);
  cam.set_max_depth(1);
  cam.set_colour_mode(ColourMode::NormalsOnly);
  cam.render(world);

  return 0;
}
