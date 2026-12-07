#pragma once
#include "Material.h"
#include "RenderTypes.h"
#include "Transform.h"


class GameObject: public Transform {
public:
  GameObject(MeshHandle Mesh, Material& Material);
  virtual ~GameObject();
  virtual void Update(float DeltaTime);
  glm::mat4 GetModelMatrix() const;
  RenderItem GetDrawItem() const;
private:
  MeshHandle ObjectMesh;
  Material& ObjectMaterial;
};
