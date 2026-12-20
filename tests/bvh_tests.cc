#include "tracer/bvh.h"
#include <gtest/gtest.h>

#include<memory>

// Trivial case: Four flush spheres
TEST(BVHTest, BasicFourSpheres){
  sphere sphere0 = sphere(point3(-1, 0, 0), 0.5);
  sphere sphere1 = sphere(point3(0, 0, 0), 0.5);
  sphere sphere2 = sphere(point3(1, 0, 0), 0.5);
  sphere sphere3 = sphere(point3(2, 0, 0), 0.5);

  std::vector<hittable> spheres = {sphere0, sphere1, sphere2, sphere3};
  auto bound_volume_hierarchy = std::make_unique<bvh>(spheres);
  bound_volume_hierarchy->validate();
}

TEST(BVHTest, ThreeDimentionsTest){
  sphere sphere0 = sphere(point3(-1, 7, -6), 0.5);
  sphere sphere1 = sphere(point3(0, -5, 3), 0.5);
  sphere sphere2 = sphere(point3(1, 13, -12), 0.5);

  std::vector<hittable> spheres = {sphere0, sphere1, sphere2};
  auto bound_volume_hierarchy = std::make_unique<bvh>(spheres);
  bound_volume_hierarchy->validate();
}

// 900 randomly-distributed spheres produce a valid tree
TEST(BVHTest, SmallRandomSpheres) {
  std::vector<hittable> spheres;
  for (int a = -15; a < 15; a++) {
    for (int b = -15; b < 15; b++) {
      point3 centre(a + 0.9*random_double(), 0.2, b + 0.9*random_double());
      spheres.push_back(sphere(centre, 0.2));
    }
  }
  auto bound_volume_hierarchy = std::make_unique<bvh>(spheres);
  bound_volume_hierarchy->validate();
}

TEST(BVHTest, ConcentricSpheres) {
  std::vector<hittable> spheres;
  point3 centre = point3(1,2, 3);
  spheres.push_back(sphere(centre, 0.6));
  spheres.push_back(sphere(centre, 0.5));

  auto bound_volume_hierarchy = std::make_unique<bvh>(spheres);
  bound_volume_hierarchy->validate();
  // TODO: Check that the left and right boxes
  // contain each respective sphere.
}


TEST(BVHTest, ConcentricBoundsOnTriangles) {
  std::vector<hittable> spheres;
  point3 vertex1 = point3(0, 0, 0);
  point3 vertex2 = point3(1, 0, 0);
  point3 vertex3 =  point3(1, 1, 0);
  point3 vertex4 = point3(0, 1, 0);
  
  // Tile two faces into a squate. Both triangles are defined clockwise.
  mesh m = mesh({vertex1, vertex2, vertex3, vertex4}, {{0, 3, 2}, {0, 2, 1}});
  std::vector<hittable> triangles;
  for (int i = 0; i < m.num_triangles(); i++) {
    triangles.push_back(triangle(m, i));
  }
  auto bound_volume_hierarchy = std::make_unique<bvh>(triangles);
  bound_volume_hierarchy->validate();
  // TODO: Test if I have equivalent right and left bboxes

  // Try to intersect with a ray from (0, 0, 1);
  vec3 ray_origin = point3(0, 0, 1)/*camera_centre*/;
  vec3 ray_direction = point3(0.7, 0.3, 0) - ray_origin;
  ray r(ray_origin, ray_direction);
  std::optional<hit_record> record = bound_volume_hierarchy->hit(r, std::numeric_limits<double>::infinity());
  ASSERT_NE(record, std::nullopt);
}


