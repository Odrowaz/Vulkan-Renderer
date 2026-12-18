#include "Application.h"
#include "Camera.h"
#include "CameraManager.h"
#include "GameObject.h"
#include "Material.h"
#include "MeshManager.h"
#include "RenderTypes.h"
#include "Renderer.h"
#include "Texture.h"
#include "VulkanContext.h"
#include "VulkanPipeline.h"
#include "XWindow.h"
#include <GLFW/glfw3.h>
#include <format>

Application::Application(int w, int h, const std::string &InTitle)
    : MainWindow(w, h, InTitle), MainRenderer(MainWindow.GetWindowHandle()) {}

void Application::Run() {
	bool bRunInBg = true;
	bool VsyncEnabled = false;

	SetVSync(VsyncEnabled);

	MeshManager MeshAssetManager {MainRenderer};

	// Model Pipeline
	VulkanPipeline pipeline("resources/shaders/model.vert.spv", "resources/shaders/model.frag.spv", 10);

	// Camera
	CameraManager::AddMainCamera(60.f, MainWindow.GetAspectRatio(), 0.1f, 100.f);
	CameraManager::AddCamera("Secondary", 60.f, MainWindow.GetAspectRatio(), 0.1f, 100.f);

	// Textures
	Texture stormtrooperTexture("resources/textures/stormtrooper.png");
	Texture smileTexture("resources/textures/smile.png");

	// Material
	Material stormtrooperMaterial(
	    pipeline, {stormtrooperTexture.GetImageView(), smileTexture.GetImageView()},
	    {VulkanContext::GetInstance().GetTextureSampler(), VulkanContext::GetInstance().GetTextureSampler()});

	// Mesh
	MeshHandle stormtrooperMesh = MeshAssetManager.Load("resources/models/stormtrooper.obj");
	MeshHandle suzanneMesh = MeshAssetManager.Load("resources/models/suzanne.obj");

	// Logic Object
	GameObject stormtrooper{stormtrooperMesh, stormtrooperMaterial};
	GameObject suzanne{suzanneMesh, stormtrooperMaterial};

	stormtrooper.Position = glm::vec3(-2.f, -1.f, -6.f);
	suzanne.Position = glm::vec3(2.f, 1.f, -6.f);

	bool VbuttonPressed = false;

	MainWindow.SetResizeCallback([&](int w, int h) {
		if (MainWindow.IsMinimized()) {
			return;
		}
		MainRenderer.OnResize(w, h);
		CameraManager::UpdateAspectRatio(MainWindow.GetAspectRatio());
	});

	while (MainWindow.IsOpened()) {
		if (MainWindow.IsMinimized() && !bRunInBg) {
			MainWindow.WaitEvents();
			continue;
		} else if (MainWindow.IsMinimized() && bRunInBg) {
			MainWindow.WaitEvents(0.1);
		} else {
			MainWindow.PollEvents();
		}

		// Update
		MainWindow.UpdateTime();
		static float TitleUpdateMaxTime = 1.f;
		static float TitleUpdateElapsed = 0.f;
		static int FrameCount = 0;

		float DeltaTime = MainWindow.GetDeltaTime();
		TitleUpdateElapsed += DeltaTime;
		FrameCount++;

		if (TitleUpdateElapsed >= TitleUpdateMaxTime) {
			float AvgFps = FrameCount / TitleUpdateElapsed;
			std::string Title =
			    std::format("Vulkan App | DeltaTime: {} - FPS: {}", DeltaTime, static_cast<int>(AvgFps));
			MainWindow.SetTitle(Title);
			TitleUpdateElapsed -= TitleUpdateMaxTime;
			FrameCount = 0;
		}

		if (MainWindow.IsKeyDown(GLFW_KEY_ESCAPE)) {
			break;
		}

		CameraManager::GetMainCamera().Update(MainWindow, DeltaTime);
		// CameraManager::GetCamera("Secondary").Update(Window, DeltaTime);

		if (MainWindow.IsKeyDown(GLFW_KEY_V) && !VbuttonPressed) {
			VbuttonPressed = true;
			VsyncEnabled = !VsyncEnabled;
			SetVSync(VsyncEnabled);
		} else if (!MainWindow.IsKeyDown(GLFW_KEY_V)) {
			VbuttonPressed = false;
		}

		if (MainWindow.IsKeyDown(GLFW_KEY_1)) {
			MainWindow.SetCursorMode(GLFW_CURSOR_NORMAL);
		} else if (MainWindow.IsKeyDown(GLFW_KEY_2)) {
			MainRenderer.DestroyMesh(suzanneMesh);
			MainWindow.SetCursorMode(GLFW_CURSOR_DISABLED);
		}

		// Draw
		if (MainWindow.IsMinimized()) {
			continue;
		}

		std::vector<RenderItem> Items = {
		    stormtrooper.GetDrawItem(),
		    suzanne.GetDrawItem(),
		};

		MainRenderer.Render(Items, CameraManager::GetMainCamera().GetRenderView());
	}

	MainRenderer.WaitIdle();
}

void Application::SetVSync(bool InEnable) {
	MainRenderer.SetVSync(InEnable);
}