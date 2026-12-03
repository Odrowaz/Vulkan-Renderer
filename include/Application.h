#pragma once

#include "XWindow.h"
class Application {
private:
  XWindow Window;
public:
  Application(int w, int h, const std::string &InTitle);
  ~Application();
  void Run();
  void SetVSync(bool InEnable);
};