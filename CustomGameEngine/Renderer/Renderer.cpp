#include "Renderer.h"
#include "Component/CameraComponent.h"
#include "Component/LineBatchComponent.h"
#include "DDSTextureLoader11.h"
#include "World.h"
#include "ResourceManager.h"

void URenderer::Create(HWND hWindow) {
	CreateDeviceAndSwapChain(hWindow);

	CreateFrameBuffer();

	CreateRasterizerState();
	CreateDepthStencilState();
	CreateBlendState();

	CreateConstantBuffer();
	CreateFontResources();
}

void URenderer::CreateDeviceAndSwapChain(HWND hWindow) {
	D3D_FEATURE_LEVEL featurelevels[] = { D3D_FEATURE_LEVEL_11_0 };

	DXGI_SWAP_CHAIN_DESC swapchaindesc = {};
	swapchaindesc.BufferDesc.Width = 0;
	swapchaindesc.BufferDesc.Height = 0;
	swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	swapchaindesc.SampleDesc.Count = 1;
	swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapchaindesc.BufferCount = 2;
	swapchaindesc.OutputWindow = hWindow;
	swapchaindesc.Windowed = TRUE;
	swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	D3D11CreateDeviceAndSwapChain(
		nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
		D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
		featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION,
		&swapchaindesc, SwapChain.GetAddressOf(), Device.GetAddressOf(), nullptr, DeviceContext.GetAddressOf());

	SwapChain->GetDesc(&swapchaindesc);

	ViewportInfo = { 0.0f,
					0.0f,
					(float)swapchaindesc.BufferDesc.Width,
					(float)swapchaindesc.BufferDesc.Height,
					0.0f,
					1.0f };
}

void URenderer::CreateBlendState()
{
	D3D11_BLEND_DESC desc = {};
	desc.AlphaToCoverageEnable = FALSE;
	desc.IndependentBlendEnable = FALSE;

	D3D11_RENDER_TARGET_BLEND_DESC& rt = desc.RenderTarget[0];

	rt.BlendEnable = TRUE;

	rt.SrcBlend = D3D11_BLEND_SRC_ALPHA;
	rt.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	rt.BlendOp = D3D11_BLEND_OP_ADD;

	rt.SrcBlendAlpha = D3D11_BLEND_ONE;
	rt.DestBlendAlpha = D3D11_BLEND_ZERO;
	rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;

	rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	Device->CreateBlendState(&desc, BlendState.GetAddressOf());
}

void URenderer::ReleaseDeviceAndSwapChain() {
	if (DeviceContext) {
		DeviceContext->Flush();
	}
	SwapChain.Reset();
	DeviceContext.Reset();
	Device.Reset();
}

void URenderer::CreateFrameBuffer() {
	SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)FrameBuffer.GetAddressOf()); //백버퍼 가져오기

	D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
	framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
	framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

	Device->CreateRenderTargetView(FrameBuffer.Get(), &framebufferRTVdesc,
		FrameBufferRTV.GetAddressOf());

	D3D11_TEXTURE2D_DESC depthBufferDesc = {};
	FrameBuffer->GetDesc(&depthBufferDesc);
	depthBufferDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	depthBufferDesc.CPUAccessFlags = 0;
	depthBufferDesc.MiscFlags = 0;

	Device->CreateTexture2D(&depthBufferDesc, nullptr, DepthStencilBuffer.GetAddressOf());
	if (DepthStencilBuffer)
	{
		Device->CreateDepthStencilView(DepthStencilBuffer.Get(), nullptr, DepthStencilView.GetAddressOf());
	}
}

void URenderer::ReleaseFrameBuffer() {
	DepthStencilView.Reset();
	DepthStencilBuffer.Reset();
	FrameBuffer.Reset();
	FrameBufferRTV.Reset();
}

void URenderer::CreateRasterizerState() {
	D3D11_RASTERIZER_DESC rasterizerdesc = {};
	rasterizerdesc.FillMode = D3D11_FILL_SOLID;

	rasterizerdesc.CullMode = D3D11_CULL_BACK;
	Device->CreateRasterizerState(&rasterizerdesc, RasterizerState.GetAddressOf());

	rasterizerdesc.CullMode = D3D11_CULL_NONE;
	Device->CreateRasterizerState(&rasterizerdesc, RasterizerStateNoCull.GetAddressOf());
}

