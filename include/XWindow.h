#pragma once

#include <GLFW/glfw3.h>
#include <functional>
#include <string>
#include <glm/glm.hpp>

class XWindow
{
public:
    XWindow(int InWidth, int InHeight, const std::string& InTitle);
    ~XWindow();
    XWindow(const XWindow&) = delete;
    XWindow& operator=(const XWindow&) = delete;
    void UpdateTime();
    void PollEvents();
    void WaitEvents();
    void WaitEvents(float time);
    bool IsOpened() const;
    bool IsMinimized() const;
    void SetTitle(const std::string& InTitle);
    float GetDeltaTime() const;
    int GetWidth() const;
    int GetHeight() const;
    GLFWwindow* GetWindowHandle() const {
        return RawWindow;
    }
    float GetAspectRatio() const;
    void SetResizeCallback(std::function<void(int, int)> cb);
    void SetCursorMode(int Mode) { glfwSetInputMode(RawWindow, GLFW_CURSOR, Mode); }
    glm::vec2 Mouse() const {
        double x, y;
        glfwGetCursorPos(RawWindow, &x, &y);
        return glm::vec2(static_cast<float>(x), static_cast<float>(y));
    }

    bool IsKeyDown(int Key) const { return glfwGetKey(RawWindow, Key) == GLFW_PRESS; }
private:
    void OnWindowResize(int w, int h);
    std::function<void(int, int)> ResizeCallback;
    int Width;
    int Height;
    std::string Title;
    GLFWwindow* RawWindow;
    float DeltaTime;
    double LastTime;
};