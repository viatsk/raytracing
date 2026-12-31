#ifndef SQUARE_MATRIX_H
#define SQUARE_MATRIX_H

template <int N>
inline void init(float m[N][N], int i, int j) {}

template <int N, typename... Args>
inline void init(float m[N][N], int i, int j, float v, Args... args) {
  m[i][j] = v;
  if (++j == N) {
    ++i;
    j = 0;
  }
  init<N>(m, i, j, args...);
}

template <int N>
class square_matrix {
 public:
  // Constructors
  // Default constructor is the identity matrix
  square_matrix() {
    generate_matrix([](int i, int j) { return i == j ? 1 : 0 ; });
  }

  template <typename... Args>
  square_matrix(float v, Args... args) {
    static_assert(1 + sizeof...(Args) == N * N,
                  "Incorrect number of values provided to square_matrix constructor");
    init<N>(m, 0, 0, v, args...);
  }

  square_matrix(const float (&mat)[N][N]) {
    generate_matrix([&mat](int i, int j) { return mat[i][j];});
  }

  const float* operator[](int i) const { return m[i]; }

 private:
  constexpr void generate_matrix(auto f) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m[i][j] = f(i, j);
  }

  float m[N][N];
};

#endif
