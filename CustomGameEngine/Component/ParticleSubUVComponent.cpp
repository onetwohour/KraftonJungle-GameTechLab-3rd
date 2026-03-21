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
    if (RenderObj != nullptr)
    {
        delete RenderObj;
        RenderObj = nullptr;
    }
}

void UParticleSubUVComp::SetTexture(const wchar_t* path)
{
    TexturePath = path ? path : L"";
    if (RenderObj && RenderObj->SubUV)
        RenderObj->SubUV->SRV = ResourceManager::GetInstance()->LoadTextureSRV(TexturePath.c_str());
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
    CurrentFrame = static_cast<int32>(ElapsedTime * PlayRate) % (Columns * Rows);
    SubUVData.CurrentFrame = CurrentFrame;
}

RenderObject* UParticleSubUVComp::CreateRenderObject()
{
    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return nullptr;

    ResourceManager* RM = ResourceManager::GetInstance();
    RenderObj = new RenderObject();
    RenderObj->Material = &RM->GetMaterial(L"Shader/ShaderSubUV.hlsl");
    RenderObj->Geometry = VResource;
    RenderObj->World = GetRelativeMatrix();
    RenderObj->bDepthEnabled = false;

    SubUVData.CB = &Renderer->SubUVConstantBuffer;
    SubUVData.Sampler = Renderer->FontSampler.Get();
    SubUVData.SRV = ResourceManager::GetInstance()->LoadTextureSRV(TexturePath.c_str());
    RenderObj->SubUV = &SubUVData;

    return RenderObj;
}

REGISTER_CLASS(UParticleSubUVComp);