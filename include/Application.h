#pragma once

#include "Renderer.h"
#include "XWindow.h"

class Application {
private:
  XWindow MainWindow;
  Renderer MainRenderer;
public:
  Application(int w, int h, const std::string &InTitle);
  void Run();
  void SetVSync(bool InEnable);
};