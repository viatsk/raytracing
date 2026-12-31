#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "tracer/square_matrix.h"
#include "tracer/vec3.h"

class transform {
 public:
  // Constructors
  transform() = default;
  transform(const square_matrix<4> &m) : matrix_(m) {}
  transform(const float (&mat)[4][4]) : transform(square_matrix<4>(mat)) {}


  // TODO: Implement transforms for all the components of a mesh
  point3 operator()(const point3& p) const {
    float xp = matrix_[0][0] * p.x() + matrix_[0][1] * p.y() + matrix_[0][2] * p.z() + matrix_[0][3];
    float yp = matrix_[1][0] * p.x() + matrix_[1][1] * p.y() + matrix_[1][2] * p.z() + matrix_[1][3];
    float zp = matrix_[2][0] * p.x() + matrix_[2][1] * p.y() + matrix_[2][2] * p.z() + matrix_[2][3];
    float wp = matrix_[3][0] * p.x() + matrix_[3][1] * p.y() + matrix_[3][2] * p.z() + matrix_[3][3];
    if (wp == 1)
        return point3(xp, yp, zp);
    else
        return point3(xp, yp, zp) / wp;
  }
  
  // TODO: Add methods for axis rotation
  // TODO: Add methods for rotation around an arbitrary axis

 private:
  square_matrix<4> matrix_;
};

// TODO: Clean up.
transform translate(vec3 delta) {
  // square_matrix inverse(1, 0, 0, -delta.x.(),
  //                      0, 1, 0, -delta.y.(),
  //                      0, 0, 1, -delta.z.(),
  //                      0, 0, 0, 1);
  square_matrix<4> thingy(1, 0, 0, delta.x(),
                       0, 1, 0, delta.y(),
                       0, 0, 1, delta.z(),
                       0, 0, 0, 1);
  return transform(thingy);
  // return transform({{1, 0, 0, delta.x()},
  //                   {0, 1, 0, delta.y()},
  //                   {0, 0, 1, delta.z()},
  //                   {0, 0, 0, 1}});
}

  transform scale(float x, float y, float z){
    return transform({{x, 0, 0, 0},
                     {0, y, 0, 0},
                     {0, 0, z, 0},
                     {0, 0, 0, 1}});
  }

#endif






