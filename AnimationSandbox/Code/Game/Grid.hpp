#pragma once
#include "Engine/Core/VertexUtils.hpp"

//--------------------------------------------------------------------------------------------
class Grid
{
public:
	Grid();
	~Grid();

	void Render() const;

private:
	void AddVertsForGrid();

public:
	VertexArray m_gridVerts;
};
