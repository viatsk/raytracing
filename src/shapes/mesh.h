#ifndef MESH_H
#define MESH_H

#include "tracer/material.h"
#include "tracer/vec3.h"

#include <vector>
#include <tuple>

using vertex_triplet = std::tuple<const point3&, const point3&, const point3&>;
using int_triplet = std::tuple<int, int, int>;
inline std::ostream& operator<<(std::ostream& out, const vertex_triplet& idx) {
  const auto& [ix, iy, iz] = idx;
  return out << "{" << ix << ' ' << iy << ' ' << iz << "}";
}

// A mesh has vertices, edges, and faces.
class mesh {
 public:
  mesh(std::vector<point3> vertices, std::vector<int_triplet> triangles)
  : num_vertices_(vertices.size()),
  num_triangles_(triangles.size()),
  vertices_(std::move(vertices)),
  triangles_(std::move(triangles)),
  mat_(lambertian(green)) { // TODO: Have a logical default
    // TODO: Add vertex normals
  }

  // TODO: Condense triangle-index representation. 
  // vertex_triplet get_triangle(int triangle_index) {
  //   return {vertices_[triangle_index], vertices_[triangle_index+1], vertices_[triangle_index+2]};
  // }
  vertex_triplet get_triangle(int triangle_index) {
    const auto& [ix, iy, iz] = triangles_[triangle_index];
    return {vertices_[ix], vertices_[iy], vertices_[iz]};
  }

  material get_mat() {
    return mat_;
  }

  int num_triangles() {
    return num_triangles_;
  }

 private:
  int num_triangles_;
  int num_vertices_;
  std::vector<point3> vertices_;
  std::vector<int_triplet> triangles_;
  material mat_;
};

#endif

