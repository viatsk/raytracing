#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include "shapes/mesh.h"

#include <cstring>
#include <filesystem>
#include <stdio.h>
#include <unordered_map>

struct mesh_info {
  std::string name = "unknown";
  int num_vertices = 0;
};


// Helper function checks mesh-relative indicies and corrects for
// obj format starting it's vertex count at 1.
auto to_zero_based = [](int idx, size_t count) -> int {
    return (idx < 0) ? (static_cast<int>(count) + idx) : (idx-1);
};

class obj_loader {
 public:
  obj_loader() {}

  std::unordered_map<std::string, texture> textures_from_file(const std::string& filename) {
    std::unordered_map<std::string, texture> texture_map;
    FILE* file_ptr = fopen(filename.c_str(), "r");
    if (!file_ptr) {
      std::cerr << "Error opening texture: " << filename << "\n";
      return {};
    }
    char line[512];
    char name_buf[256];
    std::string current_name;
    while (fgets(line, sizeof(line), file_ptr)) {
      char* p = line;
      while (*p == ' ' || *p == '\t') {
          p++;
      }
      if (sscanf(p, "newmtl %255[^\r\n]", name_buf) == 1) {
        current_name = name_buf;
        texture_map.insert_or_assign(current_name, solid(green)); // Debug colour
      }
      else if (!current_name.empty()) {
        float r = 0.0f, g = 0.0f, b = 0.0f;
        if (sscanf(p, "Kd %f %f %f", &r, &g, &b) == 3) {
          texture_map.insert_or_assign(current_name, solid(colour(r, g, b)));
        }
      }
    }

    fclose(file_ptr);
    return texture_map;
  }

  std::optional<mesh> mesh_from_file(const std::string& filename) {
    FILE* file_ptr = fopen(filename.c_str(), "r");
    if (!file_ptr) {
      std::cerr << "Error opening object: " << filename << "\n";
      return {};
    }
    auto obj_path = std::filesystem::path(filename).parent_path();
    return mesh_from_file_ptr(file_ptr, obj_path);
  }

  // TODO: Make faster with fread + std::from_chars
  mesh mesh_from_file_ptr(FILE* file_ptr, const std::filesystem::path& obj_path = "") {
    int num_vertices = 0;

    char line[1024];
    // First pass counts the number of each kind of vertex info
    // so that we only allocate the size of the vectors once.
    // TODO: Count the number of objects and the mtllibs
    std::vector<mesh_info> objects;
    std::unordered_map<std::string, texture> all_textures;
    std::string current_name;
    char namebuff[64];
    while(fgets(line, sizeof(line), file_ptr)) {
      const char* p = line;
      while (*p == ' ' || *p == '\t') {
        ++p;
      }

      if (strncmp(p, "mtllib ", 7) == 0) {
        p += 7; // Skip "mtllib "
        int chars_read = 0;
        while (sscanf(p, "%255s%n", namebuff, &chars_read) == 1) {
          std::filesystem::path mtl_filename = obj_path / namebuff;
          all_textures.merge(textures_from_file(mtl_filename.string()));
          p += chars_read; // Advance pointer to the next filename
        }
      }

      if (sscanf(p, "%*1[og] %63[^\r\n]", namebuff) == 1) {
        // If we have a set current name, add the data to
        // objects vec and reset counts.
        if (!current_name.empty()) {
          objects.push_back({current_name, num_vertices});
          num_vertices = 0;
        }
        current_name = namebuff;
      }

      if (strncmp(p, "v ", 2) == 0) {
        num_vertices++;
      }
      // TODO: Also count vertex normals and vertex textures.
    }

    if (!current_name.empty()) {
      objects.push_back({current_name, num_vertices});
      num_vertices = 0;
    }

    // TODO: Add a special looped version that will
    // parse out every mesh in objects vector.
    // for (const auto& x : objects) {
    //   std::cerr << x.name << " " << x.num_vertices << "\n";
    // }

    std::vector<point3> verticies;
    verticies.reserve(num_vertices);
    std::vector<int_triplet> triangles;
    std::vector<std::string> textures;
    rewind(file_ptr);

    std::string current_texture; // used for faces
    // Second pass populates the vertex and triangle sets.
    while(fgets(line, sizeof(line), file_ptr)) {
      const char* strp = line;
      while (*strp == ' ' || *strp == '\t') {
        ++strp;
      }
      if (strncmp(strp, "v ", 2) == 0) {
        double x, y, z;
        sscanf(strp, "v %lf %lf %lf", &x, &y, &z);
        verticies.emplace_back(x, y, z);
        // std::cerr << "adding vertices " << x << " " << y << " " << z << "\n";
      }
      if (strncmp(strp, "usemtl ", 7) == 0) {
        char texture_name_buf[256];
        sscanf(strp, "usemtl %255[^\r\n]", texture_name_buf);
        current_texture = texture_name_buf;
      }
      if (strncmp(strp, "f ", 2) == 0) {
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
            textures.emplace_back(current_texture);
            // std::cerr << "adding triplet " << first_vertex << " " << previous_vertex << " " << current_vertex << "\n";
            previous_vertex = current_vertex;
          } 

          vert_count++;
          p += chars_read;
        }  
      }
    }

    fclose(file_ptr);
    return mesh(verticies, triangles, textures, all_textures);
  }

};

#endif
