#pragma once
#include"pch.h"

struct cbNeverChanges
{
	DirectX::XMFLOAT4X4 Projection;
};
struct cbChangesEveryFrame
{
	DirectX::XMFLOAT4X4 View;
};
struct cbChangesEveryObject
{
	DirectX::XMFLOAT4X4 World;
};

class Cube
{
private:
	cbNeverChanges g_cbNeverChanges;
	cbChangesEveryFrame g_cbChangesEveryFrame;
	cbChangesEveryObject g_cbChangesEveryObject;
public:

	void BufferUpdate(Renderer& renderer);
};

