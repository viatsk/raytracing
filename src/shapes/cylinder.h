
#ifndef CYLINDER_H
#define CYLINDER_H

#include <optional>

#include "tracer/bounds3.h"

// All cylinders are currently z-axis-aligned
// In order to make this usable I'd need to introduce coordinate
// transformations and 
class cylinder {
 public:
  cylinder(float radius, float zmin, float zmax) : radius_(radius), zmin_(zmin), zmax_(zmax) {}
  std::optional<hit_record> hit(const ray& r, double closest_so_far) const {
    point3 origin = r.origin();
    vec3 d = r.direction();

    float a = (d.x() * d.x()) + (d.y() * d.y());
    float b = 2 * (d.x() * origin.x() + d.y() * origin.y());
    float c = (origin.x() * origin.x()) + (origin.y() * origin.y()) - (radius_ * radius_);

    float f = b / (2 * a);
    float vx = origin.x() - f * d.x();
    float vy = origin.y() - f * d.y();
    float length = std::sqrt(vx * vx + vy * vy);
    float discrim = 4 * a * ((radius_ + length) * (radius_ - length));
    if (discrim < 0) // No roots
      return {};
    float root_discrim = std::sqrt(discrim);
    float q = (b < 0)? -0.5 * (b - root_discrim) : 0.5 * (b + root_discrim);

    // Roots
    double t_smallest = q / a;
    double t_largest = c / q;
    if (t_smallest > t_largest)
      std::swap(t_smallest, t_largest);

    if (t_smallest > closest_so_far || t_largest <= 0) {
      return {};
    }
    double t_hit = t_smallest;
    if (t_smallest <= 0) {
      t_hit = t_largest;
      if (t_hit > closest_so_far) 
        return {};
    }
    point3 p_hit = r.at(t_hit);
    if (p_hit.z() < zmin_ || p_hit.z() > zmax_) {
      if (t_hit == t_largest)
        return {};
      t_hit = t_largest;
      if (t_hit > closest_so_far) 
        return {};
      p_hit = r.at(t_hit);
      if (p_hit.z() < zmin_ || p_hit.z() > zmax_){
        return {};
      }
    }

    // t = dot((hit_p - point3(0, 0, zmin_)), origin);


    hit_record hit;
    hit.p = p_hit;
    // TODO: normal? 
    hit.t = t_hit;
    hit.normal = (r.at(t_hit)) / radius_;
    hit.attenuation = green; // default colour
    hit.scattered = ray(p_hit, r.direction()); // currently unused
    hit.num_hit_tests = 1;
    return hit;
  }

  bounds3 bounding_box() const {
    return bounds3({-radius_, -radius_, zmin_},
                   {radius_, radius_, zmax_});
  }


 private:
  float radius_;
  float zmin_;
  float zmax_;
  float phi_max_;
};

#endif


