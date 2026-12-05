#pragma once
#include "RenderTypes.h"
#include <vector>

struct GLFWwindow;

class Renderer {
public:
  Renderer(GLFWwindow *InWindow);
  ~Renderer();
  void OnResize(int w, int h);
  void SetVSync(bool);
  void Render(const std::vector<RenderItem> &Items, const RenderView &View);
  void WaitIdle();
};