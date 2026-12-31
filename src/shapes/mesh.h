#ifndef MESH_H
#define MESH_H

#include "tracer/material.h"
#include "tracer/transform.h"
#include "tracer/vec3.h"

#include <cassert>
#include <tuple>
#include <unordered_map>
#include <vector>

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
  triangles_(std::move(triangles)) {}


  mesh(std::vector<point3> vertices, std::vector<int_triplet> triangles, std::vector<std::string> textures, std::unordered_map<std::string, texture> all_textures)
  : num_vertices_(vertices.size()),
  num_triangles_(triangles.size()),
  vertices_(std::move(vertices)),
  triangles_(std::move(triangles)),
  textures_(std::move(textures)),
  all_textures_(std::move(all_textures)) { // TODO: Have a logical default
    // TODO: Add vertex normals
    assert(textures.size() == triangles.size());
  }

  // TODO: Condense triangle-index representation. 
  // vertex_triplet get_triangle(int triangle_index) {
  //   return {vertices_[triangle_index], vertices_[triangle_index+1], vertices_[triangle_index+2]};
  // }
  vertex_triplet get_triangle(int triangle_index) {
    const auto& [ix, iy, iz] = triangles_[triangle_index];
    return {vertices_[ix], vertices_[iy], vertices_[iz]};
  }

  // TODO: This function could be nicer
  material get_mat(int triangle_index) {
    if (textures_.size() == 0 ) {
      return lambertian((colour(green)));
    }
    auto key = textures_[triangle_index];
    auto it = all_textures_.find(key);
    if (it == all_textures_.end()) {
      return lambertian((colour(green)));
    }
    return lambertian(it->second);
  }

  int num_triangles() {
    return num_triangles_;
  }

  // TODO: Make this functional
  void add_transform(const transform &transform) {
    for (point3 &point : vertices_) {
      point = transform(point);
    }
  }

 private:
  int num_triangles_;
  int num_vertices_;
  std::vector<point3> vertices_;
  std::vector<int_triplet> triangles_;
  std::vector<std::string> textures_;
  std::unordered_map<std::string, texture> all_textures_;
};

#endif

