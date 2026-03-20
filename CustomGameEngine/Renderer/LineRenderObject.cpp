#include "LineRenderObject.h"
#include "Geometry.h"
#include "Material.h"

bool LineRenderObject::Render(ID3D11DeviceContext* Context)
{
	if (!Material) return false;

	Material->BindShaders(Context);

	D3D11_MAPPED_SUBRESOURCE mappedResource;
	Context->Map(Geometry->VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	memcpy(mappedResource.pData, LineVertices.data(), sizeof(FVertexSimple) * LineVertices.size());
	Context->Unmap(Geometry->VertexBuffer.Get(), 0);

	UINT stride = sizeof(FVertexSimple);
	UINT offset = 0;

	Context->IASetVertexBuffers(0, 1, Geometry->VertexBuffer.GetAddressOf(), &stride, &offset);
	Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
	Context->Draw(static_cast<UINT>(LineVertices.size()), 0);

	LineVertices.clear();

	return true;
}