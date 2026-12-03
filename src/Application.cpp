#include "Application.h"
#include "CameraManager.h"
#include "GameObject.h"
#include "Material.h"
#include "Mesh.h"
#include "Texture.h"
#include "VulkanContext.h"
#include "VulkanPipeline.h"
#include "XWindow.h"
#include <GLFW/glfw3.h>
#include <format>
#include <iostream>

Application::Application(int w, int h, const std::string &InTitle)
    : Window(w, h, InTitle) {
  VulkanContext::GetInstance().Init(Window.GetWindowHandle());
}

Application::~Application() {
  VulkanContext::GetInstance().WaitIdle();
  VulkanContext::GetInstance().Cleanup();
}

void Application::Run() {
  bool bRunInBg = true;
  bool VsyncEnabled = false;

  SetVSync(VsyncEnabled);

  // Model Pipeline
  VulkanPipeline pipeline("resources/shaders/model.vert.spv",
                          "resources/shaders/model.frag.spv", 10);

  // Camera
  CameraManager::AddMainCamera(60.f, Window.GetAspectRatio(), 0.1f, 100.f);
  CameraManager::AddCamera("Secondary", 60.f, Window.GetAspectRatio(), 0.1f,
                           100.f);

  // Textures
  Texture stormtrooperTexture("resources/textures/stormtrooper.png");
  Texture smileTexture("resources/textures/smile.png");

  // Material
  Material stormtrooperMaterial(
      pipeline,
      {stormtrooperTexture.GetImageView(), smileTexture.GetImageView()},
      {VulkanContext::GetInstance().GetTextureSampler(),
       VulkanContext::GetInstance().GetTextureSampler()});

  // Mesh
  Mesh stormtrooperMesh("resources/models/stormtrooper.obj");
  Mesh suzanneMesh("resources/models/suzanne.obj");

  // Logic Object
  GameObject stormtrooper{stormtrooperMesh, stormtrooperMaterial};
  GameObject suzanne{suzanneMesh, stormtrooperMaterial};

  stormtrooper.Position = glm::vec3(-2.f, -1.f, -6.f);
  suzanne.Position = glm::vec3(2.f, 1.f, -6.f);

  bool VbuttonPressed = false;

  Window.SetResizeCallback([&](int w, int h) {
    if (Window.IsMinimized()) {
      return;
    }
    VulkanContext::GetInstance().NotifyFramebufferResized();
    CameraManager::UpdateAspectRatio(Window.GetAspectRatio());
  });

  while (Window.IsOpened()) {
    if (Window.IsMinimized() && !bRunInBg) {
      Window.WaitEvents();
      continue;
    } else if (Window.IsMinimized() && bRunInBg) {
      Window.WaitEvents(0.1);
    } else {
      Window.PollEvents();
    }

    // Update
    Window.UpdateTime();
    static float TitleUpdateMaxTime = 1.f;
    static float TitleUpdateElapsed = 0.f;
    static int FrameCount = 0;

    float DeltaTime = Window.GetDeltaTime();
    TitleUpdateElapsed += DeltaTime;
    FrameCount++;

    if (TitleUpdateElapsed >= TitleUpdateMaxTime) {
      float AvgFps = FrameCount / TitleUpdateElapsed;
      std::string Title = std::format("Vulkan App | DeltaTime: {} - FPS: {}",
                                      DeltaTime, static_cast<int>(AvgFps));
      Window.SetTitle(Title);
      TitleUpdateElapsed -= TitleUpdateMaxTime;
      FrameCount = 0;
    }

    if (Window.IsKeyDown(GLFW_KEY_ESCAPE)) {
      break;
    }

    CameraManager::GetMainCamera().Update(Window, DeltaTime);
    // CameraManager::GetCamera("Secondary").Update(Window, DeltaTime);

    if (Window.IsKeyDown(GLFW_KEY_V) && !VbuttonPressed) {
      VbuttonPressed = true;
      VsyncEnabled = !VsyncEnabled;
      SetVSync(VsyncEnabled);
    } else if (!Window.IsKeyDown(GLFW_KEY_V)) {
      VbuttonPressed = false;
    }

    if (Window.IsKeyDown(GLFW_KEY_1)) {
      Window.SetCursorMode(GLFW_CURSOR_NORMAL);
    } else if (Window.IsKeyDown(GLFW_KEY_2)) {
      Window.SetCursorMode(GLFW_CURSOR_DISABLED);
    }

    // Draw
    if (Window.IsMinimized()) {
      continue;
    }

    VulkanContext::GetInstance().DrawFrame([&](VkCommandBuffer InCmd) {
      stormtrooper.Draw(InCmd);
      suzanne.Draw(InCmd);
    });
  }

  VulkanContext::GetInstance().WaitIdle();
}

void Application::SetVSync(bool InEnable) {
  std::cout << "VSync " << (InEnable ? "enabled" : "disabled") << std::endl;
  if (InEnable)
    VulkanContext::GetInstance().PreferredPresentMode =
        VK_PRESENT_MODE_FIFO_KHR; // Enable VSync
  else
    VulkanContext::GetInstance().PreferredPresentMode =
        VK_PRESENT_MODE_IMMEDIATE_KHR; // Disable VSync

  VulkanContext::GetInstance()
      .NotifyFramebufferResized(); // Trigger swapchain recreation to apply
                                   // the new present mode
}