#include "ParticleSubUVComponent.h"
#include "ResourceManager.h"
#include "Renderer/RenderObject.h"
#include "World.h"
#include "Renderer/Renderer.h"

UParticleSubUVComp::UParticleSubUVComp(const wchar_t* InTexture)
{
	type = EPrimitiveType::ParticleSubUV;
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("ParticleSubUV");

	LocalBoundingBox = FBoundingBox::FromPoints(VResource->Vertices);
	Name = FName("ParticleSubUV");
    SetTexture(InTexture);
}

UParticleSubUVComp::~UParticleSubUVComp()
{
    for (auto& renderObj : RenderObjs)
    {
        renderObj->SubUV->SRV->Release();
		delete renderObj;
		renderObj = nullptr;
    }
}

void UParticleSubUVComp::SetTexture(const wchar_t* path)
{
    TexturePath = path ? path : L"";
    ElapsedTime = 0.0f;
    SubUVData.CurrentFrame = 0;

    ID3D11ShaderResourceView* NewSRV = ResourceManager::GetInstance()->LoadTextureSRV(TexturePath.c_str());

    for (auto& renderObj : RenderObjs)
    {
        if (renderObj && renderObj->SubUV)
        {
            ID3D11ShaderResourceView* OldSRV = renderObj->SubUV->SRV;
            renderObj->SubUV->SRV = NewSRV;

            if (OldSRV)
                OldSRV->Release();
        }
    }
}

void UParticleSubUVComp::Update(float DeltaTime)
{
    UPrimitiveComponent::Update(DeltaTime);
    TickComponent(DeltaTime);
}

void UParticleSubUVComp::TickComponent(float DeltaTime)
{
    SubUVData.Columns = Columns;
    SubUVData.Rows = Rows;
    ElapsedTime += DeltaTime;
    SubUVData.CurrentFrame = static_cast<int32>(ElapsedTime * PlayRate) % (Columns * Rows);
}

void UParticleSubUVComp::CreateRenderObjects()
{
    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return;

    ResourceManager* RM = ResourceManager::GetInstance();
    RenderObject* renderObj = new RenderObject();
    renderObj->Material = &RM->GetMaterial(L"Shader/ShaderSubUV.hlsl");
    renderObj->Geometry = VResource;
    renderObj->World = GetRelativeMatrix();
    renderObj->bDepthEnabled = false;

    SubUVData.CB = &Renderer->SubUVConstantBuffer;
    SubUVData.Sampler = Renderer->FontSampler.Get();
    SubUVData.SRV = ResourceManager::GetInstance()->LoadTextureSRV(TexturePath.c_str());
    renderObj->SubUV = &SubUVData;

	RenderObjs.push_back(renderObj);
}

REGISTER_CLASS(UParticleSubUVComp);