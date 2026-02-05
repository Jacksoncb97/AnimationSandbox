#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"

Mat44::Mat44()
{
	m_values[Ix] = 1.f;
	m_values[Iy] = 0.f;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = 0.f;
	m_values[Jy] = 1.f;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Kx] = 0.f;
	m_values[Ky] = 0.f;
	m_values[Kz] = 1.f;
	m_values[Kw] = 0.f;

	m_values[Tx] = 0.f;
	m_values[Ty] = 0.f;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

Mat44::Mat44(Vec2 const& iBasis2D,Vec2 const& jBasis2D,Vec2 const& translation2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Kx] = 0.f;
	m_values[Ky] = 0.f;
	m_values[Kz] = 1.f;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation2D.x;
	m_values[Ty] = translation2D.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;

}

Mat44::Mat44(Vec3 const& iBasis3D,Vec3 const& jBasis3D,Vec3 const& kBasis2D,Vec3 const& translation3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis2D.x;
	m_values[Ky] = kBasis2D.y;
	m_values[Kz] = kBasis2D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation3D.x;
	m_values[Ty] = translation3D.y;
	m_values[Tz] = translation3D.z;
	m_values[Tw] = 1.f;
}

Mat44::Mat44(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

Mat44::Mat44(float const* sixteenValuesBasisMajor)
{
	for(int matrixIdx = 0; matrixIdx < 16; matrixIdx++)
	{
		m_values[matrixIdx] = sixteenValuesBasisMajor[matrixIdx];
	}
}

Mat44 const Mat44::CreateTranslation2D(Vec2 const& translationXY)
{
	return Mat44( Vec2(1.f,0.f),Vec2(0.f,1.f),translationXY );
}

Mat44 const Mat44::CreateTranslation3D(Vec3 const& translationXYZ)
{
	// is this correct
	Mat44 translation3D;
	translation3D.m_values[Tx] = translationXYZ.x;
	translation3D.m_values[Ty] = translationXYZ.y;
	translation3D.m_values[Tz] = translationXYZ.z;
	return translation3D;
}

Mat44 const Mat44::CreateUniformScale2D(float uniformScaleXY)
{
	Mat44 uniformScale2D;
	uniformScale2D.m_values[Ix] = uniformScaleXY;
	uniformScale2D.m_values[Jy] = uniformScaleXY;
	return uniformScale2D;
}

Mat44 const Mat44::CreateUniformScale3D(float uniformScaleXYZ)
{
	Mat44 uniformScale3D;
	uniformScale3D.m_values[Ix] = uniformScaleXYZ;
	uniformScale3D.m_values[Jy] = uniformScaleXYZ;
	uniformScale3D.m_values[Kz] = uniformScaleXYZ;
	return uniformScale3D;
}

Mat44 const Mat44::CreateNonUniformScale2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 nonUniformScale2D;
	nonUniformScale2D.m_values[Ix] = nonUniformScaleXY.x;
	nonUniformScale2D.m_values[Jy] = nonUniformScaleXY.y;
	return nonUniformScale2D;
}

Mat44 const Mat44::CreateNonUniformScale3D(Vec3 const& nonUniformScaleXYZ)
{
	Mat44 nonUniformScale3D;
	nonUniformScale3D.m_values[Ix] = nonUniformScaleXYZ.x;
	nonUniformScale3D.m_values[Jy] = nonUniformScaleXYZ.y;
	nonUniformScale3D.m_values[Kz] = nonUniformScaleXYZ.z;
	return nonUniformScale3D;
}

Mat44 const Mat44::CreateZRotationDegrees(float rotationDegreesAboutZ)
{
	Mat44 rotationAboutZMatrix;
	float c = CosDegrees( rotationDegreesAboutZ );
	float s = SinDegrees( rotationDegreesAboutZ );
	rotationAboutZMatrix.m_values[Ix] = c;
	rotationAboutZMatrix.m_values[Iy] = s;
	rotationAboutZMatrix.m_values[Jx] = -s;
	rotationAboutZMatrix.m_values[Jy] = c;
	return rotationAboutZMatrix;
}

