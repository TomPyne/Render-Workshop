#include "Object/RuntimeMeshComponent.h"

#include "Rendering/Materials.h"
#include "Rendering/SpatialRenderingCollector.h"
#include <Render/Render.h>

void RuntimeMeshComponent_c::Render(SpatialRenderingCollector_s& Collector)
{
#if 0
	const matrix& WorldMatrix = GetWorldMatrix();
	const matrix& PrevWorldMatrix = MotionHistory.Update(WorldMatrix, Collector.FrameIndex, Collector.OriginShift, ConsumeMotionReset());

	ObjectUniforms_s Uniforms = {};
	const bool Mirrored = MakeObjectUniforms(WorldMatrix, PrevWorldMatrix, Uniforms);

	Mesh->Render(Collector, Collector.Alloc(Uniforms), Mirrored);
#endif
}

void RuntimeMeshComponent_c::UpdateMesh(const RuntimeMeshDesc_s& Desc)
{
	if (!Desc.Positions || Desc.Positions->empty())
	{
		return;
	}

	if (!Desc.Indices || Desc.Indices->empty())
	{
		return;
	}

	Mesh = std::make_shared<Mesh_s>();

	Mesh->PositionBuffer = rl::CreateStructuredBuffer(Desc.Positions->data(), Desc.Positions->size());
	Mesh->PositionBufferSRV = rl::CreateStructuredBufferSRV(Mesh->PositionBuffer, 0, static_cast<uint32_t>(Desc.Positions->size()), static_cast<uint32_t>(sizeof(float3)));

	Mesh->IndexBuffer = rl::CreateIndexBufferFromArray(Desc.Indices->data(), Desc.Indices->size());

	Mesh->Surfaces.push_back({});
	Surface_s& Surface = Mesh->Surfaces.back();
	Surface.Material = nullptr;
	Surface.IndexOffset = 0;
	Surface.IndexCount = static_cast<uint32_t>(Desc.Indices->size());

	MeshUniformData_s MeshData = {};
	MeshData.PositionBufferIndex = rl::GetDescriptorIndex(Mesh->PositionBufferSRV);
	Mesh->MeshUniforms = rl::CreateConstantBuffer(&MeshData);
}

void RuntimeMeshObject_c::OnConstruct()
{
	MeshComponent = AddComponent<RuntimeMeshComponent_c>();
}
