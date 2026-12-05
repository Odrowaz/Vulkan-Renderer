#pragma once
#include <glm/glm.hpp>

class Mesh;
class Material;

struct RenderItem {
  Mesh *MeshPtr;
  Material *MaterialPtr;
  glm::mat4 Model;
};

struct RenderView {
  glm::mat4 View;
  glm::mat4 Proj;
  glm::vec3 Position;
};
