#pragma once
#include <string>
#include <vulkan/vulkan.h>

class Texture {
public:
  Texture(std::string InPath);
  ~Texture();
  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  VkImageView GetImageView() const { return ImageView; }

private:
  VkDevice Device = VK_NULL_HANDLE;
  VkImage Image = VK_NULL_HANDLE;
  VkDeviceMemory ImageMemory = VK_NULL_HANDLE;
  VkImageView ImageView = VK_NULL_HANDLE;
  VkSampler Sampler = VK_NULL_HANDLE;

  VkImageView CreateTextureImageView(VkImage TextureImage);
};