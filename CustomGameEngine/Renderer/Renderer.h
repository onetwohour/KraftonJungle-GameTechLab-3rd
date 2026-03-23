#pragma once

#include "ConstantBuffer.h"
#include "Level.h"
#include "Math/Matrix.h"
#include "VertexSimple.h"
#include <d3d11.h>
#include "EngineTypes.h"
#include "Math/Color.h"
#include "DynamicFontAtlas.h"

enum class EViewMode : uint32
{
	Lit = 0,
	Unlit = 1,
	Wireframe = 2,
	Normals = 3,
	Depth = 4
};

struct EditorConfig;

class URenderer {
public:
	TComPtr<ID3D11Device> Device = nullptr;
	TComPtr<ID3D11DeviceContext> DeviceContext = nullptr;
	TComPtr<IDXGISwapChain> SwapChain = nullptr;

	TComPtr<ID3D11Texture2D> FrameBuffer = nullptr;
	TComPtr<ID3D11RenderTargetView> FrameBufferRTV = nullptr;
	TComPtr<ID3D11Texture2D> DepthStencilBuffer = nullptr;
	TComPtr<ID3D11DepthStencilView> DepthStencilView = nullptr;

	TComPtr<ID3D11RasterizerState> RasterizerState = nullptr;
	TComPtr<ID3D11RasterizerState> RasterizerStateNoCull = nullptr;
	TComPtr<ID3D11RasterizerState> RasterizerStateWireframe = nullptr;
	TComPtr<ID3D11RasterizerState> RasterizerStateWireframeNoCull = nullptr;

	TComPtr<ID3D11DepthStencilState> DepthStencilState = nullptr;
	TComPtr<ID3D11DepthStencilState> DepthStencilStateNoWrite = nullptr;
	TComPtr<ID3D11DepthStencilState> DepthStencilStateNoDepth = nullptr;

	TComPtr<ID3D11ShaderResourceView> FontAtlasSRV = nullptr;
	TComPtr<ID3D11SamplerState> FontSampler = nullptr;

	TComPtr<ID3D11BlendState> BlendState = nullptr;
	TComPtr<ID3D11BlendState> BlendStateAlpha = nullptr;

	FLOAT ClearColor[4] = { 0.025f, 0.025f, 0.025f, 1.0f };
	D3D11_VIEWPORT ViewportInfo;

public:
	void Create(HWND hWindow, int32 InitWidth, int32 InitHeight);
	void CreateDeviceAndSwapChain(HWND hWindow, int32 InitWidth, int32 InitHeight);
	void CreateFrameBuffer();
	void CreateRasterizerState();
	void CreateDepthStencilState();
	void CreateBlendState();
	void CreateConstantBuffer();
	void CreateFontResources();

	void ReleaseDeviceAndSwapChain();
	void ReleaseFrameBuffer();
	void ReleaseRasterizerState();
	void ReleaseDepthStencilState();
	void ReleaseBlendState();
	void ReleaseConstantBuffer();
	void ReleaseFontResources();
	void Release();

	void SwapBuffer();
	void OnResize(int32 Width, int32 Height);

public:

	void Prepare();


public:
	struct FFrameConstant
	{
		FMatrix View;
		FMatrix Projection;
	};
	struct FObjectConstant
	{
		FMatrix World;
		FColor Color;
		uint32 bIsSelected;
		uint32 ViewMode;
		float Padding[2];
	};
	struct FGridConstant
	{
		float CameraPos[3];
		float GridRadius;
	};
	struct FSubUVConstant
	{
		float UVOffset[2];
		float UVScale[2];
	};

	FConstantBuffer FrameConstantBuffer; //View Proj
	FConstantBuffer ObjectConstantBuffer; //World
	FConstantBuffer FGridConstantBuffer;
	FConstantBuffer SubUVConstantBuffer;


public:
	void SetRenderCamera(class UCameraComponent* camera);
	void Render();
	void RenderGrid(ID3D11VertexShader* VertexShader, ID3D11PixelShader* PixelShader);
	//void RenderLineBatch(class ULineBatchComponent* Batcher);
	int GetViewMode() const { return ViewModeIndex;  }
	void SetViewMode(int InIndex) 
	{ 
		ViewModeIndex = InIndex; 
		ViewMode = (EViewMode)InIndex;
	}
	FLevel drawLevel;

public:
	FDynamicFontAtlas FontAtlas;

	void SetShowFlag(EShowFlag flag, bool bShow)
	{
		if (bShow) CurrentShowFlags |= (uint32)flag;
		else CurrentShowFlags &= ~(uint32)flag;
	}

	uint32* GetShowFlagsPtr() { return &CurrentShowFlags; }
	uint32 GetShowFlags() const { return CurrentShowFlags; }

	void ApplyConfig(const EditorConfig& config);
	void GatherConfig(EditorConfig& config);

	float GridRadius = 500.0f;
	float gridSize = 10.0f;


private:
	int ViewModeIndex;
	EViewMode ViewMode = EViewMode::Lit;
	
	UCameraComponent* renderCamera = nullptr;
	uint32 CurrentShowFlags = (uint32)EShowFlag::All;
};
