#ifndef MESH_H
#define MESH_H

#include "tracer/vec3.h"

#include <vector>
#include <tuple>

using vertex_triplet = std::tuple<const point3&, const point3&, const point3&>;
using int_triplet = std::tuple<int, int, int>;
inline std::ostream& operator<<(std::ostream& out, const vertex_triplet& idx) {
    return out << "{" << std::get<0>(idx) << ' ' << std::get<1>(idx) << ' ' << std::get<2>(idx) << "}";
}

// A mesh has vertices, edges, and faces.
class mesh {
 public:
  mesh(std::vector<point3> vertices, std::vector<int_triplet> triangles)
  : num_vertices_(vertices.size()),
  num_triangles_(triangles.size()),
  vertices_(std::move(vertices)),
  triangles_(std::move(triangles)) {
    // TODO: Add vertex normals
  }

  // TODO: Condense triangle-index representation. 
  // vertex_triplet get_triangle(int triangle_index) {
  //   return {vertices_[triangle_index], vertices_[triangle_index+1], vertices_[triangle_index+2]};
  // }
  vertex_triplet get_triangle(int triangle_index) {
    int_triplet idx = triangles_[triangle_index];
    return {vertices_[std::get<0>(idx)], vertices_[std::get<1>(idx)], vertices_[std::get<2>(idx)]};
  }

  int num_triangles() {
    return num_triangles_;
  }

 private:
  int num_triangles_;
  int num_vertices_;
  std::vector<point3> vertices_;
  std::vector<int_triplet> triangles_;

};

#endif

