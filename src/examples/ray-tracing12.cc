#include "shapes/cylinder.h"
#include "tracer/camera.h"
#include "tracer/world.h"

int main() {

  world world;
  world.add(cylinder(0.3, 0, 1));
  world.make_bvh();
  world.render_aabbs(true);

  camera cam(/*camera_centre_=*/point3(1,3,-2), /*vfov_=*/45);
  cam.render(world);

  return 0;
}
