#pragma once

#include <Render/RenderTypes.h>
#include <RenderUtils/FrameBuffer/FrameBufferAlloc.h>
#include <SurfMath.h>

#include <cstdint>
#include <vector>

struct Surface_s
{
	std::shared_ptr<class MaterialShaderInstance_c> Material = nullptr;
	uint32_t IndexOffset = 0;
	uint32_t IndexCount = 0;

	AABB Bounds = {};
};

constexpr uint32_t kMeshMaxTexcoords = 4;

struct MeshUniformData_s
{
	uint32_t PositionBufferIndex;
	uint32_t NormalBufferIndex;
	uint32_t TangentBufferIndex;
	// Declared as separate scalars in Model.h, since a cbuffer array would pad each element to 16
	// bytes. A channel the mesh does not have is left at descriptor index 0.
	uint32_t TexcoordBufferIndices[kMeshMaxTexcoords];
	uint32_t __Pad;
};

struct ObjectUniforms_s
{
	matrix ModelMatrix;
	matrix NormalMatrix;
	matrix PrevModelMatrix;
	float DeterminantSign;
	float __Pad[3];
};
static_assert(sizeof(ObjectUniforms_s) == 208, "Must match DynamicUniforms_s in Model.h");

// Returns true when the transform mirrors, so the caller can select the front-face-culling PSO.
bool MakeObjectUniforms(const matrix& WorldMatrix, const matrix& PrevWorldMatrix, ObjectUniforms_s& OutUniforms);

// Tracks the world matrix a renderable was drawn with on the previous frame, for velocity
struct ObjectMotionHistory_s
{
	// Returns last frame's world matrix, or the current one if the object was not drawn last frame or was reset
	// OriginShift is how far the Space's origin moved since then, and the result is relative to the new one
	const matrix& Update(const matrix& WorldMatrix, uint64_t FrameIndex, const double3& OriginShift, bool Reset);

private:
	matrix PrevWorldMatrix;
	matrix CurrWorldMatrix;
	uint64_t LastFrameIndex = 0; // 0 means never drawn, frame indices start at 1
};

struct SignedDistanceField_s
{
	rl::TexturePtr Texture = {};
	rl::ShaderResourceViewPtr TextureSRV = {};
	uint3 Dims = {};
	AABB VolumeBounds = {};
	float VoxelSize = 0.0f;
	// Texel values encode distance as (Value - 128) / 127 * SDFMaxDistance.
	float MaxDistance = 0.0f;
	// CPU Copy, 
	std::vector<uint8_t> Voxels;
};

struct Mesh_s
{
	bool Ready = false;

	std::vector<Surface_s> Surfaces;

	rl::StructuredBufferPtr PositionBuffer = {};
	rl::StructuredBufferPtr NormalBuffer = {};
	rl::StructuredBufferPtr TangentBuffer = {};
	rl::StructuredBufferPtr TexcoordBuffers[kMeshMaxTexcoords] = {};
	rl::ShaderResourceViewPtr PositionBufferSRV = {};
	rl::ShaderResourceViewPtr NormalBufferSRV = {};
	rl::ShaderResourceViewPtr TangentBufferSRV = {};
	rl::ShaderResourceViewPtr TexcoordBufferSRVs[kMeshMaxTexcoords] = {};

	rl::IndexBufferPtr IndexBuffer = {};

	rl::ConstantBuffer_t MeshUniforms = {};

	rl::RaytracingGeometryPtr RTGeom = {}; // One sub-geometry per surface, invalid without raytracing support

	std::vector<float3> Vertices;
	std::vector<uint32_t> Indices;

	AABB Bounds = {};

	std::string Name;

	std::unique_ptr<SignedDistanceField_s> SDF;

	void Render(struct SpatialRenderingCollector_s& Collector, FrameBufferAlloc_s DynamicUniforms, bool Mirrored, const std::vector<std::shared_ptr<MaterialShaderInstance_c>>& MaterialOverrides) const;
};