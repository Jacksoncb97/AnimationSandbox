#include "Game/ViewCamera.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"

//--------------------------------------------------------------------------------------------
ViewCamera::ViewCamera()
{
	constexpr float POINT_RADIUS = 0.02f;
	AddVertsForSphere3D(m_focusPointVerts, Vec3::ZERO, POINT_RADIUS, 4,4);
	m_camera.SetViewToRenderTransform( Vec3(0.f,0.f,1.f), Vec3(-1.f, 0.f, 0.f), Vec3( 0.f, 1.f, 0.f ));
	Reset();
	m_position = m_focusPoint - m_orientationDegrees.GetVector_XFwd() * m_orbitRadius;
	m_camera.SetTransform(m_position, m_orientationDegrees);
}

//--------------------------------------------------------------------------------------------
ViewCamera::~ViewCamera()
{

}

//--------------------------------------------------------------------------------------------
void ViewCamera::Update(float deltaSeconds)
{
	static const float aspect = g_gameConfigBlackBoard.GetValue("clientAspect",2.f);

	m_camera.SetPerspectiveView(aspect, 60.f, .1f, 100.f);
	UpdateCameraMode();

	//mouse movement update
	Vec2 mouseDelta = g_theInputSystem->GetMouseClientDelta();
	m_orientationDegrees.m_yawDegrees += mouseDelta.x * .3f;
	m_orientationDegrees.m_pitchDegrees -= mouseDelta.y * .3f;

	m_orientationDegrees.m_pitchDegrees = Clamp(m_orientationDegrees.m_pitchDegrees, -85.f, 85.f);

	switch(m_mode)
	{
		case CameraMode::ORBIT:
		{
			UpdateOrbitMode(deltaSeconds);
			break;
		}
		case CameraMode::FREEFLY:
		{
			UpdateFreeFlyMode(deltaSeconds);
			break;
		}
	}

	m_camera.SetTransform(m_position, m_orientationDegrees);
}

//--------------------------------------------------------------------------------------------
void ViewCamera::RenderFocusPoint() const
{
	if (m_mode != CameraMode::ORBIT)
	{
		return;
	}

	g_theRenderer->BindShader(nullptr);
	g_theRenderer->BindTexture(nullptr);
	g_theRenderer->SetModelColor(Rgba8::WHITE);
	g_theRenderer->SetModelMatrix(Mat44::CreateTranslation3D(m_focusPoint));
	g_theRenderer->DrawVertexArray(m_focusPointVerts);
}

//--------------------------------------------------------------------------------------------
void ViewCamera::UpdateCameraMode()
{
	//#ToDo have a single key to toggle the camera mode
	if (g_theInputSystem->WasKeyJustPressed('F'))
	{
		m_mode = CameraMode::FREEFLY;
	}

	if (g_theInputSystem->WasKeyJustPressed('O'))
	{
		m_mode = CameraMode::ORBIT;
	}
}

//--------------------------------------------------------------------------------------------
void ViewCamera::UpdateOrbitMode(float deltaSeconds)
{
	Vec2 cameraForwardXY = Vec2(m_orientationDegrees.GetVector_XFwd()).GetNormalized();
	Vec2 cameraLeftXY = Vec2(m_orientationDegrees.GetVector_YLeft()).GetNormalized();

	if (g_theInputSystem->IsKeyDown('W'))
	{
		m_focusPoint += deltaSeconds * m_speed * Vec3(cameraForwardXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('S'))
	{
		m_focusPoint -= deltaSeconds * m_speed * Vec3(cameraForwardXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('A'))
	{
		m_focusPoint += deltaSeconds * m_speed * Vec3(cameraLeftXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('D'))
	{
		m_focusPoint -= deltaSeconds * m_speed * Vec3(cameraLeftXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('Q'))
	{
		m_focusPoint.z += deltaSeconds * m_speed;
	}

	if (g_theInputSystem->IsKeyDown('E'))
	{
		m_focusPoint.z -= deltaSeconds * m_speed;
	}

	m_orbitRadius -= g_theInputSystem->GetScrollWheelDelta();
	m_orbitRadius = Clamp(m_orbitRadius, 1.f, 20.f);

	if (g_theInputSystem->WasKeyJustPressed('R'))
	{
		//reset orbit camera to default values
		Reset();
	}

	m_position = m_focusPoint - m_orientationDegrees.GetVector_XFwd() * m_orbitRadius;
}

//--------------------------------------------------------------------------------------------
void ViewCamera::UpdateFreeFlyMode(float deltaSeconds)
{
	Vec2 cameraForwardXY = Vec2(m_orientationDegrees.GetVector_XFwd()).GetNormalized();
	Vec2 cameraLeftXY = Vec2(m_orientationDegrees.GetVector_YLeft()).GetNormalized();

	if (g_theInputSystem->IsKeyDown('W'))
	{
		m_position += deltaSeconds * m_speed * Vec3(cameraForwardXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('S'))
	{
		m_position -= deltaSeconds * m_speed * Vec3(cameraForwardXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('A'))
	{
		m_position += deltaSeconds * m_speed * Vec3(cameraLeftXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('D'))
	{
		m_position -= deltaSeconds * m_speed * Vec3(cameraLeftXY, 0.f);
	}

	if (g_theInputSystem->IsKeyDown('Q'))
	{
		m_position.z += deltaSeconds * m_speed;
	}

	if (g_theInputSystem->IsKeyDown('E'))
	{
		m_position.z -= deltaSeconds * m_speed;
	}
}

//--------------------------------------------------------------------------------------------
void ViewCamera::Reset()
{
	m_focusPoint = Vec3(0.f, 0.f, 1.f);
	m_orientationDegrees.m_pitchDegrees = 0.f;
	m_orientationDegrees.m_yawDegrees = 180.f;
	m_orbitRadius = 3.f;
}

