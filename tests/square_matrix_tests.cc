#include "tracer/square_matrix.h"
#include <gtest/gtest.h>


TEST(SquareMatrixTest, RandomIntDefaultConstructor) {
  const int matrix_size = 67;
  square_matrix identity = square_matrix<matrix_size>();

  for (int i = 0; i < matrix_size; i++) {
    for (int j = 0; j < matrix_size; j++) {
      if (i == j)
        ASSERT_EQ(identity[i][j], 1);
      else
        ASSERT_EQ(identity[i][j], 0);
    }
  }
}

TEST(SquareMatrixTest, VariablePacking) {
  square_matrix numbers = square_matrix<3>(1, 2, 3, 4, 5, 6, 7, 8, 9);
  ASSERT_EQ(numbers[1][2], 6);
}

TEST(SquareMatrixTest, FromArrayMatrix){
  constexpr float m[2][2] = {{5, 7}, {13, 21}};
  square_matrix matrix = square_matrix<2>(m);

  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      ASSERT_EQ(matrix[i][j], m[i][j]);
    }
  }
}


