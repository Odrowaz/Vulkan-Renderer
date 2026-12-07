#pragma once
#include "ResourcePool.h"
#include <glm/glm.hpp>

struct GPUMesh;
class Material;

using MeshHandle = Handle<GPUMesh>;

struct RenderItem {
	MeshHandle Mesh;
	Material *MaterialPtr;
	glm::mat4 Model;
};

struct RenderView {
	glm::mat4 View;
	glm::mat4 Proj;
	glm::vec3 Position;
};