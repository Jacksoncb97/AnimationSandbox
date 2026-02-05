#pragma once
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Core/VertexUtils.hpp"

//--------------------------------------------------------------------------------------------
enum class CameraMode
{
	ORBIT,
	FREEFLY
};

//--------------------------------------------------------------------------------------------
class ViewCamera
{
public:
	ViewCamera();
	~ViewCamera();

	void Update(float deltaSeconds);
	void RenderFocusPoint() const;

private:
	void UpdateCameraMode();
	void UpdateOrbitMode(float deltaSeconds);
	void UpdateFreeFlyMode(float deltaSeconds);
	void Reset();

public:
	Camera m_camera;

	CameraMode m_mode = CameraMode::ORBIT;

	Vec3		m_position;
	EulerAngles m_orientationDegrees;

	float		m_orbitRadius = 3.f;
	Vec3		m_focusPoint = Vec3(0.f, 0.f, 1.f);

	float m_speed = 5.f;
	float m_mouseMoveScale = 0.3f;

	VertexArray m_focusPointVerts;
};
