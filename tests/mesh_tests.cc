#include "shapes/mesh.h"
#include "shapes/triangle.h"
#include "tracer/obj_loader.h"
#include <gtest/gtest.h>

FILE* make_tmp_file(const std::string& content) {
  FILE* f = std::tmpfile();
  std::fwrite(content.data(), 1, content.size(), f);
  std::rewind(f);
  return f;
}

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

// TODO: Split out ObjLoaderTests
TEST(MeshTest, ObjLoaderTriangle){
  obj_loader loader;
  auto maybe_mesh = loader.mesh_from_file("obj/triangle.obj");
  ASSERT_TRUE(maybe_mesh.has_value());

  mesh m = maybe_mesh.value();
  ASSERT_EQ(m.num_triangles(), 1);
  ASSERT_EQ(m.get_triangle(0),  std::make_tuple(point3{0, 0, 0}, point3{1, 0, 0}, point3{0, 1, 0}));
}

// Tests that faces are broken down into triangles correctly
TEST(MeshTest, ObjLoaderQuad) {
  obj_loader loader;
  const std::string cube_data = R"(
    v 0.0 0.0 0.0
    v 1.0 0.0 0.0
    v 1.0 1.0 0.0
    v 0.0 1.0 0.0

    f 1 4 3 2
  )";
  FILE* tmpf = make_tmp_file(cube_data);
  mesh m = loader.mesh_from_file_ptr(tmpf);
  ASSERT_EQ(m.num_triangles(), 2);
  // First triangle should be 1, 4, 3
  ASSERT_EQ(m.get_triangle(0), std::make_tuple(point3{0, 0, 0}, point3{0, 1, 0}, point3{1, 1, 0}));
  // Second triangle should be 1, 3, 2
  ASSERT_EQ(m.get_triangle(1), std::make_tuple(point3{0, 0, 0}, point3{1, 1, 0}, point3{1, 0, 0}));
}

// TODO: Expand these tests
TEST(MeshTest, QuadWithTexturesAndNormals) {
  obj_loader loader;
  auto m = loader.mesh_from_file("obj/pentagon.obj");
  ASSERT_EQ(m.value().num_triangles(), 16);
}

TEST(MeshTest, ComplexFile) {
  obj_loader loader;
  auto m = loader.mesh_from_file("obj/horse2.obj");
  ASSERT_TRUE(m.has_value());
  ASSERT_EQ(m.value().num_triangles(), 988);
}

// TODO: Make this kind of thing work!
// TEST(MeshTest, ManyObjPerFile) {
//   obj_loader loader;
//   auto m = loader.mesh_from_file("obj/many_animals.obj");
//   ASSERT_TRUE(m.has_value());
//   ASSERT_EQ(m.value().num_triangles(), 988);
// }

TEST(MeshTest, TextureTest) {
  obj_loader loader;
  std::unordered_map<std::string, texture> texts = loader.textures_from_file("obj/horse2.mtl");

  ASSERT_EQ(texts.size(), 3);
  for (const auto& mat_name : {"Black", "Fell", "PferdBrown"}) {
    auto it = texts.find(mat_name);
    ASSERT_NE(it, texts.end()) << "Missing material: " << mat_name;
  }
}


// Complex formats




