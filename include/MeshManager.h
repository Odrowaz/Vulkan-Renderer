#pragma once

#include "AssetManager.h"
#include "RenderTypes.h"

class Renderer;

class MeshManager : public AssetManager<MeshHandle> {
  private:
	Renderer &RendererRef;
	MeshHandle InnerLoad(const std::string &InPath) override;
	void InnerUnload(MeshHandle Asset) override;
  public:
	explicit MeshManager(Renderer &InRenderer);
	~MeshManager() override;
};