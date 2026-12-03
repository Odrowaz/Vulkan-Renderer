#include "XWindow.h"
#include "Common.h"
#include <functional>
#include <algorithm>

XWindow::XWindow(int InWidth, int InHeight, const std::string &InTitle)
    : Width(InWidth), Height(InHeight), Title(InTitle), DeltaTime(0.f) {
  CHECK_DIE(glfwInit(), "GLFW Initialization");

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // No OpenGL context

  GLFWmonitor *Monitor = NULL; // windowed mode
  RawWindow = glfwCreateWindow(Width, Height, Title.c_str(), Monitor, NULL);
  CHECK_DIE(RawWindow, "GLFW Create Window");

  glfwSetWindowUserPointer(RawWindow, this);

  glfwSetFramebufferSizeCallback(RawWindow, [](GLFWwindow *win, int w, int h) {
    auto *Self = static_cast<XWindow *>(glfwGetWindowUserPointer(win));
    Self->OnWindowResize(w, h);
  });

  SetCursorMode(GLFW_CURSOR_DISABLED); // Hide and capture the cursor
  LastTime = glfwGetTime();
}

XWindow::~XWindow() {
  glfwDestroyWindow(RawWindow);
  glfwTerminate();
}

void XWindow::SetResizeCallback(std::function<void(int, int)> cb) {
  ResizeCallback = std::move(cb);
}

void XWindow::OnWindowResize(int w, int h) {
  Width = w;
  Height = h;
  if (ResizeCallback) {
    ResizeCallback(w, h);
  }
}

void XWindow::UpdateTime() {
  float CurrentTime = glfwGetTime();
  DeltaTime = CurrentTime - LastTime;
  DeltaTime = std::min(DeltaTime, 0.1f);
  LastTime = CurrentTime;
}

bool XWindow::IsOpened() const { return !glfwWindowShouldClose(RawWindow); }

void XWindow::SetTitle(const std::string &InTitle) {
  Title = InTitle;
  glfwSetWindowTitle(RawWindow, Title.c_str());
}

float XWindow::GetDeltaTime() const { return DeltaTime; }

float XWindow::GetAspectRatio() const {
  return static_cast<float>(Width) / static_cast<float>(Height);
}

bool XWindow::IsMinimized() const { return Width == 0 || Height == 0; }
void XWindow::PollEvents() { glfwPollEvents(); }
void XWindow::WaitEvents() { glfwWaitEvents(); }
void XWindow::WaitEvents(float time) { glfwWaitEventsTimeout(time); }

int XWindow::GetWidth() const { return Width; }

int XWindow::GetHeight() const { return Height; }
