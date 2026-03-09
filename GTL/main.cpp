#include <windows.h>

#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler.lib")

#include <d3d11.h>
#include <d3dcompiler.h>

#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

struct FVertexSimple
{
	float x, y, z;
	float r, g, b, a;
};

struct FVector
{
	float x, y, z;
	FVector(float _x = 0, float _y = 0, float _z = 0) : x(_x), y(_y), z(_z) {}
};

struct FVector4
{
	float x, y, z, w;
	FVector4(float _x = 0, float _y = 0, float _z = 0, float _w = 0) : x(_x), y(_y), z(_z), w(_w) {}
};

struct FWorldBounds
{
	float left, right, top, bottom;
};

#include "Sphere.h"

FVertexSimple triangle_vetices[] =
{
	{  0.0f,  1.0f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f }, // Top vertex (red)
	{  1.0f, -1.0f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f }, // Bottom-right vertex (green)
	{ -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, 1.0f, 1.0f }  // Bottom-left vertex (blue)
};

FVertexSimple cube_vertices[] =
{
	// Front face (Z+)
	{ -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f }, // Bottom-left (red)
	{ -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 1.0f }, // Top-left (yellow)
	{  0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f }, // Bottom-right (green)
	{ -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 1.0f }, // Top-left (yellow)
	{  0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f, 1.0f }, // Top-right (blue)
	{  0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f }, // Bottom-right (green)

	// Back face (Z-)
	{ -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f, 1.0f }, // Bottom-left (cyan)
	{  0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f, 1.0f }, // Bottom-right (magenta)
	{ -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 1.0f }, // Top-left (blue)
	{ -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 1.0f }, // Top-left (blue)
	{  0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f, 1.0f }, // Bottom-right (magenta)
	{  0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f, 1.0f }, // Top-right (yellow)

	// Left face (X-)
	{ -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f, 1.0f }, // Bottom-left (purple)
	{ -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 1.0f }, // Top-left (blue)
	{ -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f }, // Bottom-right (green)
	{ -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f, 1.0f }, // Top-left (blue)
	{ -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 1.0f }, // Top-right (yellow)
	{ -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f }, // Bottom-right (green)

	// Right face (X+)
	{  0.5f, -0.5f, -0.5f,  1.0f, 0.5f, 0.0f, 1.0f }, // Bottom-left (orange)
	{  0.5f, -0.5f,  0.5f,  0.5f, 0.5f, 0.5f, 1.0f }, // Bottom-right (gray)
	{  0.5f,  0.5f, -0.5f,  0.5f, 0.0f, 0.5f, 1.0f }, // Top-left (purple)
	{  0.5f,  0.5f, -0.5f,  0.5f, 0.0f, 0.5f, 1.0f }, // Top-left (purple)
	{  0.5f, -0.5f,  0.5f,  0.5f, 0.5f, 0.5f, 1.0f }, // Bottom-right (gray)
	{  0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.5f, 1.0f }, // Top-right (dark blue)

	// Top face (Y+)
	{ -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.5f, 1.0f }, // Bottom-left (light green)
	{ -0.5f,  0.5f,  0.5f,  0.0f, 0.5f, 1.0f, 1.0f }, // Top-left (cyan)
	{  0.5f,  0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f }, // Bottom-right (white)
	{ -0.5f,  0.5f,  0.5f,  0.0f, 0.5f, 1.0f, 1.0f }, // Top-left (cyan)
	{  0.5f,  0.5f,  0.5f,  0.5f, 0.5f, 0.0f, 1.0f }, // Top-right (brown)
	{  0.5f,  0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f }, // Bottom-right (white)

	// Bottom face (Y-)
	{ -0.5f, -0.5f, -0.5f,  0.5f, 0.5f, 0.0f, 1.0f }, // Bottom-left (brown)
	{ -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f }, // Top-left (red)
	{  0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.5f, 1.0f }, // Bottom-right (purple)
	{ -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 1.0f }, // Top-left (red)
	{  0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 1.0f }, // Top-right (green)
	{  0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.5f, 1.0f }, // Bottom-right (purple)
};

const float GRAVITY = 9.8f / 1000.0f;
static constexpr int MAX_BALLS = 256; // For Constant Buffer. Not for real limit.

