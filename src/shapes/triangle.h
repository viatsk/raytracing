#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <optional>

#include "shapes/mesh.h"
#include "tracer/bounds3.h"
#include "tracer/hit_record.h"

constexpr float epsilon = 0.0;

class triangle {
 public:
  triangle(mesh &triangle_mesh, int triangle_index) : triangle_mesh_(&triangle_mesh), triangle_index_(triangle_index) {}
  std::optional<hit_record> hit(const ray& r, double closest_so_far) const {
    const auto& [p0, p1, p2] = triangle_mesh_->get_triangle(triangle_index_);
    point3 origin = r.origin();
    vec3 d = r.direction();

    vec3 edge1 = p1 - p0;
    vec3 edge2 = p2 - p0;
    const vec3 normal = cross(edge1, edge2);
    // TODO: Add backface culling
    // if (dot(normal, d) > 0) {
    //   return {};
    // }

    vec3 ray_cross_e2 = cross(d, edge2);
    float det = dot(edge1, ray_cross_e2);
    if (abs(det) < epsilon) {
      // std::cerr << "e2\n";
      return {}; // ray is parallel to triangle
    }

    float inv_det = 1.0 / det;
    vec3 s = origin - p0;
    float u = inv_det * dot(s, ray_cross_e2);
    if (u < -epsilon || ((u - 1) > epsilon)) {
      // std::cerr << "e3\n";
      return {}; // Ray passes outside edge2 bounds.
    }
    vec3 s_cross_e1 = cross(s, edge1);
    float v = inv_det * dot(d, s_cross_e1);
    if ((v < -epsilon) || (u + v - 1 > epsilon)){
      // std::cerr << "e4\n";
      return {}; // Ray passes outside edge1's bounds
    }
    float t = inv_det * dot(edge2, s_cross_e1);
    if (/*t <= epsilon ||*/ t > closest_so_far) {
    //   std::cerr << "e5\n";
      return {};
    }

    hit_record hit;
    hit.p = r.at(t);
    hit.t = t;
    // TODO: normal is def wrong :/
    hit.normal = unit_vector(normal);
    // hit.normal = triangle_mesh_->get_normal(triangle_index_);
    hit.attenuation = green; // default colour
    hit.scattered = ray(r.at(t), r.direction()); // needs material interface
    hit.num_hit_tests = 1;
    // std::cerr << "returning HIT \n";
    return hit;

  }
  
  
  std::optional<hit_record> hit_debg(const ray& r, double closest_so_far) const {
    const auto& [p0, p1, p2] = triangle_mesh_->get_triangle(triangle_index_);
    // To simplify the calculation, we want to translate the triangle coordinates
    // into ray-coordinate space (ie, to )

    // TODO!

    // Define a series of edge vectors
    float e0 = p1.x() * p2.y() - p1.y() * p2.x();
    float e1 = p2.x() * p0.y() - p2.y() * p0.x();
    float e2 = p0.x() * p1.y() - p0.y() * p1.x();

    // If the signes of the edge functions differ, then the point (0, 0)
    // is not on the same side of all three edges and therefore is outside the triangle.
    if ((e0 < 0 || e1 < 0 || e2 < 0) && (e0 > 0 || e1 > 0 || e2 > 0)) {
      return {};
    }
    // If the ray is approaching edge-on, then there is no intersection.
    float determinant = e0 + e1 + e2;
    if (determinant == 0) {
      return {};
    }
    float Sz = 1 / r.direction().z();
    float tscaled = e0 * p0.z() + e1 * p1.z() + e2 * p2.z();
    // if (determinant < 0 && tscaled >=0) {
    //   return {};
    // }
    // if (determinant > 0 && tscaled <0) {
    //   return {};
    // }

    // Okay, attempt to compute barycentric coordinates and intersection pt.
    float inverted_determinant = 1.0 / determinant;
    float b0 = e0 * inverted_determinant;
    float b1 = e1 * inverted_determinant;
    float b2 = e2 * inverted_determinant;
    auto p_hit = b0 * p0 + b1 * p1 + b2 * p2;
    hit_record hit;
    hit.p = p_hit;
    hit.t = inverted_determinant * tscaled;
    // TODO: normal is def wrong :/
    // hit.normal = triangle_mesh_->get_normal(triangle_index_);
    hit.attenuation = green; // default colour
    // hit.scattered = ray(p_hit, r.direction()); // needs material interface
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

