#include "Engine/Renderer/CPUMesh.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Math/Vec3.hpp"
#include <stdio.h>

//--------------------------------------------------------------------------------------------
CPUMesh::CPUMesh()
{

}

//--------------------------------------------------------------------------------------------
CPUMesh::~CPUMesh()
{

}

//--------------------------------------------------------------------------------------------
bool CPUMesh::ImportFromOBJFile(char const* filename, ImportOptions const& options)
{
	//#ToDo error check the filename file extension
	std::string fileAsString;

	m_verts.clear();
	m_indices.clear();

	FileReadToString(fileAsString, filename);
	Strings fileLines = SplitStringOnDelimiter(fileAsString, '\n');

	std::vector<Vec3> positions;
	std::vector<Vec3> normals;
	std::vector<Vec2> uvs;

	for (size_t i = 0; i < fileLines.size(); i++)
	{
		Strings lineItems = SplitStringOnDelimiter(fileLines[i], ' ');
		
		//positions
		if (lineItems[0] == "v")
		{
			Strings positionsAsStrings;
			//add two because there is an additional space between the "v" and the first position
			//consider accounting for this in a different way in the future
			positionsAsStrings.assign(lineItems.begin() + 2, lineItems.end());
			ParsePositions(positions, positionsAsStrings);
		}
		//normals
		else if (lineItems[0] == "vn")
		{
			Strings normalsAsStrings;
			normalsAsStrings.assign(lineItems.begin() + 1, lineItems.end());
			ParseNormals(normals, normalsAsStrings);
		}
		//uvs
		else if (lineItems[0] == "vt")
		{
			Strings uvsAsStrings;
			uvsAsStrings.assign(lineItems.begin() + 1, lineItems.end());
			ParseUvs(uvs, uvsAsStrings, options.m_invertV);
		}
		//faces
		else if (lineItems[0] == "f")
		{
			ParseFace(positions, uvs, normals, lineItems, options.m_reverseWind);
		}
	}

	ApplyTransformAndScale(options.m_transform, options.m_scale);

	return true;
}

//--------------------------------------------------------------------------------------------
bool CPUMesh::Save(char const* filename)
{
	FILE* fp;
	errno_t err = fopen_s(&fp, filename, "wb");
	if (err != 0)
	{
		//error
		return false;
	}

	uint32_t numVerts = (uint32_t)m_verts.size();
	uint32_t numIndexes = (uint32_t)m_indices.size();

	//write out vert data
	fwrite(&numVerts, sizeof(uint32_t), 1, fp);
	fwrite(m_verts.data(), sizeof(Vertex_PNCU), numVerts, fp);
	//write out index data
	fwrite(&numIndexes, sizeof(uint32_t), 1, fp);
	fwrite(m_indices.data(), sizeof(unsigned int), numIndexes, fp);

	err = fclose(fp);
	if (err)
	{
		//error
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------------------
bool CPUMesh::Load(char const* filename)
{
	m_verts.clear();
	m_indices.clear();

	FILE* fp;
	errno_t err = fopen_s(&fp, filename, "rb");
	if (err != 0)
	{
		//error
		return false;
	}

	uint32_t numVerts;
	uint32_t numIndexes;
	fread(&numVerts, sizeof(uint32_t), 1, fp);
	m_verts.resize(numVerts);

	fread(m_verts.data(), sizeof(Vertex_PNCU), numVerts, fp);

	fread(&numIndexes,sizeof(uint32_t), 1, fp);
	m_indices.resize(numIndexes);
	fread(m_indices.data(), sizeof(unsigned int), numIndexes, fp);

	err = fclose(fp);
	if (err != 0)
	{
		//error
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------------------
void CPUMesh::ParsePositions(std::vector<Vec3>& positions, Strings const& positionsAsStrings) const
{
	Vec3 newPosition;
	newPosition.SetFromStrings(positionsAsStrings);
	positions.push_back(newPosition);
}

//--------------------------------------------------------------------------------------------
void CPUMesh::ParseNormals(std::vector<Vec3>& normals,Strings const& normalsAsStrings) const
{
	Vec3 newNormal;
	newNormal.SetFromStrings(normalsAsStrings);
	normals.push_back(newNormal);
}

//--------------------------------------------------------------------------------------------
void CPUMesh::ParseUvs(std::vector<Vec2>& uvs, Strings const& uvsAsStrings, bool invertV) const
{
	Vec2 newUV;
	newUV.SetFromStrings(uvsAsStrings);

	if (invertV)
	{
		newUV.y = 1.f - newUV.y;
	}

	uvs.push_back(newUV);
}

//--------------------------------------------------------------------------------------------
void CPUMesh::ParseFace(std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals, Strings const& lineItems, bool reverseWind)
{
	//lineItems looks like "f" "v1/vt1/vn1" "v2/vt2/vn2" "v3/vt3/vn3" "\r"
	int numVertsToAdd = (int)lineItems.size() - 2; // 3 for tirangle, 4 for quad
	int numTriangles = numVertsToAdd - 2;
	int startIndex = (int)m_verts.size();
	//add verts
	for (int i = 1; i < (int)lineItems.size() - 1; i++)
	{
		AddVert(lineItems[i], positions, uvs, normals);
	}

	//add indicies
	AddIndexes(startIndex, numTriangles, reverseWind);
}

//--------------------------------------------------------------------------------------------
void CPUMesh::AddVert(std::string const& faceVert,std::vector<Vec3> const& positions,std::vector<Vec2> const& uvs,std::vector<Vec3> const& normals)
{
	Strings indexes = SplitStringOnDelimiter(faceVert, '/');
	int posIdx = atoi(indexes[0].c_str()) - 1;
	int uvIdx = atoi(indexes[1].c_str()) - 1;
	int normalIdx = atoi(indexes[2].c_str()) - 1;

	m_verts.emplace_back(positions[posIdx], normals[normalIdx], Rgba8::LIGHT_GREY, uvs[uvIdx]);
}

//--------------------------------------------------------------------------------------------
void CPUMesh::AddIndexes(int startIndex, int numTriangles, bool reverseWind)
{
	m_indices.push_back(startIndex);
	if (reverseWind)
	{
		m_indices.push_back(startIndex + 2);
		m_indices.push_back(startIndex + 1);
	}
	else
	{
		m_indices.push_back(startIndex + 1);
		m_indices.push_back(startIndex + 2);
	}

	if (numTriangles == 2)
	{
		m_indices.push_back(startIndex);
		if (reverseWind)
		{
			m_indices.push_back(startIndex + 3);
			m_indices.push_back(startIndex + 2);
		}
		else
		{
			m_indices.push_back(startIndex + 2);
			m_indices.push_back(startIndex + 3);
		}
	}
}

//--------------------------------------------------------------------------------------------
void CPUMesh::ApplyTransformAndScale(Mat44 const& transform, float scale)
{
	TransformVertexArray3D(m_verts, transform.GetOrthonormalInverse());

	Mat44 scaleMat = Mat44::CreateUniformScale3D(scale);
	for (int i = 0; i < (int)m_verts.size(); i++)
	{
		m_verts[i].m_position = scaleMat.TransformPosition3D(m_verts[i].m_position);
	}
}

