#pragma once
#include "RenderTypes.h"
#include "Transform.h"
#include "XWindow.h"

class Camera : public Transform {
  public:
	Camera(float InFOV, float InAspectRatio, float InNearPlane, float InFarPlane)
	    : FOV(InFOV), AspectRatio(InAspectRatio), NearPlane(InNearPlane), FarPlane(InFarPlane) {}
	glm::mat4 GetProjectionMatrix() const;
	glm::mat4 GetViewMatrix() const;

	void Update(XWindow &Window, float DeltaTime);

	RenderView GetRenderView() const;
	void SetAspectRatio(float InAspectRatio);
	void SetFOV(float InFOV);

  protected:
	float FOV;
	float AspectRatio;
	float NearPlane;
	float FarPlane;
};