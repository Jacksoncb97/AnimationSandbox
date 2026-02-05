#pragma once
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Vertex_PCU.hpp"

//--------------------------------------------------------------------------------------------
struct ImportOptions
{
	Mat44 m_transform;
	float m_scale = 1.0f;
	bool m_reverseWind = false;
	bool m_invertV = false;
};

//--------------------------------------------------------------------------------------------
class CPUMesh
{
public:
	CPUMesh();
	~CPUMesh();

	bool ImportFromOBJFile( char const* filename, ImportOptions const& options );
	bool Save(char const* filename);
	bool Load(char const* filename);

private:
	void ParsePositions(std::vector<Vec3>& positions, Strings const& positionsAsStrings) const;
	void ParseNormals(std::vector<Vec3>& normals, Strings const& normalsAsStrings) const;
	void ParseUvs(std::vector<Vec2>& uvs, Strings const& uvsAsStrings, bool invertV) const;
	void ParseFace(std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, 
					std::vector<Vec3> const& normals, Strings const& lineItems, bool reverseWind);
	void AddVert(std::string const& faceVert, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, 
					std::vector<Vec3> const& normals);
	void AddIndexes(int startIndex, int numTriangles, bool reverseWind);

	void ApplyTransformAndScale(Mat44 const& transform, float scale);

public:
	std::vector<Vertex_PNCU> m_verts;
	IndexArray m_indices;
};
