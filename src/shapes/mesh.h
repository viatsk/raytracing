#ifndef MESH_H
#define MESH_H

#include "tracer/vec3.h"

#include <vector>
#include <tuple>

using vertex_triplet = std::tuple<const point3&, const point3&, const point3&>;

// A mesh has vertices, edges, and faces.
class mesh {
 public:
  // TODO: What's up with VertexMap????
  mesh(int num_triangles, std::vector<int> vertex_map, std::vector<point3> vertices, std::vector<vec3> normals)
  : num_vertices_(vertices.size()),
  num_triangles_(num_triangles),
  vertex_map_(std::move(vertex_map)),
  vertices_(std::move(vertices)),
  normals_(std::move(normals)) {
    // TODO: Assert size of normals is equal to the number of triangles.
  }

  vertex_triplet get_triangle(int triangle_index) {
    return {vertices_[triangle_index], vertices_[triangle_index+1], vertices_[triangle_index+2]};
  }

  const vec3& get_normal(int triangle_index) {
    return normals_[triangle_index];
  }

 private:
  int num_triangles_;
  int num_vertices_;

  // For the ith triangle, it's three vertex positions are 
  // vertices_[vertex_map_[3*i]] to vertices_[vertex_map_[3*i+2]]
  std::vector<point3> vertices_;
  std::vector<int> vertex_map_;
  std::vector<vec3> normals_;

};

#endif