Mat44 const Mat44::CreateYRotationDegrees(float rotationDegreesAboutY)
{
	Mat44 rotationAboutYMatrix;
	float c = CosDegrees( rotationDegreesAboutY );
	float s = SinDegrees( rotationDegreesAboutY );
	rotationAboutYMatrix.m_values[Ix] = c;
	rotationAboutYMatrix.m_values[Iz] = -s;
	rotationAboutYMatrix.m_values[Kx] = s;
	rotationAboutYMatrix.m_values[Kz] = c;

	return rotationAboutYMatrix;
}

Mat44 const Mat44::CreateXRotationDegrees(float rotationDegreesAboutX)
{
	Mat44 rotationAboutXMatrix;
	float c = CosDegrees( rotationDegreesAboutX );
	float s = SinDegrees( rotationDegreesAboutX );
	rotationAboutXMatrix.m_values[Jy] = c;
	rotationAboutXMatrix.m_values[Jz] = s;
	rotationAboutXMatrix.m_values[Ky] = -s;
	rotationAboutXMatrix.m_values[Kz] = c;

	return rotationAboutXMatrix;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::CreateRotationFromQuaternion(Quaternion const& quaternion)
{
	//game engine architecture pg 173 shows quaternion rotation matrix equivalent
	Mat44 rotationMatrix;

	rotationMatrix.m_values[Ix] = 1.f - 2.f * (quaternion.y * quaternion.y) - 2.f * (quaternion.z * quaternion.z);
	rotationMatrix.m_values[Iy] = 2.f * quaternion.x * quaternion.y + 2.f * quaternion.z * quaternion.w;
	rotationMatrix.m_values[Iz] = 2.f * quaternion.x * quaternion.z - 2.f * quaternion.y * quaternion.w;

	rotationMatrix.m_values[Jx] = 2.f * quaternion.x * quaternion.y - 2.f * quaternion.z * quaternion.w;
	rotationMatrix.m_values[Jy] = 1.f - 2.f * (quaternion.x * quaternion.x) - 2.f * (quaternion.z * quaternion.z);
	rotationMatrix.m_values[Jz] = 2.f * quaternion.y * quaternion.z + 2.f * quaternion.x * quaternion.w;

	rotationMatrix.m_values[Kx] = 2.f * quaternion.x * quaternion.z + 2.f * quaternion.y * quaternion.w;
	rotationMatrix.m_values[Ky] = 2.f * quaternion.y * quaternion.z - 2.f * quaternion.x * quaternion.w;
	rotationMatrix.m_values[Kz] = 1.f - 2.f * (quaternion.x * quaternion.x) - 2.f * (quaternion.y * quaternion.y);

	return rotationMatrix;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::CreateFromRotationAndTranslation(Quaternion const& rotation, Vec3 const& translation)
{
	Mat44 matrix = CreateTranslation3D(translation);
	matrix.Append(CreateRotationFromQuaternion(rotation));

	return matrix;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::CreateOrthoProjection(float left, float right, float bottom, float top, float zNear, float zFar)
{
	Mat44 orthoMatrix;

	orthoMatrix.m_values[ Ix ] =  2.f / (right - left);
	orthoMatrix.m_values[ Tx ] =  ( -left - right ) / ( right - left );

	orthoMatrix.m_values[ Jy ] = 2.f / (top - bottom);
	orthoMatrix.m_values[ Ty ] = (-bottom - top) / (top - bottom);

	orthoMatrix.m_values[ Kz ] = 1.f / (zFar - zNear);
	orthoMatrix.m_values[ Tz ] =  (-zNear) / (zFar - zNear);

	return orthoMatrix;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::CreatePerspectiveProjection(float fovYDegrees, float aspect, float zNear, float zFar)
{
	Mat44 perspectiveProjection;
	float scaleY =  CosDegrees( fovYDegrees * 0.5f ) / SinDegrees( fovYDegrees * 0.5f );
	float scaleX = scaleY / aspect;
	float scaleZ = zFar / (zFar - zNear);
	float translateZ =  ( zNear * zFar ) / ( zNear - zFar );

	perspectiveProjection.m_values[ Ix ] = scaleX;
	perspectiveProjection.m_values[ Jy ] = scaleY;
	perspectiveProjection.m_values[ Kz ] = scaleZ;
	perspectiveProjection.m_values[ Tz ] = translateZ;
	perspectiveProjection.m_values[ Kw ] = 1.f;
	perspectiveProjection.m_values[ Tw ] = 0.f;

	return perspectiveProjection; 
}

//--------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformVectorQuantity2D(Vec2 const& vectorQuantityXY) const
{
	Mat44 copyMatrix = *this;
	Mat44 vectorQuantityAsMat44;
	vectorQuantityAsMat44.m_values[Ix] = vectorQuantityXY.x;
	vectorQuantityAsMat44.m_values[Iy] = vectorQuantityXY.y;
	copyMatrix.Append(vectorQuantityAsMat44);
	return copyMatrix.GetIBasis2D();
}

Vec3 const Mat44::TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const
{
	Mat44 copyMatrix = *this;
	Mat44 vectorQuantityAsMat44;
	vectorQuantityAsMat44.m_values[Ix] = vectorQuantityXYZ.x;
	vectorQuantityAsMat44.m_values[Iy] = vectorQuantityXYZ.y;
	vectorQuantityAsMat44.m_values[Iz] = vectorQuantityXYZ.z;
	copyMatrix.Append(vectorQuantityAsMat44);
	return copyMatrix.GetIBasis3D();
}

Vec2 const Mat44::TransformPosition2D(Vec2 const& positionXY) const
{
	Mat44 copyMatrix = *this;
	Mat44 vectorQuantityAsMat44;
	vectorQuantityAsMat44.m_values[Ix] = positionXY.x;
	vectorQuantityAsMat44.m_values[Iy] = positionXY.y;
	vectorQuantityAsMat44.m_values[Iw] = 1.f;
	copyMatrix.Append(vectorQuantityAsMat44);
	return copyMatrix.GetIBasis2D();
}

Vec3 const Mat44::TransformPosition3D(Vec3 const& positionXYZ) const
{
	//#ToDo note -- this should be done 'by hand' instead of calling Append that does unnecessary calculations
	Mat44 copyMatrix = *this;
	Mat44 vectorQuantityAsMat44;
	vectorQuantityAsMat44.m_values[Ix] = positionXYZ.x;
	vectorQuantityAsMat44.m_values[Iy] = positionXYZ.y;
	vectorQuantityAsMat44.m_values[Iz] = positionXYZ.z;
	vectorQuantityAsMat44.m_values[Iw] = 1.f;
	copyMatrix.Append(vectorQuantityAsMat44);
	return copyMatrix.GetIBasis3D();
}

Vec4 const Mat44::TransformHomogeneous3D(Vec4 homogeneousPoint3D) const
{
	Mat44 copyMatrix = *this;
	Mat44 vectorQuantityAsMat44;
	vectorQuantityAsMat44.m_values[Ix] = homogeneousPoint3D.x;
	vectorQuantityAsMat44.m_values[Iy] = homogeneousPoint3D.y;
	vectorQuantityAsMat44.m_values[Iz] = homogeneousPoint3D.z;
	vectorQuantityAsMat44.m_values[Iw] = homogeneousPoint3D.w;
	copyMatrix.Append(vectorQuantityAsMat44);
	return copyMatrix.GetIBasis4D();
}

float* Mat44::GetAsFloatArray()
{
	return m_values;
}

float* const Mat44::GetAsFloatArray() const
{
	return (float* const) m_values;
}

Vec2 const Mat44::GetIBasis2D() const
{
	float IbasisX = m_values[Ix];
	float IbasisY = m_values[Iy];
	return Vec2(IbasisX, IbasisY);
}

Vec2 const Mat44::GetJBasis2D() const
{
	float JBasisX = m_values[Jx];
	float JBasisY = m_values[Jy];
	return Vec2(JBasisX, JBasisY);
}

Vec2 const Mat44::GetTranslation2D() const
{
	float translationX = m_values[Tx];
	float translationY = m_values[Ty];
	return Vec2(translationX, translationY);
}

Vec3 const Mat44::GetIBasis3D() const
{
	float IbasisX = m_values[Ix];
	float IbasisY = m_values[Iy];
	float IbasisZ = m_values[Iz];
	return Vec3(IbasisX,IbasisY, IbasisZ);
}

Vec3 const Mat44::GetJBasis3D() const
{
	float JBasisX = m_values[Jx];
	float JBasisY = m_values[Jy];
	float JBasisZ = m_values[Jz];
	return Vec3(JBasisX, JBasisY, JBasisZ);
}

Vec3 const Mat44::GetKBasis3D() const
{
	float KBasisX = m_values[Kx];
	float KBasisY = m_values[Ky];
	float KBasisZ = m_values[Kz];
	return Vec3(KBasisX, KBasisY, KBasisZ);
}

Vec3 const Mat44::GetTranslation3D() const
{
	float TBasisX = m_values[Tx];
	float TBasisY = m_values[Ty];
	float TBasisZ = m_values[Tz];
	return Vec3(TBasisX, TBasisY, TBasisZ);
}

Vec4 const Mat44::GetIBasis4D() const
{
	float IBasisX = m_values[Ix];
	float IBasisY = m_values[Iy];
	float IBasisZ = m_values[Iz];
	float IBasisW = m_values[Iw];
	return Vec4(IBasisX, IBasisY, IBasisZ, IBasisW);
}

Vec4 const Mat44::GetJBasis4D() const
{
	float JBasisX = m_values[Jx];
	float JBasisY = m_values[Jy];
	float JBasisZ = m_values[Jz];
	float JBasisW = m_values[Jw];
	return Vec4(JBasisX, JBasisY, JBasisZ, JBasisW);
}

Vec4 const Mat44::GetKBasis4D() const
{
	float KBasisX = m_values[Kx];
	float KBasisY = m_values[Ky];
	float KBasisZ = m_values[Kz];
	float KBasisW = m_values[Kw];
	return Vec4(KBasisX, KBasisY, KBasisZ, KBasisW);
}

Vec4 const Mat44::GetTranslation4D() const
{
	float TBasisX = m_values[Tx];
	float TBasisY = m_values[Ty];
	float TBasisZ = m_values[Tz];
	float TBasisW = m_values[Tw];
	return Vec4(TBasisX, TBasisY, TBasisZ, TBasisW);
}

//--------------------------------------------------------------------------------------------
Quaternion const Mat44::GetRotation() const
{
	Quaternion rot;
	
	float trace = m_values[Ix] + m_values[Jy] + m_values[Kz];
	if (trace > 0) {// I changed M_EPSILON to 0
		float s = 0.5f / sqrtf(trace + 1.0f);
		rot.w = 0.25f / s;
		rot.x = (m_values[Jz] - m_values[Ky]) * s;
		rot.y = (m_values[Kx] - m_values[Iz]) * s;
		rot.z = (m_values[Iy] - m_values[Jx]) * s;
	}
	else {
		if (m_values[Ix] > m_values[Jy] && m_values[Ix] > m_values[Kz]) {
			float s = 2.0f * sqrtf(1.0f + m_values[Ix] - m_values[Jy] - m_values[Kz]);
			rot.w = ( m_values[Jz] - m_values[Ky]) / s;
			rot.x = 0.25f * s;
			rot.y = (m_values[Iy] + m_values[Jx]) / s;
			rot.z = (m_values[Iz] + m_values[Kx]) / s;
		}
		else if (m_values[Jy] > m_values[Kz]) {
			float s = 2.0f * sqrtf(1.0f + m_values[Jy] - m_values[Ix] - m_values[Kz]);
			rot.w = (m_values[Kx] - m_values[Iz]) / s;
			rot.x = (m_values[Iy] + m_values[Jx]) / s;
			rot.y = 0.25f * s;
			rot.z = (m_values[Jz] + m_values[Ky]) / s;
		}
		else {
			float s = 2.0f * sqrtf(1.0f + m_values[Kz] - m_values[Ix] - m_values[Jy]);
			rot.w = (m_values[Iy] - m_values[Jx]) / s;
			rot.x = (m_values[Iz] + m_values[Kx]) / s;
			rot.y = (m_values[Jz] + m_values[Ky]) / s;
			rot.z = 0.25f * s;
		}
	}
	//rot.Normalize();
	return rot;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::GetOrthonormalInverse() const
{
	//#ToDo set values by 'hand' no need to use append
	Mat44 orthoNormalInverse(m_values);
	orthoNormalInverse.SetTranslation3D( Vec3::ZERO );
	Vec3 translation3D = GetTranslation3D();
	translation3D *= -1.f;
	orthoNormalInverse.Transpose();
	orthoNormalInverse.AppendTranslation3D(translation3D);
	return orthoNormalInverse;
}

//--------------------------------------------------------------------------------------------
Mat44 const Mat44::GetTransposed() const
{
	Mat44 copyMatrix(m_values);
	copyMatrix.Transpose();
	return copyMatrix;
}

//--------------------------------------------------------------------------------------------
Mat44 Mat44::GetAppended(Mat44 const& appendThis) const
{
	Mat44 copyMat = *this;
	copyMat.Append(appendThis);

	return copyMat;
}

//--------------------------------------------------------------------------------------------
void Mat44::SetTranslation2D(Vec2 const& translationXY)
{
	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

void Mat44::SetTranslation3D(Vec3 const& translationXYZ)
{
	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJ2D(Vec2 const& iBasis2D,Vec2 const& jBasis2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;
}

void Mat44::SetIJT2D(Vec2 const& iBasis2D,Vec2 const& jBasis2D,Vec2 const& translationXY)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJK3D(Vec3 const& iBasis3D,Vec3 const& jBasis3D,Vec3 const& kBasis3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;
}

void Mat44::SetIJKT3D(Vec3 const& iBasis3D,Vec3 const& jBasis3D,Vec3 const& kBasis3D,Vec3 const& translationXYZ)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

void Mat44::SetIJKT4D(Vec4 const& iBasis4D,Vec4 const& jBasis4D,Vec4 const& kBasis4D,Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

void Mat44::Append(Mat44 const& appendThis)
{
	Mat44 copyOfThis = *this;
	float const* left = &copyOfThis.m_values[0];
	float const* right = &appendThis.m_values[0];

	m_values[Ix] = (left[Ix] * right[Ix]) + (left[Jx] * right[Iy]) + (left[Kx] * right[Iz]) + (left[Tx] * right[Iw]);
	m_values[Iy] = (left[Iy] * right[Ix]) + (left[Jy] * right[Iy]) + (left[Ky] * right[Iz]) + (left[Ty] * right[Iw]);
	m_values[Iz] = (left[Iz] * right[Ix]) + (left[Jz] * right[Iy]) + (left[Kz] * right[Iz]) + (left[Tz] * right[Iw]);
	m_values[Iw] = (left[Iw] * right[Ix]) + (left[Jw] * right[Iy]) + (left[Kw] * right[Iz]) + (left[Tw] * right[Iw]);
	
	m_values[Jx] = (left[Ix] * right[Jx]) + (left[Jx] * right[Jy]) + (left[Kx] * right[Jz]) + (left[Tx] * right[Jw]);
	m_values[Jy] = (left[Iy] * right[Jx]) + (left[Jy] * right[Jy]) + (left[Ky] * right[Jz]) + (left[Ty] * right[Jw]);
	m_values[Jz] = (left[Iz] * right[Jx]) + (left[Jz] * right[Jy]) + (left[Kz] * right[Jz]) + (left[Tz] * right[Jw]);
	m_values[Jw] = (left[Iw] * right[Jx]) + (left[Jw] * right[Jy]) + (left[Kw] * right[Jz]) + (left[Tw] * right[Jw]);
	
	m_values[Kx] = (left[Ix] * right[Kx]) + (left[Jx] * right[Ky]) + (left[Kx] * right[Kz]) + (left[Tx] * right[Kw]);
	m_values[Ky] = (left[Iy] * right[Kx]) + (left[Jy] * right[Ky]) + (left[Ky] * right[Kz]) + (left[Ty] * right[Kw]);
	m_values[Kz] = (left[Iz] * right[Kx]) + (left[Jz] * right[Ky]) + (left[Kz] * right[Kz]) + (left[Tz] * right[Kw]);
	m_values[Kw] = (left[Iw] * right[Kx]) + (left[Jw] * right[Ky]) + (left[Kw] * right[Kz]) + (left[Tw] * right[Kw]);

	m_values[Tx] = (left[Ix] * right[Tx]) + (left[Jx] * right[Ty]) + (left[Kx] * right[Tz]) + (left[Tx] * right[Tw]);
	m_values[Ty] = (left[Iy] * right[Tx]) + (left[Jy] * right[Ty]) + (left[Ky] * right[Tz]) + (left[Ty] * right[Tw]);
	m_values[Tz] = (left[Iz] * right[Tx]) + (left[Jz] * right[Ty]) + (left[Kz] * right[Tz]) + (left[Tz] * right[Tw]);
	m_values[Tw] = (left[Iw] * right[Tx]) + (left[Jw] * right[Ty]) + (left[Kw] * right[Tz]) + (left[Tw] * right[Tw]);
}

void Mat44::AppendZRotation(float degreesRotationAboutZ)
{
	Mat44 zRotationMatrix = Mat44::CreateZRotationDegrees(degreesRotationAboutZ);
	Append(zRotationMatrix);
}

void Mat44::AppendYRotation(float degreesRotationAboutY)
{
	Mat44 yRotationMatrix = Mat44::CreateYRotationDegrees(degreesRotationAboutY);
	Append(yRotationMatrix);
}

void Mat44::AppendXRotation(float degreesRotationAboutX)
{
	Mat44 xRotationMatrix = Mat44::CreateXRotationDegrees(degreesRotationAboutX);
	Append(xRotationMatrix);
}

void Mat44::AppendTranslation2D(Vec2 const& translationXY)
{
	Mat44 translation2DMatrix = Mat44::CreateTranslation2D(translationXY);
	Append(translation2DMatrix);
}

void Mat44::AppendTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 translation3DMatrix = Mat44::CreateTranslation3D(translationXYZ);
	Append(translation3DMatrix);
}

void Mat44::AppendScaleUniform2D(float uniformScaleXY)
{
	Mat44 uniformScale2DMatrix = Mat44::CreateUniformScale2D(uniformScaleXY);
	Append(uniformScale2DMatrix);
}

void Mat44::AppendScaleUniform3D(float uniformScaleXYZ)
{
	Mat44 uniformScale3DMatrix = Mat44::CreateUniformScale3D(uniformScaleXYZ);
	Append(uniformScale3DMatrix);
}

void Mat44::AppendScaleNonUniform2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 nonUniformScale2DMatrix = Mat44::CreateNonUniformScale2D(nonUniformScaleXY);
	Append(nonUniformScale2DMatrix);
}

void Mat44::AppendScaleNonUniform3D(Vec3 const& nonUniformScaleXYZ)
{
	Mat44 nonUniformScale3DMatrix = Mat44::CreateNonUniformScale3D(nonUniformScaleXYZ);
	Append(nonUniformScale3DMatrix);
}

//--------------------------------------------------------------------------------------------
void Mat44::Transpose()
{
	//swap along diagonal
	Vec4 iBasisCopy = GetIBasis4D();
	Vec4 jBasisCopy = GetJBasis4D();
	Vec4 kBasisCopy = GetKBasis4D();
	Vec4 translationCopy = GetTranslation4D();

	m_values[ Iy ] = jBasisCopy.x;
	m_values[ Iz ] = kBasisCopy.x;
	m_values[ Iw ] = translationCopy.x;

	m_values[ Jx ] = iBasisCopy.y;
	m_values[ Jz ] = kBasisCopy.y;
	m_values[ Jw ] = translationCopy.y;

	m_values[ Kx ] = iBasisCopy.z;
	m_values[ Ky ] = jBasisCopy.z;
	m_values[ Kw ] = translationCopy.z;

	m_values[ Tx ] = iBasisCopy.w;
	m_values[ Ty ] = jBasisCopy.w;
	m_values[ Tz ] = kBasisCopy.w;
}

//--------------------------------------------------------------------------------------------
void Mat44::Orthonormalize_XFwd_YLeft_ZUp()
{
	Vec3 iBasis = GetIBasis3D();
	Vec3 jBasis = GetJBasis3D();
	Vec3 kBasis = GetKBasis3D();
	iBasis.Normalize();

	kBasis -= GetProjectedOnto3D( kBasis, iBasis );
	kBasis.Normalize();

	jBasis -= GetProjectedOnto3D( jBasis, kBasis );
	jBasis -= GetProjectedOnto3D( jBasis, iBasis );
	jBasis.Normalize();

	SetIJK3D(iBasis, jBasis, kBasis);
}

