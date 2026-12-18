#include "MeshManager.h"
#include "ObjLoader.h"
#include "Renderer.h"

MeshManager::MeshManager(Renderer &InRenderer) : AssetManager<MeshHandle>("Mesh"), RendererRef(InRenderer) {}

MeshHandle MeshManager::InnerLoad(const std::string &InPath) {
	ModelData Data = LoadObj(InPath);
	LOG_DEBUG("[MeshManager] Loaded model with {} vertices and {} indices.", Data.VertexCount, Data.IndexCount)

	return RendererRef.CreateMesh(Data);
}

void MeshManager::InnerUnload(MeshHandle Asset) {
	RendererRef.DestroyMesh(Asset);
}

MeshManager::~MeshManager() {
	UnloadAll();
}