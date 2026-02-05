#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
class Texture;

//--------------------------------------------------------------------------------------------
enum ProjectionMode
{
	ORTHOGRAPHIC,
	PERSPECTIVE
};

//--------------------------------------------------------------------------------------------
class Camera
{
public:
	Camera() {}
	~Camera() {}

	void SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight);
	void SetPerspectiveView( float aspect, float fov, float near, float far );
	void SetViewToRenderTransform( Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis );

	void SetViewport(AABB2 const& clientUVs);
	AABB2 GetViewport() const;

	void SetColorTarget(Texture* color) { m_colorTarget = color; }
	void SetDepthTarget(Texture* depth) { m_depthTarget = depth; }
	Texture* GetDepthTarget() const { return m_depthTarget; }
	Texture* GetColorTarget() const { return m_colorTarget; }

	Mat44 GetProjectionMatrix() const;
	Mat44 GetPerspectiveMatrix() const;
	Mat44 GetOrthoMatrix() const;
	Mat44 GetViewMatrix() const;
	Mat44 GetViewToRenderMatrix() const;
	Mat44 GetCameraModelMatrix() const;
	EulerAngles GetOrientationDegrees() const { return m_orientationDegrees; };

	Vec2 GetOrthoBottomLeft() const;
	Vec2 GetOrthoTopRight() const;
	float GetOrthoAspect() const;
	AABB2 GetOrthoBounds() const;
	void Translate(Vec2 const& translation);

	void SetTransform( Vec3 const& position, EulerAngles const& eulerAnglesDegrees );
	EulerAngles GetOrientationDegrees();
	Vec3 GetPosition() const;

private:
	AABB2 m_viewport = AABB2(Vec2::ZERO, Vec2::ONE);
	Vec2 m_bottomLeft;
	Vec2 m_topRight;
	float m_aspect = 1.f;
	float m_fovYDegrees = 90.f;
	float m_zNear = 0.f;
	float m_zFar = 1.f;
	ProjectionMode m_projectionMode = ProjectionMode::ORTHOGRAPHIC;

	Mat44 m_viewToRenderTransform;
	Vec3 m_position;
	EulerAngles m_orientationDegrees;

	Texture* m_colorTarget = nullptr;
	Texture* m_depthTarget = nullptr;
};