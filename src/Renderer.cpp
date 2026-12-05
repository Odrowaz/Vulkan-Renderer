#include "Renderer.h"
#include "Common.h"
#include "Material.h"
#include "Mesh.h"
#include "VulkanContext.h"
#include "VulkanPipeline.h"
#include <vector>

Renderer::Renderer(GLFWwindow *InWindow) {
	VulkanContext::GetInstance().Init(InWindow);
}

Renderer::~Renderer() {
	VulkanContext::GetInstance().WaitIdle();
	VulkanContext::GetInstance().Cleanup();
}

void Renderer::OnResize(int w, int h) {
	VulkanContext::GetInstance().NotifyFramebufferResized();
}

void Renderer::SetVSync(bool InEnable) {
	LOG_DEBUG("VSync {}", (InEnable ? "enabled" : "disabled"));
	if (InEnable)
		VulkanContext::GetInstance().PreferredPresentMode = VK_PRESENT_MODE_FIFO_KHR; // Enable VSync
	else
		VulkanContext::GetInstance().PreferredPresentMode = VK_PRESENT_MODE_IMMEDIATE_KHR; // Disable VSync

	VulkanContext::GetInstance().NotifyFramebufferResized(); // Trigger swapchain recreation to apply
	                                                         // the new present mode
}

void Renderer::Render(const std::vector<RenderItem> &Items, const RenderView &Camera) {

	VulkanContext::GetInstance().DrawFrame([&](VkCommandBuffer InCmd) {
		glm::mat4 vp = Camera.Proj * Camera.View;
		for (const RenderItem &item : Items) {

			glm::mat4 Mvp = vp * item.Model;

			struct {
				glm::mat4 Mvp;
				glm::mat4 Model;
			} VertexData = {Mvp, item.Model};

			item.MaterialPtr->Bind(InCmd);

			std::vector<PushConstants> constants = {
			    {VK_SHADER_STAGE_VERTEX_BIT, 2 * sizeof(glm::mat4), 0, &VertexData},
			    {VK_SHADER_STAGE_FRAGMENT_BIT, sizeof(glm::vec3), 2 * sizeof(glm::mat4), &Camera.Position}};

			item.MaterialPtr->GetPipeline().SetPushConstants(InCmd, constants);

			item.MeshPtr->Draw(InCmd);
		}
	});
}

void Renderer::WaitIdle() {
	VulkanContext::GetInstance().WaitIdle();
}
