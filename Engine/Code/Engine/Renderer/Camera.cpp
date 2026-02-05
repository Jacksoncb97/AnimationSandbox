#include "Camera.hpp"
#include "Engine/Math/Mat44.hpp"

//--------------------------------------------------------------------------------------------
void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight)
{
	m_bottomLeft = bottomLeft;
	m_topRight = topRight;
	m_projectionMode = ProjectionMode::ORTHOGRAPHIC;
}

//--------------------------------------------------------------------------------------------
void Camera::SetPerspectiveView(float aspect, float fov, float near, float far)
{
	m_aspect = aspect;
	m_fovYDegrees = fov;
	m_zNear = near;
	m_zFar = far;
	m_projectionMode = ProjectionMode::PERSPECTIVE;
}

//--------------------------------------------------------------------------------------------
void Camera::SetViewToRenderTransform(Vec3 const& iBasis,Vec3 const& jBasis,Vec3 const& kBasis)
{
	m_viewToRenderTransform.SetIJK3D( iBasis, jBasis, kBasis );
}

//--------------------------------------------------------------------------------------------
void Camera::SetViewport(AABB2 const& clientUVs)
{
	m_viewport = clientUVs;
}

//--------------------------------------------------------------------------------------------
AABB2 Camera::GetViewport() const
{
	return m_viewport;
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetProjectionMatrix() const
{
	Mat44 projectionMatrix;
	switch(m_projectionMode)
	{
		case ORTHOGRAPHIC:	projectionMatrix = GetOrthoMatrix();			break;
		case PERSPECTIVE:	projectionMatrix = GetPerspectiveMatrix();		break;
		default:			ERROR_RECOVERABLE("Error: unsupported projection mode"); break;
	}

	projectionMatrix.Append( m_viewToRenderTransform ); //should this be swapped?

	return projectionMatrix;
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetPerspectiveMatrix() const
{
	return Mat44::CreatePerspectiveProjection( m_fovYDegrees, m_aspect, m_zNear, m_zFar );
}

void Camera::Translate(Vec2 const& translation)
{
	m_bottomLeft.x += translation.x;
	m_bottomLeft.y += translation.y;

	m_topRight.x += translation.x;
	m_topRight.y += translation.y;
}

//--------------------------------------------------------------------------------------------
void Camera::SetTransform(Vec3 const& position,EulerAngles const& eulerAnglesDegrees)
{
	m_position = position;
	m_orientationDegrees = eulerAnglesDegrees;
}

//--------------------------------------------------------------------------------------------
EulerAngles Camera::GetOrientationDegrees()
{
	return m_orientationDegrees;
}

//--------------------------------------------------------------------------------------------
Vec3 Camera::GetPosition() const
{
	return m_position;
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetOrthoMatrix() const
{
	return Mat44::CreateOrthoProjection( m_bottomLeft.x, m_topRight.x, m_bottomLeft.y, m_topRight.y, 0.f, 1.f );
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetViewMatrix() const
{
	Mat44 cameraToWorld = m_orientationDegrees.GetMatrix_XFwd_YLeft_ZUp();
	cameraToWorld.SetTranslation3D( m_position );
	return cameraToWorld.GetOrthonormalInverse();
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetViewToRenderMatrix() const
{
	return m_viewToRenderTransform;
}

//--------------------------------------------------------------------------------------------
Mat44 Camera::GetCameraModelMatrix() const
{
	Mat44 cameraToWorld = m_orientationDegrees.GetMatrix_XFwd_YLeft_ZUp();
	cameraToWorld.SetTranslation3D(m_position);
	return cameraToWorld;
}

//--------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoBottomLeft() const
{
	return m_bottomLeft;
}

//--------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopRight() const
{
	return m_topRight;
}

//--------------------------------------------------------------------------------------------
float Camera::GetOrthoAspect() const
{
	AABB2 bounds = GetOrthoBounds();
	Vec2 dimensions = bounds.GetDimensions();
	float aspect = dimensions.x / dimensions.y;
	return aspect;
}

//--------------------------------------------------------------------------------------------
AABB2 Camera::GetOrthoBounds() const
{
	return AABB2(m_bottomLeft, m_topRight);
}