void URenderer::ReleaseRasterizerState() {
	RasterizerState.Reset();
	RasterizerStateNoCull.Reset();
}

void URenderer::CreateDepthStencilState() {
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_GREATER;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_GREATER;
	depthStencilDesc.StencilEnable = FALSE;

	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	Device->CreateDepthStencilState(&depthStencilDesc, DepthStencilState.GetAddressOf());

	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	Device->CreateDepthStencilState(&depthStencilDesc, DepthStencilStateNoWrite.GetAddressOf());

	depthStencilDesc.DepthEnable = FALSE;
	Device->CreateDepthStencilState(&depthStencilDesc, DepthStencilStateNoDepth.GetAddressOf());
}

void URenderer::ReleaseDepthStencilState() {
	DepthStencilState.Reset();
	DepthStencilStateNoWrite.Reset();
	DepthStencilStateNoDepth.Reset();
}

void URenderer::ReleaseBlendState()
{
	BlendState.Reset();
}

void URenderer::CreateFontResources()
{
	HRESULT hr = DirectX::CreateDDSTextureFromFile( Device.Get(), DeviceContext.Get(),
		L"Renderer/DejaVu Sans Mono.dds",
		nullptr, FontAtlasSRV.GetAddressOf());
	if (FAILED(hr))
		return;

	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	Device->CreateSamplerState(&samplerDesc, FontSampler.GetAddressOf());
}

void URenderer::ReleaseFontResources()
{
	FontAtlasSRV.Reset();
	FontSampler.Reset();
}

void URenderer::Release() {
	ReleaseFontResources();
	ReleaseBlendState();
	ReleaseDepthStencilState();
	DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);
	ReleaseRasterizerState();
	ReleaseFrameBuffer();
	ReleaseDeviceAndSwapChain();
	ReleaseConstantBuffer();

}

void URenderer::SwapBuffer() { SwapChain->Present(0, 0); }

void URenderer::OnResize(UINT Width, UINT Height)
{
	if (!Device || !SwapChain) return;


	DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);
	ReleaseFrameBuffer();

	HRESULT hr = SwapChain->ResizeBuffers(0, Width, Height, DXGI_FORMAT_UNKNOWN, 0);
	if (FAILED(hr)) {
		return;
	}

	CreateFrameBuffer();

	ViewportInfo.Width = float(Width);
	ViewportInfo.Height = float(Height);
	ViewportInfo.MinDepth = 0.0f;
	ViewportInfo.MaxDepth = 1.0f;
	ViewportInfo.TopLeftX = 0.0f;
	ViewportInfo.TopLeftY = 0.0f;
	DeviceContext->RSSetViewports(1, &ViewportInfo);
}

void URenderer::Prepare() {
	DeviceContext->ClearRenderTargetView(FrameBufferRTV.Get(), ClearColor);
	DeviceContext->ClearDepthStencilView(DepthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 0.0f, 0);
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	DeviceContext->RSSetViewports(1, &ViewportInfo);
	DeviceContext->RSSetState(RasterizerState.Get());
	DeviceContext->OMSetRenderTargets(1, FrameBufferRTV.GetAddressOf(), DepthStencilView.Get());
	DeviceContext->OMSetDepthStencilState(DepthStencilState.Get(), 0);
	float blendFactor[4] = { 0,0,0,0 };
	DeviceContext->OMSetBlendState(BlendState.Get(), blendFactor, 0xffffffff);
}

void URenderer::CreateConstantBuffer() {
	FrameConstantBuffer.Create(Device.Get(), sizeof(FFrameConstant), 0);
	FrameConstantBuffer.Bind(DeviceContext.Get());
	ObjectConstantBuffer.Create(Device.Get(), sizeof(FObjectConstant), 1);
	ObjectConstantBuffer.Bind(DeviceContext.Get());

	FGridConstantBuffer.Create(Device.Get(), sizeof(FGridConstant), 2);
	FGridConstantBuffer.Bind(DeviceContext.Get());
}

