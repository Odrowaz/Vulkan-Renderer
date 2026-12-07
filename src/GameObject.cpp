#include "GameObject.h"
#include "Material.h"
#include "RenderTypes.h"
#include <glm/gtc/matrix_transform.hpp>

GameObject::GameObject(MeshHandle Mesh, Material &Material)
    : ObjectMesh(Mesh), ObjectMaterial(Material) {}


void GameObject::Update(float DeltaTime) {
	Rotation.y += 25.f * DeltaTime;
}

glm::mat4 GameObject::GetModelMatrix() const{
	glm::mat4 Model = glm::mat4(1.0f);
	Model = glm::translate(Model, Position);
	Model = glm::rotate(Model, glm::radians(Rotation.x), glm::vec3(1.f, 0.f, 0.f));
	Model = glm::rotate(Model, glm::radians(Rotation.y), glm::vec3(0.f, 1.f, 0.f));
	Model = glm::rotate(Model, glm::radians(Rotation.z), glm::vec3(0.f, 0.f, 1.f));
	Model = glm::scale(Model, Scale);
	return Model;
}

RenderItem GameObject::GetDrawItem() const {
	return {ObjectMesh, &ObjectMaterial, GetModelMatrix()};
}

GameObject::~GameObject() {}
