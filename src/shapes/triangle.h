#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <optional>

#include "shapes/mesh.h"
#include "tracer/bounds3.h"
#include "tracer/hit_record.h"

constexpr float epsilon = 0; // std::numeric_limits<float>::epsilon();

// TODO: Remove inline (clean up #includes)
inline vec3 normal_san_tri(const ray& r, const vec3& outward_normal) {
    return (dot(r.direction(), outward_normal) < 0) ? outward_normal : -outward_normal;
}


class triangle {
 public:
  triangle(mesh &triangle_mesh, int triangle_index) : triangle_mesh_(&triangle_mesh), triangle_index_(triangle_index) {}
  std::optional<hit_record> hit(const ray& r, double closest_so_far) const {
    const auto& [p0, p1, p2] = triangle_mesh_->get_triangle(triangle_index_);
    point3 origin = r.origin();
    vec3 d = r.direction();

    vec3 edge1 = p1 - p0;
    vec3 edge2 = p2 - p0;
    const vec3 normal = unit_vector(cross(edge1, edge2));
    // TODO: Add backface culling (depends on consistent triangle winding order)
    // if (dot(normal, d) > 0) {
    //   return {};
    // }

    vec3 ray_cross_e2 = cross(d, edge2);
    float det = dot(edge1, ray_cross_e2);
    if (abs(det) < epsilon) {
      return {}; // ray is parallel to triangle
    }

    float inv_det = 1.0 / det;
    vec3 s = origin - p0;
    float u = inv_det * dot(s, ray_cross_e2);
    if (u < -epsilon || ((u - 1) > epsilon)) {
      return {}; // Ray passes outside edge2 bounds.
    }
    vec3 s_cross_e1 = cross(s, edge1);
    float v = inv_det * dot(d, s_cross_e1);
    if ((v < -epsilon) || (u + v - 1 > epsilon)){
      return {}; // Ray passes outside edge1's bounds
    }
    float t = inv_det * dot(edge2, s_cross_e1);
    if (t <= epsilon || t > closest_so_far) {
      return {};
    }

    hit_record hit;
    hit.p = r.at(t);
    hit.t = t;
    hit.normal = normal_san_tri(r, normal);
    hit.inner_face = (hit.normal != normal) ? true : false;
    auto [atten, scatter] = triangle_mesh_->get_mat(triangle_index_).scatter(r, hit);
    hit.attenuation = atten;
    hit.scattered = scatter;
    hit.num_hit_tests = 1;
    return hit;
  }

  bounds3 bounding_box() const {
    const auto& [p0, p1, p2] = triangle_mesh_->get_triangle(triangle_index_);
    return box_union(bounds3(p0, p1), p2);
  }

 private:
  mesh* triangle_mesh_;
  int triangle_index_;
};

#endif

