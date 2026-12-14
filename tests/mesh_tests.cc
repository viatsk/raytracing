#include "shapes/mesh.h"
#include "shapes/triangle.h"
#include "tracer/obj_loader.h"
#include <gtest/gtest.h>

// The simplest mesh is a triangle
TEST(MeshTest, BasicTriangleMesh){
  point3 vertex1 = point3(0, 0, 0);
  point3 vertex2 = point3(1, 0, 0);
  point3 vertex3 =  point3(0, 0, 3);

  // Temporary: Compute normal
  // vec3 u = vertex2 - vertex1;
  // vec3 v = vertex3 - vertex1;
  // vec3 normal = unit_vector(cross(u, v));

  // Make a mesh
  mesh m = mesh({vertex1, vertex2, vertex3}, {{0, 1, 2}});
  ASSERT_EQ(m.num_triangles(), 1);

  // Assert that the triangle has the correct Bounds3
  triangle t(m, 0);
  ASSERT_EQ(t.bounding_box(), bounds3(vertex1, vertex2 + vertex3));

}


TEST(MeshTest, ObjLoaderTriangle){
  obj_loader loader;
  auto maybe_mesh = loader.mesh_from_file("obj/triangle.obj");
  ASSERT_TRUE(maybe_mesh.has_value());

  mesh m = maybe_mesh.value();
  ASSERT_EQ(m.num_triangles(), 1);
  ASSERT_EQ(m.get_triangle(0),  std::make_tuple(point3{0, 0, 0}, point3{1, 0, 0}, point3{0, 1, 0}));
}

TEST(MeshTest, ObjLoaderCube) {
  obj_loader loader;
  auto maybe_mesh = loader.mesh_from_file("obj/cube.obj");
  ASSERT_TRUE(maybe_mesh.has_value());

  mesh m = maybe_mesh.value();
  ASSERT_EQ(m.num_triangles(), 12);
}

// Complex formats




