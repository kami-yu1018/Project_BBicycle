#include "pch.h"
#include "Cube.h"
#include"Renderer.h"
#include<DirectXMath.h>

void Cube::BufferUpdate(Renderer& renderer)
{
	float aspect = static_cast<float>(renderer.GetScreenWidth())
		/ static_cast<float>(renderer.GetScreenHeight());

	//	定数バッファ１を更新
	//	射影変更行列
	DirectX::XMMATRIX mat = DirectX::XMMatrixPerspectiveFovLH(
		DirectX::XMConvertToRadians(10.0f),
		aspect,
		1.0f,
		20.0f
	);
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&g_cbNeverChanges.Projection, mat);
}