void URenderer::ReleaseConstantBuffer() {
	FrameConstantBuffer.Release();
	ObjectConstantBuffer.Release();
	FGridConstantBuffer.Release();
}

void URenderer::SetRenderCamera(class UCameraComponent* camera)
{
	renderCamera = camera;
}

void URenderer::Render()
{
	if (renderCamera == nullptr) return;

	FFrameConstant FrameConst;
	FrameConst.Projection = renderCamera->GetProjectionMatrix();
	FrameConst.View = renderCamera->GetViewMatrix();
	FrameConstantBuffer.Update(DeviceContext.Get(), &FrameConst, sizeof(FFrameConstant));
	DeviceContext->OMSetDepthStencilState(DepthStencilState.Get(), 0);
	//FrameConstantBuffer.Bind(DeviceContext.Get());

	TArray<RenderObject*> NormalRenderObjects;
	TArray<RenderObject*> NoDepthRenderObjects;  

	FObjectConstant ObjectConst;
	auto renderObjects = &FLevel::GetInstance().RenderObjects;
	for (RenderObject* RenderObj : *renderObjects)
	{
		if (RenderObj->bDepthEnabled)
		{
			NormalRenderObjects.push_back(RenderObj);
		}
		else
		{
			NoDepthRenderObjects.push_back(RenderObj);
		}
	}

	for (RenderObject* RenderObj : NormalRenderObjects)
	{
		// Flag가 켜진 오브젝트만 렌더링하도록 검사
		if (!(CurrentShowFlags & (uint32)RenderObj->ShowFlag)) continue;
		
		//Camera
		ObjectConst.World = RenderObj->World;
		ObjectConst.Color = RenderObj->Color;
		ObjectConst.bIsSelected = RenderObj->bIsSelected ? 1 : 0;
		ObjectConstantBuffer.Update(DeviceContext.Get(), &ObjectConst, sizeof(FObjectConstant));

		//GPU에 ConstantBuffer가 오브젝트마다 생기는 것을 방지하기 위해 ObjectConstantBuffer를 하나만 만들어서 매 오브젝트마다 업데이트해서 사용.
		RenderObj->Render(DeviceContext.Get());
	}

	if (!NoDepthRenderObjects.empty())
	{
		DeviceContext->ClearDepthStencilView(DepthStencilView.Get(), D3D11_CLEAR_DEPTH, 0.0f, 0);
		DeviceContext->OMSetDepthStencilState(DepthStencilStateNoDepth.Get(), 0);
		DeviceContext->RSSetState(RasterizerStateNoCull.Get());

		for (RenderObject* RenderObj : NoDepthRenderObjects)
		{
			// Flag가 켜진 오브젝트만 렌더링하도록 검사
			if (!(CurrentShowFlags & (uint32)RenderObj->ShowFlag)) continue;
			
			ObjectConst.World = RenderObj->World;
			ObjectConst.Color = RenderObj->Color;
			ObjectConst.bIsSelected = RenderObj->bIsSelected ? 1 : 0;
			ObjectConstantBuffer.Update(DeviceContext.Get(), &ObjectConst, sizeof(FObjectConstant));
			RenderObj->Render(DeviceContext.Get());
		}

		DeviceContext->RSSetState(RasterizerState.Get());
	}
	
	RenderLineBatch(GetWorld().GetLineBatcher(false, 0));

	// ClearRenderObjects();
	// RenderObjects.clear();
}

