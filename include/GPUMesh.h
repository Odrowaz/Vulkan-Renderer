#pragma once
#include <cstdint>
#include <VulkanContext.h>

struct GPUMesh {
public:
  GpuBuffer VertexBuffer;
  uint32_t VertexCount = 0;
  
  GpuBuffer IndexBuffer;
  uint32_t IndexCount = 0;
};