class URenderer
{
public:
	ID3D11Device* Device = nullptr;
	ID3D11DeviceContext* DeviceContext = nullptr;
	IDXGISwapChain* SwapChain = nullptr;

	ID3D11Texture2D* FrameBuffer = nullptr;
	ID3D11RenderTargetView* FrameBufferRTV = nullptr;
	ID3D11RasterizerState* RasterizerState = nullptr;
	ID3D11Buffer* ConstantBuffer = nullptr;

	FLOAT ClearColor[4] = { 0.025f, 0.025f, 0.025f, 1.0f };
	D3D11_VIEWPORT ViewportInfo;

	ID3D11VertexShader* SimpleVertexShader;
	ID3D11PixelShader* SimplePixelShader;
	ID3D11InputLayout* SimpleInputLayout;
	unsigned int Stride;

public:
	void Create(HWND hWindow)
	{
		CreateDeviceAndSwapChain(hWindow);

		CreateFrameBuffer();

		CreateRasterizerState();

	}

	void CreateDeviceAndSwapChain(HWND hWindow)
	{
		D3D_FEATURE_LEVEL featurelevels[] = { D3D_FEATURE_LEVEL_11_0 };

		DXGI_SWAP_CHAIN_DESC swapchaindesc = { };
		swapchaindesc.BufferDesc.Width = 0;
		swapchaindesc.BufferDesc.Height = 0;
		swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		swapchaindesc.SampleDesc.Count = 1;
		swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		swapchaindesc.BufferCount = 2;
		swapchaindesc.OutputWindow = hWindow;
		swapchaindesc.Windowed = TRUE;
		swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

		D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG, featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION, &swapchaindesc, &SwapChain, &Device, nullptr, &DeviceContext);

		SwapChain->GetDesc(&swapchaindesc);

