#pragma once

#include<d3d11.h>
#pragma comment(lib,"d3d11.lib")
#define DX_SAFE_RELEASE(x) {if(x){(x)->Release();(x)=nullptr;}}

#include"Triangle.h"

struct Shader
{
	Shader() {}
	~Shader() {
		DX_SAFE_RELEASE(pVertexShader);
		DX_SAFE_RELEASE(pPixelShader);
		DX_SAFE_RELEASE(pInputLayout);
	}

	ID3D11VertexShader* pVertexShader = nullptr;
	ID3D11PixelShader* pPixelShader = nullptr;
	ID3D11InputLayout* pInputLayout = nullptr;
};

class Renderer
{
public:
	Renderer() {};
	~Renderer() {};

	bool Initialize(HWND hWindow);

	bool CompileShader(const WCHAR* vsPath, const WCHAR* psPath, Shader& outShader);

	void Terminate();

	void Draw();

	void Swap();

	ID3D11Device* GetDevice() { return pD3DDevice_; }
	ID3D11DeviceContext* GetDeviceContext() { return pImmediateContext_; }

private:
	bool initDeviceAndSwapChain(HWND hWindow);
	bool initBackBuffer();
	bool initDepthStencilAndView();

private:
	//	機能レベルの配列
	static const UINT FEATURE_LEVELS_NUM = 4;
	D3D_FEATURE_LEVEL pFeatureLevels_[FEATURE_LEVELS_NUM] = 
	{D3D_FEATURE_LEVEL_11_1,D3D_FEATURE_LEVEL_11_0,
	D3D_FEATURE_LEVEL_10_1,D3D_FEATURE_LEVEL_10_0};
	//	デバイス作成時に返される機能レベル
	D3D_FEATURE_LEVEL featureLevelsSupported_;

	//	デバイス
	ID3D11Device*				pD3DDevice_ = nullptr;
	//	デバイスコンテキスト
	ID3D11DeviceContext*		pImmediateContext_ = nullptr;
	//	スワップチェイン
	IDXGISwapChain*				pSwapChain_ = nullptr;

	//	震度／ステンシルテクスチャを受け取る変数
	ID3D11Texture2D* g_pDepthStencil;
	//	深度/ステンシルビュー
	ID3D11DepthStencilView* g_pDepthStencilView;


	//	描画ターゲットビュー
	ID3D11RenderTargetView*		pRenderTargetView_ = nullptr;
	//	ビューポート
	D3D11_VIEWPORT				viewPort_[1];

	UINT backBufferNum_ = 3;
	UINT screenWidth_ = 0;
	UINT screenHeight_ = 0;

	Shader DefaultShader;

	ID3DBlob* pBlobVS = NULL;	//	頂点シェーダ
	ID3DBlob* pBlobGS = NULL;	//	ジオメトリシェーダ
	ID3DBlob* pBlobPS = NULL;	//	ピクセルシェーダ
	//	各シェーダのコードをコンパイル
	bool CompileShader(const WCHAR* vsPath, const WCHAR* psPath, Shader& outShader);
};

