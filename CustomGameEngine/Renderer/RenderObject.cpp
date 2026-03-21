#include "RenderObject.h"
#include "Geometry.h"
#include "Material.h"
#include "SubUV.h"

bool RenderObject::Render(ID3D11DeviceContext* Context)
{
	if (!Material || !Geometry) return false;

	Material->BindShaders(Context);
	Geometry->BindBuffers(Context);

	if (SubUV) SubUV->Bind(Context);

	Context->IASetPrimitiveTopology(PrimitiveTopology);
	
	if (Geometry->IndexBuffer)
	{
		Context->DrawIndexed(Geometry->IndexCount, 0, 0);
	}
	else
	{
		Context->Draw(Geometry->VertexCount, 0);
	}

	return true;
}