		ViewportInfo = { 0.0f, 0.0f, (float)swapchaindesc.BufferDesc.Width, (float)swapchaindesc.BufferDesc.Height, 0.0f, 1.0f };
	}

	void ReleaseDeviceAndSwapChain()
	{
		if (DeviceContext)
		{
			DeviceContext->Flush();
		}

		if (SwapChain)
		{
			SwapChain->Release();
			SwapChain = nullptr;
		}

		if (Device)
		{
			Device->Release();
			Device = nullptr;
		}

		if (DeviceContext)
		{
			DeviceContext->Release();
			DeviceContext = nullptr;
		}
	}

	void CreateFrameBuffer()
	{
		SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&FrameBuffer);

		D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
		framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
		framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

		Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
	}

	void ReleaseFrameBuffer()
	{
		if (FrameBuffer)
		{
			FrameBuffer->Release();
			FrameBuffer = nullptr;
		}

		if (FrameBufferRTV)
		{
			FrameBufferRTV->Release();
			FrameBufferRTV = nullptr;
		}
	}

	void CreateRasterizerState()
	{
		D3D11_RASTERIZER_DESC rasterizerdesc = {};
		rasterizerdesc.FillMode = D3D11_FILL_SOLID;
		rasterizerdesc.CullMode = D3D11_CULL_BACK;

		Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
	}

	void ReleaseRasterizerState()
	{
		if (RasterizerState)
		{
			RasterizerState->Release();
			RasterizerState = nullptr;
		}
	}

	void CreateShader()
	{
		ID3DBlob* vertexshaderCSO;
		ID3DBlob* pixelshaderCSO;
		ID3DBlob* errorBlob = nullptr;

		D3DCompileFromFile(L"ShaderW0.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0, &vertexshaderCSO, &errorBlob);

		Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), nullptr, &SimpleVertexShader);

		D3DCompileFromFile(L"ShaderW0.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0, &pixelshaderCSO, nullptr);

		Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(), nullptr, &SimplePixelShader);

		D3D11_INPUT_ELEMENT_DESC layout[] =
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};

		Device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &SimpleInputLayout);

		Stride = sizeof(FVertexSimple);

		vertexshaderCSO->Release();
		pixelshaderCSO->Release();
	}

	void ReleaseShader()
	{
		if (SimpleInputLayout)
		{
			SimpleInputLayout->Release();
			SimpleInputLayout = nullptr;
		}

		if (SimplePixelShader)
		{
			SimplePixelShader->Release();
			SimplePixelShader = nullptr;
		}

		if (SimpleVertexShader)
		{
			SimpleVertexShader->Release();
			SimpleVertexShader = nullptr;
		}
	}

	void Release()
	{
		RasterizerState->Release();

		DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

		ReleaseFrameBuffer();
		ReleaseDeviceAndSwapChain();
	}

	void SwapBuffer()
	{
		SwapChain->Present(1, 0);
	}

	void Prepare()
	{
		DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);
		DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		DeviceContext->RSSetViewports(1, &ViewportInfo);
		DeviceContext->RSSetState(RasterizerState);
		DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
		DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	}

	void PrepareShader()
	{
		DeviceContext->VSSetShader(SimpleVertexShader, nullptr, 0);
		DeviceContext->PSSetShader(SimplePixelShader, nullptr, 0);
		DeviceContext->IASetInputLayout(SimpleInputLayout);

		if (ConstantBuffer)
		{
			DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
		}
	}

	void RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices)
	{
		UINT offset = 0;
		DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);
		DeviceContext->Draw(numVertices, 0);
	}

	void RenderPrimitiveInstanced(ID3D11Buffer* pBuffer, UINT numVertices, UINT instanceCount)
	{
		UINT offset = 0;
		DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);
		DeviceContext->DrawInstanced(numVertices, instanceCount, 0, 0);
	}

	ID3D11Buffer* CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth)
	{
		D3D11_BUFFER_DESC vertexbufferdesc = {};
		vertexbufferdesc.ByteWidth = byteWidth;
		vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE;
		vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

		D3D11_SUBRESOURCE_DATA vertexbufferSRD = { vertices };

		ID3D11Buffer* vertexBuffer;

		Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &vertexBuffer);

		return vertexBuffer;
	}

	void ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer)
	{
		vertexBuffer->Release();
	}

	struct  FConstants
	{
		FVector4 PosRadius[MAX_BALLS];
		FVector4 Angle[MAX_BALLS];
		int Count;
		float Pad[3];
	};

	void CreateConstantBuffer()
	{
		D3D11_BUFFER_DESC constantbufferdesc = {};
		constantbufferdesc.ByteWidth = (sizeof(FConstants) + 0xF) & 0xFFFFFFF0;
		constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC;
		constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

		Device->CreateBuffer(&constantbufferdesc, nullptr, &ConstantBuffer);
	}

	void ReleaseConstantBuffer()
	{
		if (ConstantBuffer)
		{
			ConstantBuffer->Release();
			ConstantBuffer = nullptr;
		}
	}

	void UpdateConstant(const FVector4* PosRadius, const float* Angle, const int& Count)
	{
		if (ConstantBuffer)
		{
			D3D11_MAPPED_SUBRESOURCE constantbufferMSR;

			DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constantbufferMSR);
			FConstants* constants = (FConstants*)constantbufferMSR.pData;
			{
				const int Clip = (Count > 0 ? (Count < MAX_BALLS ? Count : MAX_BALLS) : 0);
				constants->Count = Clip;
				for (int i = 0; i < Clip; ++i)
				{
					constants->PosRadius[i] = PosRadius[i];
					constants->Angle[i].x = Angle[i];
				}
				for (int i = Clip; i < MAX_BALLS; ++i)
				{
					constants->PosRadius[i] = FVector4(0, 0, 0, 0);
					constants->Angle[i] = FVector4(0, 0, 0, 0);
				}
			}
			DeviceContext->Unmap(ConstantBuffer, 0);
		}
	}
};

class UPrimitive
{
public:
	virtual void Move(const FWorldBounds& bounds, const bool& isGravity, const bool& isAngularVelocity) = 0;
	virtual FVector4 GetPosRadius() = 0;
	virtual float GetAngle() = 0;
	virtual ~UPrimitive() = default;
};

class UBall : public UPrimitive
{
public:
	FVector Location;
	FVector Velocity;
	float Radius;
	float Mass;
	static int TotalNumBalls;

	int Index = 0;
	float Angle = 0.0f;
	float AngularVelocity = 0.0f;

public:
	UBall()
	{
		Reset();
		++TotalNumBalls;
	}

	~UBall() override
	{
		--TotalNumBalls;
	}

