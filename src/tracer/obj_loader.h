#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include "shapes/mesh.h"
#include <cstring>
#include <stdio.h>

// Helper function checks mesh-relative indicies and corrects for
// obj format starting it's vertex count at 1.
auto to_zero_based = [](int idx, size_t count) -> int {
    return (idx < 0) ? (static_cast<int>(count) + idx) : (idx-1);
};

class obj_loader {
 public:
  obj_loader() {}

  std::optional<mesh> mesh_from_file(const std::string& filename) {
    FILE* file_ptr = fopen(filename.c_str(), "r");
    if (!file_ptr) {
      std::cerr << "Error opening " << filename << "\n";
      return {};
    }
    return mesh_from_file_ptr(file_ptr);
  }

  // TODO: Make faster with fread + std::from_chars
  mesh mesh_from_file_ptr(FILE* file_ptr) {
    int num_vertices = 0;

    char line[1024];
    // First pass counts the number of each kind of vertex info
    // so that we only allocate the size of the vectors once.
    while(fgets(line, sizeof(line), file_ptr)) {
      const char* p = line;
      while (*p == ' ' || *p == '\t') {
        ++p;
      }
      if (strncmp(p, "v", 1) == 0) {
        num_vertices++;
      }
      // TODO: Also count vertex normals and vertex textures.
    }

    std::vector<point3> verticies;
    verticies.reserve(num_vertices);
    std::vector<int_triplet> triangles;

    rewind(file_ptr);

    // Second pass populates the vertex and triangle sets.
    while(fgets(line, sizeof(line), file_ptr)) {
      const char* strp = line;
      while (*strp == ' ' || *strp == '\t') {
        ++strp;
      }
      if (strncmp(strp, "v", 1) == 0) {
        double x, y, z;
        sscanf(strp, "v %lf %lf %lf", &x, &y, &z);
        verticies.emplace_back(x, y, z);
        // std::cerr << "adding vertices " << x << " " << y << " " << z << "\n";
      }
      if (strncmp(strp, "f", 1) == 0) {
        const char* p = strp + 2; // Start right after "f"
        char vertex_string[64];
        int chars_read = 0;

        int first_vertex, previous_vertex;
        int vert_count = 0;
        // A vertex is a set of values of arbitrary detail
        while (sscanf(p, " %63s%n", vertex_string, &chars_read) == 1) {
          int v = 0; int vt = 0; int vn = 0;
          int current_vertex;

          if (sscanf(vertex_string, "%d/%d/%d", &v, &vt, &vn) == 3) {
            current_vertex = to_zero_based(v, num_vertices);
          } else if (sscanf(vertex_string, "%d//%d", &v, &vn) == 2) {
            current_vertex = to_zero_based(v, num_vertices);
          } else if (sscanf(vertex_string, "%d/%d", &v, &vt) == 2) {
            current_vertex = to_zero_based(v, num_vertices);
          } else if (sscanf(vertex_string, "%d", &v) == 1) {
            current_vertex = to_zero_based(v, num_vertices);
          }

          // Fan algorithm preserves winding order
          if (vert_count == 0) {
            first_vertex = current_vertex;
          } else if (vert_count == 1) {
            previous_vertex = current_vertex;
          } else {
            triangles.emplace_back(first_vertex, previous_vertex, current_vertex);
            // std::cerr << "adding triplet " << first_vertex << " " << previous_vertex << " " << current_vertex << "\n";
            previous_vertex = current_vertex;
          } 

          vert_count++;
          p += chars_read;
        }  
      }
    }

    fclose(file_ptr);
    return mesh(verticies, triangles);
  }

};

#endif
