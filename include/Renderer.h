#pragma once
#include "RenderTypes.h"
#include "ResourcePool.h"
#include <unordered_set>
#include <vector>

struct GLFWwindow;
struct GPUMesh;

class Renderer {
  private:
	ResourcePool<GPUMesh> MeshPool;
	std::unordered_set<uint64_t> ReportedDeadMeshes;
	void FreeMeshBuffers(GPUMesh &Mesh);

  public:
	Renderer(GLFWwindow *InWindow);
	~Renderer();
	void OnResize(int w, int h);
	void SetVSync(bool);
	void Render(const std::vector<RenderItem> &Items, const RenderView &View);
	void WaitIdle();
	MeshHandle CreateMesh(std::string InPath);
	bool DestroyMesh(MeshHandle Handle);
};