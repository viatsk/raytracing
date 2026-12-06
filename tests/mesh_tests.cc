#include "shapes/mesh.h"
#include "shapes/triangle.h"
#include <gtest/gtest.h>

// The simplest mesh is a triangle
TEST(MeshTest, BasicTriangleMesh){
  point3 vertex1 = point3(0, 0, 0);
  point3 vertex2 = point3(1, 0, 0);
  point3 vertex3 =  point3(0, 0, 3);

  std::vector<point3> points = {vertex1, vertex2, vertex3};
  // Temporary: Compute normal
  vec3 u = vertex2 - vertex1;
  vec3 v = vertex3 - vertex1;
  vec3 normal = unit_vector(cross(u, v));

  // Make a mesh
  mesh m = mesh(1, std::vector{0, 1, 2}, {vertex1, vertex2, vertex3}, {normal});
  triangle t(m, 0);

  // Assert that the triangle has the correct Bounds3
  ASSERT_EQ(t.bounding_box(), bounds3(vertex1, vertex2 + vertex3));
}


