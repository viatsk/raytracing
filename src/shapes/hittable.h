#ifndef HITTABLE_H
#define HITTABLE_H

#include "shapes/sphere.h"
#include "shapes/cylinder.h"
#include "shapes/triangle.h"

template<typename T>
concept HasHittableInterface = requires(const T t) {
    { t.hit(std::declval<const ray&>(), std::declval<double>()) } -> std::same_as<std::optional<hit_record>>;
    { t.bounding_box() } -> std::same_as<bounds3>;
};

// Enforce that hittable variant have hit implemented
// TODO: Updating project to C++23 would allow the use
// of *this directly.
template<HasHittableInterface... Ts>
struct hittable_varient : std::variant<Ts...> {
  using std::variant<Ts...>::variant;
  using std::variant<Ts...>::operator=;
    
  // Helper functions that visit each interface
  std::optional<hit_record> hit(const ray& r, double closest) const {
    return std::visit(
      [r, closest] (const auto& obj) { 
        return obj.hit(r, closest); 
    }, static_cast<const std::variant<Ts...>&>(*this));
  }

  bounds3 bounding_box() const {
    return std::visit([](const auto& obj) { return obj.bounding_box(); }, static_cast<const std::variant<Ts...>&>(*this));
  }
};

// Add other primatives here
using hittable = hittable_varient<sphere, cylinder, triangle>;


#endif