	void Reset()
	{
		Location.x = (float)(rand() % 2000) / 1000.0f - 1.0f;
		Location.y = (float)(rand() % 2000) / 1000.0f - 1.0f;
		Location.z = 0.0f;

		Velocity.x = ((float)(rand() % 100 - 50) * 0.001f);
		Velocity.y = ((float)(rand() % 100 - 50) * 0.001f);

		Radius = ((float)(rand() % 100) / 1000.0f + 0.001f);
		Mass = Radius * 10.0f;

		Angle = 0.0f;
		AngularVelocity = ((float)(rand() % 200 - 100)) * 0.001f;
	}

	void SetRadius(const float& size)
	{
		if (size > 0.0f) Radius = size;
	}

	static inline float Dot2(const float& ax, const float& ay, const float& bx, const float& by)
	{
		return ax * bx + ay * by;
	}

	static inline void AddCrossW_R(const float& w, const float& rx, const float& ry, float& outx, float& outy)
	{
		outx += -w * ry;
		outy += w * rx;
	}

	float GetInertia() const
	{
		return 0.5f * Mass * Radius * Radius;
	}

	void ApplyWallImpulse(const float& nx, const float& ny, const bool& enableFriction)
	{
		float v_n = Dot2(Velocity.x, Velocity.y, nx, ny);
		if (v_n >= 0.0f) return;

		float m = Mass;
		if (m <= 0.0f) return;

		float Jn = -(2.0f) * v_n * m;

		Velocity.x += (Jn / m) * nx;
		Velocity.y += (Jn / m) * ny;

		if (!enableFriction) return;

		const float mu = 0.40f;

		float tx = -ny;
		float ty = nx;

		float r = Radius;
		float I = GetInertia();
		if (I <= 0.0f) return;

		float rx = -nx * r;
		float ry = -ny * r;

		float vcx = Velocity.x;
		float vcy = Velocity.y;
		AddCrossW_R(AngularVelocity, rx, ry, vcx, vcy);

		float v_t = Dot2(vcx, vcy, tx, ty);

		float rxt = rx * ty - ry * tx;
		float k = (1.0f / m) + (rxt * rxt) / I;
		if (k <= 0.0f) return;

		float Jt = -v_t / k;

		float maxF = mu * fabsf(Jn);
		if (Jt > maxF) Jt = maxF;
		if (Jt < -maxF) Jt = -maxF;

		Velocity.x += (Jt / m) * tx;
		Velocity.y += (Jt / m) * ty;

		AngularVelocity += (Jt * rxt) / I;
	}

	void Move(const FWorldBounds& bounds, const bool& isGravity, const bool& isAngularVelocity) override
	{
		if (isGravity)
		{
			Velocity.y -= GRAVITY;
		}

		Location.x += Velocity.x;
		Location.y += Velocity.y;

		if (isAngularVelocity)
		{
			Angle += AngularVelocity;
			const float TWO_PI = 6.28318530718f;
			if (Angle > TWO_PI) Angle -= TWO_PI;
			if (Angle < 0.0f)   Angle += TWO_PI;
		}

		if (Location.x < bounds.left + Radius)
		{
			Location.x = bounds.left + Radius;
			ApplyWallImpulse(1.0f, 0.0f, isAngularVelocity);
		}
		else if (Location.x > bounds.right - Radius)
		{
			Location.x = bounds.right - Radius;
			ApplyWallImpulse(-1.0f, 0.0f, isAngularVelocity);
		}

		if (Location.y < bounds.top + Radius)
		{
			Location.y = bounds.top + Radius;
			ApplyWallImpulse(0.0f, 1.0f, isAngularVelocity);
		}
		else if (Location.y > bounds.bottom - Radius)
		{
			Location.y = bounds.bottom - Radius;
			ApplyWallImpulse(0.0f, -1.0f, isAngularVelocity);
		}
	}

	FVector4 GetPosRadius() override
	{
		return FVector4(Location.x, Location.y, Location.z, Radius);
	}

	float GetAngle() override
	{
		return isfinite(Angle) ? Angle : 0.0f;
	}
};

int UBall::TotalNumBalls = 0;

class UBallManager
{
public:
	UPrimitive** PrimitiveList = nullptr;
	unsigned int Capacity = 0;

	FVector4* PosRadius = nullptr;
	unsigned int PosRadiusCapacity = 0;

	float* Angle = nullptr;
	unsigned int AngleCapacity = 0;

