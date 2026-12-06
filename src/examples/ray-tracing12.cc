#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/world.h"

int main() {

  world world;
  // world.add(cylinder(0.3, 0, 1));
  // world.make_bvh();
  // world.render_aabbs(true);
  // camera cam(/*camera_centre_=*/point3(1,3,-2), /*vfov_=*/45);
  //point3 vertex1 = point3(-1.5, -1.5, -1);
  //point3 vertex2 = point3(1.5, 0, -1);
  //point3 vertex3 =  point3(0, 1.5, -1);
  point3 vertex1 = point3(-1, -1, -1);
  point3 vertex2 = point3(1, -1, -1);
  point3 vertex3 =  point3(-1, 1, -1);
  std::vector<point3> points = {vertex1, vertex2, vertex3};
  // Temporary: Compute normal
  vec3 u = vertex2 - vertex1;
  vec3 v = vertex3 - vertex1;
  vec3 normal = unit_vector(cross(u, v));

  // Make a mesh
  mesh m = mesh(1, std::vector{0, 1, 2}, {vertex1, vertex2, vertex3}, {normal});
  world.add(triangle(m, 0));
  world.make_bvh();
  world.render_aabbs(true);
  // Query the 0th triangle
  // triangle t(m, 0);
  camera cam(/*camera_centre_=*/point3(2,4,3), /*vfov_=*/90);
  cam.set_max_depth(1);
  cam.set_colour_mode(ColourMode::NormalsOnly);
  cam.render(world);

  return 0;
}