void URenderer::RenderGrid(ID3D11VertexShader* VertexShader, ID3D11PixelShader* PixelShader)
{
	// Grid ShowFlag가 꺼진 경우 렌더링 중단
	if (!(CurrentShowFlags & (uint32)EShowFlag::Grid)) return;
	
	auto camera = UCameraComponent::GetMainCamera();
	if (camera == nullptr)
		return;

	FFrameConstant FrameConst;
	FGridConstant GridConst;
	FrameConst.Projection = camera->GetProjectionMatrix();
	FrameConst.View = camera->GetViewMatrix();
	FrameConstantBuffer.Update(DeviceContext.Get(), &FrameConst, sizeof(FFrameConstant));

	FVector camPosition = camera->GetRelativeLocation();
	GridConst.CameraPos[0] = camPosition.x;
	GridConst.CameraPos[1] = camPosition.y;
	GridConst.CameraPos[2] = camPosition.z;
	GridConst.GridSize = 10.0f;
	GridConst.LineThickness = 0.8f;
	FGridConstantBuffer.Update(DeviceContext.Get(), &GridConst, sizeof(FGridConstant));

	DeviceContext->RSSetState(RasterizerStateNoCull.Get());

	DeviceContext->VSSetShader(VertexShader, nullptr, 0);
	DeviceContext->PSSetShader(PixelShader, nullptr, 0);
	DeviceContext->IASetInputLayout(nullptr);
	FGridConstantBuffer.Bind(DeviceContext.Get());
	//DeviceContext->Draw(18, 0);
	DeviceContext->Draw(6, 0); // 이제 그리드 판 1개(정점 6개만) 그림.

	DeviceContext->RSSetState(RasterizerState.Get());
}

void URenderer::RenderLineBatch(class ULineBatchComponent* Batcher)
{
	if (!Batcher) return;

	const TArray<FBatchedLine>& lines = Batcher->GetBatchedLines();
	if (lines.empty()) return;

	TArray<FVertexSimple> FilteredVertices;

	for (const auto& line : lines)
	{
		if (!(CurrentShowFlags & (uint32)line.Type)) continue;

		FilteredVertices.push_back(FVertexSimple(line.Start.x, line.Start.y, line.Start.z, line.Color.r, line.Color.g, line.Color.b, line.Color.a));
		FilteredVertices.push_back(FVertexSimple(line.End.x, line.End.y, line.End.z, line.Color.r, line.Color.g, line.Color.b, line.Color.a));
	}  

	if (FilteredVertices.empty()) return;

	if (FilteredVertices.empty()) return;

	// 1. 선 데이터를 담을 GPU 임시 버퍼 생성
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(FVertexSimple) * FilteredVertices.size();
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA InitData = {};
	InitData.pSysMem = FilteredVertices.data();

	ID3D11Buffer* VertexBuffer = nullptr;
	Device->CreateBuffer(&bd, &InitData, &VertexBuffer);

	// 2. 파이프라인 조립 (가장 중요한 LINELIST: 점 2개를 선 1개로 이음)
	UINT stride = sizeof(FVertexSimple);
	UINT offset = 0;
	DeviceContext->IASetVertexBuffers(0, 1, &VertexBuffer, &stride, &offset);
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

	// 3. 색상 셰이더 바인딩 (기본 색상을 출력하는 ShaderW0 사용)
	FMaterial& Mat = ResourceManager::GetInstance()->GetMaterial(L"Shader/ShaderW0.hlsl");

	if (Mat.VertexShader)
	{
		DeviceContext->VSSetShader(Mat.VertexShader.Get(), nullptr, 0);
		DeviceContext->PSSetShader(Mat.PixelShader.Get(), nullptr, 0);
		DeviceContext->IASetInputLayout(Mat.InputLayout.Get());
	}

	// 4. 월드 행렬 세팅
	FObjectConstant ObjectConst = {};
	ObjectConst.World[0][0] = 1.0f; ObjectConst.World[1][1] = 1.0f;
	ObjectConst.World[2][2] = 1.0f; ObjectConst.World[3][3] = 1.0f;
	ObjectConst.Color = FColor(1.0f, 1.0f, 1.0f, 1.0f);
	ObjectConst.bIsSelected = 0;
	ObjectConstantBuffer.Update(DeviceContext.Get(), &ObjectConst, sizeof(FObjectConstant));
	ObjectConstantBuffer.Bind(DeviceContext.Get());

	DeviceContext->OMSetDepthStencilState(DepthStencilStateNoDepth.Get(), 0);

	// 5. 그리기
	DeviceContext->Draw(FilteredVertices.size(), 0);

	// 6. 메모리 청소 및 삼각형 모드로 원상 복구
	DeviceContext->OMSetDepthStencilState(DepthStencilState.Get(), 0);
	VertexBuffer->Release();
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	Batcher->ClearLines();
}