	~UBallManager()
	{
		Clear();
		delete[] PrimitiveList;
		delete[] PosRadius;
		delete[] Angle;
		PrimitiveList = nullptr;
		PosRadius = nullptr;
		Angle = nullptr;
	}

	void Init(const int& InCapacity = 4)
	{
		Capacity = (InCapacity > 0) ? (unsigned int)InCapacity : 4;
		PrimitiveList = new UPrimitive * [Capacity];
		for (unsigned int i = 0; i < Capacity; ++i) PrimitiveList[i] = nullptr;
	}

	void EnsureCapacity()
	{
		if (Capacity > (unsigned int)UBall::TotalNumBalls) return;

		unsigned int NewCapacity = (Capacity ? Capacity : 4) * 2;
		UPrimitive** NewPrimitiveList = new UPrimitive * [NewCapacity];

		for (unsigned int i = 0; i < NewCapacity; ++i)
			NewPrimitiveList[i] = (i < Capacity) ? PrimitiveList[i] : nullptr;

		delete[] PrimitiveList;
		PrimitiveList = NewPrimitiveList;
		Capacity = NewCapacity;
	}

	void Create()
	{
		EnsureCapacity();
		UBall* Ball = new UBall();
		PrimitiveList[UBall::TotalNumBalls - 1] = Ball;
	}

	void Delete()
	{
		int n = UBall::TotalNumBalls;
		if (n <= 0) return;

		int index = (int)(rand() % n);
		delete PrimitiveList[index];

		int last = n - 1;
		if (index != last)
			PrimitiveList[index] = PrimitiveList[last];

		PrimitiveList[last] = nullptr;
	}

	void Clear()
	{
		int n = UBall::TotalNumBalls;
		for (int i = 0; i < n; ++i)
		{
			delete PrimitiveList[i];
			PrimitiveList[i] = nullptr;
		}
	}

	void Update(const FWorldBounds& bounds, const bool& isGravity, const bool& isAngularVelocity)
	{
		for (int i = 0; i < UBall::TotalNumBalls; ++i)
			PrimitiveList[i]->Move(bounds, isGravity, isAngularVelocity);

		const int iterations = 2;
		for (int it = 0; it < iterations; ++it)
		{
			for (int i = 0; i < UBall::TotalNumBalls; ++i)
			{
				UBall* A = (UBall*)PrimitiveList[i];
				for (int j = i + 1; j < UBall::TotalNumBalls; ++j)
				{
					UBall* B = (UBall*)PrimitiveList[j];
					ResolveBallBall(*A, *B, isAngularVelocity);
				}
			}
		}
	}

	FVector4* GetPosRadius()
	{
		int n = UBall::TotalNumBalls;
		if (n > (int)PosRadiusCapacity)
		{
			delete[] PosRadius;
			delete[] Angle;

			PosRadiusCapacity = (PosRadiusCapacity == 0) ? 4 : PosRadiusCapacity;
			while (PosRadiusCapacity < (unsigned int)n) PosRadiusCapacity *= 2;

			AngleCapacity = PosRadiusCapacity;

			PosRadius = new FVector4[PosRadiusCapacity];
			Angle = new float[AngleCapacity];
		}

		for (int i = 0; i < UBall::TotalNumBalls; ++i)
		{
			PosRadius[i] = PrimitiveList[i]->GetPosRadius();
			Angle[i] = PrimitiveList[i]->GetAngle();
		}
		return PosRadius;
	}

	const FVector4* GetPosRadiusRange(int start, int count)
	{
		if (start < 0) start = 0;
		if (count < 0) count = 0;

		int total = UBall::TotalNumBalls;
		if (start > total) start = total;
		if (start + count > total) count = total - start;

		return PosRadius + start;
	}

	const float* GetAngleRange(int start, int count)
	{
		if (start < 0) start = 0;
		if (count < 0) count = 0;

		int total = UBall::TotalNumBalls;
		if (start > total) start = total;
		if (start + count > total) count = total - start;

		return Angle + start;
	}

	static inline float Dot2(const float& ax, const float& ay, const float& bx, const float& by)
	{
		return ax * bx + ay * by;
	}

	static inline void AddCrossW_R(const float& w, const float& rx, const float& ry, float& outx, float& outy)
	{
		outx += -w * ry;
		outy += w * rx;
	}

