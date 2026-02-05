#include "Game/Grid.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/AABB3.hpp"

//--------------------------------------------------------------------------------------------
Grid::Grid()
{
	AddVertsForGrid();
}

//--------------------------------------------------------------------------------------------
Grid::~Grid()
{

}

//--------------------------------------------------------------------------------------------
void Grid::Render() const
{
	g_theRenderer->BindShader(nullptr);
	g_theRenderer->SetModelColor(Rgba8::WHITE);
	g_theRenderer->SetModelMatrix(Mat44());
	g_theRenderer->BindTexture(nullptr);
	g_theRenderer->DrawVertexArray(m_gridVerts);
}

//--------------------------------------------------------------------------------------------
void Grid::AddVertsForGrid()
{
	Rgba8 runningDownYColor = Rgba8(173, 49, 0, 255);
	Rgba8 runningDownXColor = Rgba8(80, 125, 49, 255);
	Rgba8 baseColor = Rgba8(148, 148, 148, 255);

	constexpr float smallHalfThickness = .015f;
	constexpr float largeHalfThickness = .015f;

	constexpr int GRID_SIZE_X = 5;
	constexpr int GRID_SIZE_Y = 5;

	for (int x = -GRID_SIZE_X; x <= GRID_SIZE_X; x++)
	{
		AABB3 lineBounds;
		Rgba8 lineColor = runningDownXColor;
		if (x == 0)
		{
			lineBounds = AABB3( Vec3((float)x - largeHalfThickness, -(float)GRID_SIZE_Y, -smallHalfThickness), Vec3( (float)x + largeHalfThickness, (float)GRID_SIZE_Y, largeHalfThickness )  );
			lineColor = Rgba8::GREEN;
		}
		else if (x % 5 == 0)
		{
			lineBounds = AABB3( Vec3((float)x - largeHalfThickness, -(float)GRID_SIZE_Y,-smallHalfThickness), Vec3((float)x + largeHalfThickness, (float)GRID_SIZE_Y, largeHalfThickness));
		}
		else
		{
			lineColor = baseColor;
			lineBounds = AABB3(Vec3((float)x - smallHalfThickness,-(float)GRID_SIZE_Y, -smallHalfThickness),Vec3((float)x + smallHalfThickness,(float)GRID_SIZE_Y, smallHalfThickness));
		}
		AddVertsForAABB3D(m_gridVerts, lineBounds, lineColor);
	}

	for (int y = -GRID_SIZE_Y; y <= GRID_SIZE_Y; y++)
	{
		AABB3 lineBounds;
		Rgba8 lineColor = runningDownYColor;

		if(y == 0)
		{
			lineBounds = AABB3( Vec3(-(float)GRID_SIZE_X, (float)y - largeHalfThickness, -smallHalfThickness), Vec3((float)GRID_SIZE_X, (float)y + largeHalfThickness, largeHalfThickness) );
			lineColor = Rgba8::RED;
		}
		else if (y % 5 == 0)
		{
			lineBounds = AABB3(Vec3(-(float)GRID_SIZE_X, (float)y - largeHalfThickness, -smallHalfThickness), Vec3((float)GRID_SIZE_X, (float)y + largeHalfThickness, largeHalfThickness));
		}
		else
		{
			lineColor = baseColor;
			lineBounds = AABB3(Vec3(-(float)GRID_SIZE_X,(float)y - smallHalfThickness,-smallHalfThickness),Vec3((float)GRID_SIZE_X,(float)y + smallHalfThickness,smallHalfThickness));
		}
		AddVertsForAABB3D(m_gridVerts, lineBounds, lineColor);
	}
}
