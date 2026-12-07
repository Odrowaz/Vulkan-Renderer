#include "Renderer.h"
#include "Common.h"
#include "GPUMesh.h"
#include "Material.h"
#include "ObjLoader.h"
#include "VulkanContext.h"
#include "VulkanPipeline.h"
#include <cassert>
#include <vector>

Renderer::Renderer(GLFWwindow *InWindow) : MeshPool("Mesh") {
	VulkanContext::GetInstance().Init(InWindow);
}

Renderer::~Renderer() {
	VulkanContext::GetInstance().WaitIdle();

	MeshPool.ForEachAlive([&](GPUMesh &Mesh) {
		FreeMeshBuffers(Mesh);
	});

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

			GPUMesh *Mesh = MeshPool.Get(item.Mesh);
			if (!Mesh) {
				if (ReportedDeadMeshes.insert(item.Mesh.Key()).second) {
					LOG_WARN("[Renderer] Trying to draw invalid mesh, handle (index {}, gen {})", item.Mesh.Index,
					         item.Mesh.Generation);
					// assert(false && "Drawing a destroyed mesh");
				}

				continue;
			}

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

			VkBuffer Buffers[] = {Mesh->VertexBuffer.Buffer};
			VkDeviceSize Offsets[] = {0};
			vkCmdBindVertexBuffers(InCmd, 0, 1, Buffers, Offsets);

			vkCmdBindIndexBuffer(InCmd, Mesh->IndexBuffer.Buffer, 0, VK_INDEX_TYPE_UINT32);
			vkCmdDrawIndexed(InCmd, Mesh->IndexCount, 1, 0, 0, 0);
		}
	});
}

void Renderer::WaitIdle() {
	VulkanContext::GetInstance().WaitIdle();
}

MeshHandle Renderer::CreateMesh(std::string InPath) {

	ModelData Data = LoadObj(InPath);
	LOG_DEBUG("Loaded model with {} vertices and {} indices.", Data.VertexCount, Data.IndexCount)

	// Vertex buffer ----------------
	VkDeviceSize VertexBufferSize = Data.Vertices.size() * sizeof(float);
	GpuBuffer VertexBuffer = VulkanContext::GetInstance().CreateBuffer(
	    VertexBufferSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, Data.Vertices.data());

	// Index buffer ----------------
	VkDeviceSize IndexBufferSize = Data.Indices.size() * sizeof(uint32_t);
	GpuBuffer IndexBuffer = VulkanContext::GetInstance().CreateBuffer(IndexBufferSize, VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
	                                                                  Data.Indices.data());
	GPUMesh mesh{VertexBuffer, Data.VertexCount, IndexBuffer, Data.IndexCount};

	return MeshPool.Create(std::move(mesh));
}

void Renderer::FreeMeshBuffers(GPUMesh &Mesh) {
	VulkanContext::GetInstance().DestroyBuffer(Mesh.VertexBuffer);
	VulkanContext::GetInstance().DestroyBuffer(Mesh.IndexBuffer);
}

bool Renderer::DestroyMesh(MeshHandle Handle) {
	GPUMesh *Mesh = MeshPool.Get(Handle);
	if (!Mesh) {
		LOG_WARN("[Renderer] Trying to destroy invalid handle (index {}, gen {})", Handle.Index, Handle.Generation);
		return false;
	}
	
	WaitIdle();
	FreeMeshBuffers(*Mesh);
	MeshPool.Destroy(Handle);
	return true;
}