	void ResolveBallBall(UBall& A, UBall& B, const bool& enableFriction)
	{
		float dx = B.Location.x - A.Location.x;
		float dy = B.Location.y - A.Location.y;

		float rsum = A.Radius + B.Radius;
		float dist2 = dx * dx + dy * dy;

		if (dist2 <= 0.0f)
		{
			dx = 1e-4f; dy = 0.0f;
			dist2 = dx * dx + dy * dy;
		}

		if (dist2 > rsum * rsum) return;

		float dist = sqrtf(dist2);
		float nx = dx / dist;
		float ny = dy / dist;

		float penetration = rsum - dist;

		float invMassA = (A.Mass > 0.0f) ? (1.0f / A.Mass) : 0.0f;
		float invMassB = (B.Mass > 0.0f) ? (1.0f / B.Mass) : 0.0f;
		float invMassSum = invMassA + invMassB;

		if (invMassSum > 0.0f)
		{
			const float percent = 0.8f;
			const float slop = 0.0001f;
			float corrMag = percent * fmaxf(penetration - slop, 0.0f) / invMassSum;

			A.Location.x -= corrMag * invMassA * nx;
			A.Location.y -= corrMag * invMassA * ny;
			B.Location.x += corrMag * invMassB * nx;
			B.Location.y += corrMag * invMassB * ny;
		}

		float vAx = A.Velocity.x;
		float vAy = A.Velocity.y;
		float vBx = B.Velocity.x;
		float vBy = B.Velocity.y;

		float rAx = nx * A.Radius;
		float rAy = ny * A.Radius;
		float rBx = -nx * B.Radius;
		float rBy = -ny * B.Radius;

		float IA = 0.0f;
		float IB = 0.0f;

		if (enableFriction)
		{
			IA = A.GetInertia();
			IB = B.GetInertia();
			if (IA > 0.0f) AddCrossW_R(A.AngularVelocity, rAx, rAy, vAx, vAy);
			if (IB > 0.0f) AddCrossW_R(B.AngularVelocity, rBx, rBy, vBx, vBy);
		}

		float rvx = vBx - vAx;
		float rvy = vBy - vAy;

		float velAlongNormal = Dot2(rvx, rvy, nx, ny);
		if (velAlongNormal > 0.0f) return;
		if (invMassSum <= 0.0f) return;

		float kN = invMassSum;
		float rAxn = 0.0f;
		float rBxn = 0.0f;

		if (enableFriction)
		{
			rAxn = rAx * ny - rAy * nx;
			rBxn = rBx * ny - rBy * nx;
			if (IA > 0.0f) kN += (rAxn * rAxn) / IA;
			if (IB > 0.0f) kN += (rBxn * rBxn) / IB;
		}

		if (kN <= 0.0f) return;

		float Jn = -(2.0f) * velAlongNormal;
		Jn /= kN;

		float impNx = Jn * nx;
		float impNy = Jn * ny;

		A.Velocity.x -= impNx * invMassA;
		A.Velocity.y -= impNy * invMassA;
		B.Velocity.x += impNx * invMassB;
		B.Velocity.y += impNy * invMassB;

		if (enableFriction)
		{
			if (IA > 0.0f) A.AngularVelocity -= (Jn * rAxn) / IA;
			if (IB > 0.0f) B.AngularVelocity += (Jn * rBxn) / IB;
		}

		if (!enableFriction) return;

		const float mu = 0.30f;

		float tx = -ny;
		float ty = nx;

		vAx = A.Velocity.x;
		vAy = A.Velocity.y;
		vBx = B.Velocity.x;
		vBy = B.Velocity.y;

		if (IA > 0.0f) AddCrossW_R(A.AngularVelocity, rAx, rAy, vAx, vAy);
		if (IB > 0.0f) AddCrossW_R(B.AngularVelocity, rBx, rBy, vBx, vBy);

		rvx = vBx - vAx;
		rvy = vBy - vAy;

		float vt = Dot2(rvx, rvy, tx, ty);

		float kT = invMassSum;
		float rAxt = rAx * ty - rAy * tx;
		float rBxt = rBx * ty - rBy * tx;

		if (IA > 0.0f) kT += (rAxt * rAxt) / IA;
		if (IB > 0.0f) kT += (rBxt * rBxt) / IB;

		if (kT <= 0.0f) return;

		float Jt = -vt / kT;

		float maxF = mu * fabsf(Jn);
		if (Jt > maxF) Jt = maxF;
		if (Jt < -maxF) Jt = -maxF;

		float impTx = Jt * tx;
		float impTy = Jt * ty;

		A.Velocity.x -= impTx * invMassA;
		A.Velocity.y -= impTy * invMassA;
		B.Velocity.x += impTx * invMassB;
		B.Velocity.y += impTy * invMassB;

		if (IA > 0.0f) A.AngularVelocity -= (Jt * rAxt) / IA;
		if (IB > 0.0f) B.AngularVelocity += (Jt * rBxt) / IB;
	}
};

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
	{
		return true;
	}

	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}

	return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	WCHAR WindowClass[] = L"JungleWindowClass";
	WCHAR Title[] = L"Game Tech Lab";
	WNDCLASSW wndclass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };

	RegisterClassW(&wndclass);

	HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1024, 1024, nullptr, nullptr, hInstance, nullptr);

	URenderer renderer;

	renderer.Create(hWnd);
	renderer.CreateShader();
	renderer.CreateConstantBuffer();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGui_ImplWin32_Init((void*)hWnd);
	ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

	UINT numVerticesSphere = sizeof(sphere_vertices) / sizeof(FVertexSimple);

	ID3D11Buffer* vertexBufferSphere = renderer.CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));

	UBallManager bBallManager;

	bBallManager.Init();
	bBallManager.Create();

	bool bIsExit = false;

	FWorldBounds bounds = { -1.0f, 1.0f, -1.0f, 1.0f };

	bool bBallGravity = true;
	bool bBallAngulerVelocity = false;

	const int targetFPS = 30;
	const double targetFrameTime = 1000.0 / targetFPS;

	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);

	LARGE_INTEGER startTime, endTime;
	double elapsedTime = 0.0;

	while (!bIsExit)
	{
		QueryPerformanceCounter(&startTime);
		MSG msg;
		static int TargetBallCount = 1;

		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);

			if (msg.message == WM_QUIT)
			{
				bIsExit = true;
				break;
			}
			else if (msg.message == WM_KEYDOWN)
			{
				if (msg.wParam == VK_OEM_PLUS || msg.wParam == VK_ADD)
				{
					++TargetBallCount;
				}
				if (msg.wParam == VK_OEM_MINUS || msg.wParam == VK_SUBTRACT)
				{
					if (TargetBallCount) --TargetBallCount;
				}
			}
		}

		while (UBall::TotalNumBalls < TargetBallCount) bBallManager.Create();
		while (UBall::TotalNumBalls > TargetBallCount) bBallManager.Delete();
		bBallManager.Update(bounds, bBallGravity, bBallAngulerVelocity);
		bBallManager.GetPosRadius();

		renderer.Prepare();
		renderer.PrepareShader();

		int total = UBall::TotalNumBalls;

		for (int start = 0; start < total; start += MAX_BALLS)
		{
			int count = total - start;
			if (count > MAX_BALLS) count = MAX_BALLS;

			const FVector4* posRadiuses = bBallManager.GetPosRadiusRange(start, count);
			const float* angles = bBallManager.GetAngleRange(start, count);
			renderer.UpdateConstant(posRadiuses, angles, count);

			renderer.RenderPrimitiveInstanced(vertexBufferSphere, numVerticesSphere, count);
		}

		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		ImGui::Begin("Jungle Property Window");
		ImGui::Text("Hello Jungle World!");
		ImGui::Checkbox("Gravity", &bBallGravity);
		ImGui::Checkbox("AngulerVelocity", &bBallAngulerVelocity);
		ImGui::InputInt("Number of Balls", &TargetBallCount);
		if (TargetBallCount < 0) TargetBallCount = 0;
		ImGui::End();

		ImGui::Render();
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		renderer.SwapBuffer();

		do
		{
			Sleep(0);
			QueryPerformanceCounter(&endTime);
			elapsedTime = (endTime.QuadPart - startTime.QuadPart) * 1000.0 / frequency.QuadPart;
		} while (elapsedTime < targetFrameTime);
		
	}

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	bBallManager.Clear();
	renderer.ReleaseVertexBuffer(vertexBufferSphere);
	renderer.ReleaseConstantBuffer();
	renderer.ReleaseShader();
	renderer.Release();

	return 0;
}

