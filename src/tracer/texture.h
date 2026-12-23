#ifndef TEXTURE_H
#define TEXTURE_H

#include "vec3.h"

#include <concepts>
#include <tuple>
#include <utility>
#include <variant>

template<typename T>
concept HasValueInterface = requires(T t) {
    { t.value(std::declval<const double&>(), std::declval<const double&>(), std::declval<const point3&>()) } -> std::same_as<colour>;
};

class solid {
  public:
    solid(const colour& albedo) : albedo(albedo) {}
    colour value(const double& u, double v, const point3& p) const {
        return albedo;
    }

  private:
    colour albedo;
};

class check {
 public:
  check(double scale, const colour& c1, const colour& c2) : inv_scale_(1.0/scale), even_(c1), odd_(c2) {}

  colour value(const double& u, double v, const point3& p) const {
    auto int_x = int(std::floor(inv_scale_ * p.x()));
    auto int_y = int(std::floor(inv_scale_ * p.y()));
    auto int_z = int(std::floor(inv_scale_ * p.z()));

    return ((int_x + int_y + int_z) % 2) ? odd_ : even_;
  }
 private:
  double inv_scale_;
  colour even_;
  colour odd_;
};

template<HasValueInterface... Ts>
struct texture_variant : std::variant<Ts...> {
  using std::variant<Ts...>::variant;
  using std::variant<Ts...>::operator=;

 colour value(const double& u, const double& v, const point3& p) const {
  return std::visit(
        [u, v, p] (const auto& tex) {
          return tex.value(u, v, p);
        }, static_cast<const std::variant<Ts...>&>(*this));
  }
};

using texture = texture_variant<solid, check>;


#endif