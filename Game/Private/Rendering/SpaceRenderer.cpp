#include "Rendering/SpaceRenderer.h"

#include "Assets/AssetManager.h"
#include "Assets/TextureManager.h"
#include "Bloom.h"
#include "DebugDrawPass.h"
#include "Fog.h"
#include "Object/ObjectComponent.h"
#include "Particles/ParticleRenderer.h"
#include "RaytracingScene.h"
#include "Rendering/CameraInfo.h"
#include "Rendering/DirectionalLightInfo.h"
#include "Rendering/HeightFogInfo.h"
#include "Rendering/IRenderable.h"
#include "Rendering/LightingUnits.h"
#include "Rendering/RenderScene.h"
#include "Rendering/Texture.h"
#include "Space/Space.h"
#include "Tools/GameStats.h"

#include <Render/Render.h>
#include <RenderUtils/GPUContext/GPUContext.h>
#include <RenderUtils/RenderPasses/Tonemapping.h>
#include <Shared/FileUtils/PathUtils.h>
#include <Shared/Logging/Logging.h>

#include <SurfMath.h>

#include <cmath>

// TODO: Move to private pimpl to avoid global/static refs
static struct SpaceRendererPrivate_s
{
	rl::RootSignaturePtr RootSignature;
	rl::GraphicsPipelineStatePtr DeferredPSO;
	rl::ComputePipelineStatePtr ShadowPSO;
	ParticleRenderer_s ParticleRenderer;
	TonemapRenderer_s TonemapRenderer;
	DebugViewRenderer_s DebugViewRenderer;
	DebugDrawRenderer_s DebugDrawRenderer;
	DistanceFieldVisualiseRenderer_s DistanceFieldVisualiseRenderer;
	DistanceFieldAORenderer_s DistanceFieldAORenderer;
	BloomRenderer_s BloomRenderer;
	FogRenderer_s FogRenderer;
	RaytracingScene_s RaytracingScene;
	bool Initialized = false;
} G;

// Must match the LIGHTING_MODE_ defines in Deferred.hlsl
enum class DeferredLightingMode_e : uint32_t
{
	Off = 0,
	Lighting,
	Variance,
	Confidence,
};

static DeferredLightingMode_e GetDeferredLightingMode(DebugViewMode_e ViewMode, ShadowVisualise_e Visualise)
{
	if (ViewMode != DebugViewMode_e::Lighting)
		return DeferredLightingMode_e::Off;

	switch (Visualise)
	{
	case ShadowVisualise_e::Shadow:		return DeferredLightingMode_e::Lighting;
	case ShadowVisualise_e::Variance:	return DeferredLightingMode_e::Variance;
	case ShadowVisualise_e::Confidence:	return DeferredLightingMode_e::Confidence;
	}
	return DeferredLightingMode_e::Lighting;
}

struct SpaceViewUniforms_s
{
	matrix ViewProjection;
	matrix PrevViewProjection;

	float3 CamPos;
	float Time;

	float2 InvViewportSize;
	float2 Pad0;

	float3 CamRight;
	float PreExposure;

	float3 CamUp;
	float Pad2;

	float3 LargeWorldOrigin;
	float LargeWorldBlockSize;
};

static constexpr double LargeWorldBlockSize = 4096.0; // Placeholder

static float GetBlockFraction(double Position)
{
	const double Blocks = Position / LargeWorldBlockSize;
	return static_cast<float>(Blocks - std::floor(Blocks));
}

void SpaceRenderer_c::Init()
{
	ASSERTMSG(G.Initialized == false, "Space Renderer has already been initialized");

	rl::RootSignatureDesc RootSigDesc = {};
	RootSigDesc.Slots.resize(SpaceRendererRootSigSlots::RS_COUNT);
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_DRAWCONSTANTS] = rl::RootSignatureSlot::SRVSlot(0, 0); // t_DrawConstants in DrawConstants.h
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_VIEW_BUF] = rl::RootSignatureSlot::CBVSlot(SpaceRendererCBVRegister::CBV_VIEW_BUF, 0);
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_MODEL_BUF] = rl::RootSignatureSlot::CBVSlot(SpaceRendererCBVRegister::CBV_MODEL_BUF, 0);
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_MAT_BUF] = rl::RootSignatureSlot::CBVSlot(SpaceRendererCBVRegister::CBV_MAT_BUF, 0);
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_TLAS] = rl::RootSignatureSlot::SRVSlot(0, 1); // Sticking the TLAS here makes all my other SRVs need to start at t1, SM6.6 allows a workaround with ResourceDescriptorHeap
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_SRV_TABLE] = rl::RootSignatureSlot::DescriptorTableSlot(1, 0, rl::RootSignatureDescriptorTableType::SRV);
	RootSigDesc.Slots[SpaceRendererRootSigSlots::RS_UAV_TABLE] = rl::RootSignatureSlot::DescriptorTableSlot(0, 0, rl::RootSignatureDescriptorTableType::UAV);

	RootSigDesc.GlobalSamplers.resize(2);
	RootSigDesc.GlobalSamplers[0].AddressModeUVW(rl::SamplerAddressMode::WRAP).FilterModeMinMagMip(rl::SamplerFilterMode::ANISOTROPIC);
	RootSigDesc.GlobalSamplers[1].AddressModeUVW(rl::SamplerAddressMode::CLAMP).FilterModeMinMagMip(rl::SamplerFilterMode::LINEAR);

	G.RootSignature = rl::CreateRootSignature(RootSigDesc);

	G.ParticleRenderer.Init();
	G.TonemapRenderer.Init(G.RootSignature, SpaceRendererRootSigSlots::RS_VIEW_BUF, SpaceRendererCBVRegister::CBV_VIEW_BUF, SpaceRendererRootSigSlots::RS_SRV_TABLE);
	G.DebugViewRenderer.Init();
	G.DebugDrawRenderer.Init();
	G.DistanceFieldVisualiseRenderer.Init();
	G.DistanceFieldAORenderer.Init();
	G.BloomRenderer.Init();
	G.FogRenderer.Init();

	static const Path_s ScreenPassVSPath = Path_s(PathDirectory_e::Shaders, L"Game", L"ScreenPassVS.hlsl");
	rl::VertexShader_t ScreenPassVS = rl::CreateVertexShader(ScreenPassVSPath.ToString().c_str());

	// Deferred PSO
	{
		static const Path_s DeferredPSPath = Path_s(PathDirectory_e::Shaders, L"Game", L"Deferred.hlsl");
		rl::PixelShader_t DeferredPS = rl::CreatePixelShader(DeferredPSPath.ToString().c_str());

		rl::GraphicsPipelineStateDesc PsoDesc = {};
		PsoDesc.RasterizerDesc(rl::PrimitiveTopologyType::TRIANGLE, rl::FillMode::SOLID, rl::CullMode::BACK)
			.DepthDesc(false)
			.TargetBlendDesc({ rl::RenderFormat::R16G16B16A16_FLOAT }, { rl::BlendMode::None() }, rl::RenderFormat::UNKNOWN)
			.VertexShader(ScreenPassVS)
			.PixelShader(DeferredPS)
			.RootSignature(G.RootSignature);

		PsoDesc.DebugName = L"DeferredPSO";

		G.DeferredPSO = CreateGraphicsPipelineState(PsoDesc);

		ASSERTMSG(G.DeferredPSO.IsValid(), "Failed to create Deferred PSO");
	}

	// Shadow PSO
	{
		static const Path_s ShadowCSPath = Path_s(PathDirectory_e::Shaders, L"Game", L"Shadows/RTShadowsInline.hlsl");
		rl::ComputePipelineStateDesc PsoDesc = {};
		PsoDesc.Cs = rl::CreateComputeShader(ShadowCSPath.ToString().c_str());
		PsoDesc.RootSignatureOverride = G.RootSignature;
		PsoDesc.DebugName = L"RTShadowsInline";

		G.ShadowPSO = rl::CreateComputePipelineState(PsoDesc);

		ASSERTMSG(G.ShadowPSO.IsValid(), "Failed to create Shadow PSO");
	}

	ShadowDenoiser.Init();
	SkylightRenderer.Init();

	Clock = {};
	EffectSeconds = 0.0;

	G.RaytracingScene.Init();

	BlueNoiseTexture = TextureManager::RequestTexture(Path_s(PathDirectory_e::Assets, L"Game", L"Textures/BlueNoise.hp_tex"), false, true);

	GlobalDistanceField.Init(G.RootSignature, SpaceRendererRootSigSlots::RS_DRAWCONSTANTS, SpaceRendererRootSigSlots::RS_UAV_TABLE, SpaceRendererRootSigSlots::RS_SRV_TABLE);

	G.Initialized = true;
}

void SpaceRenderer_c::RegisterOverlay(IRenderable_c* Overlay)
{
	if (Overlay && std::find(Overlays.begin(), Overlays.end(), Overlay) == Overlays.end())
	{
		Overlays.push_back(Overlay);
	}
}

void SpaceRenderer_c::UnregisterOverlay(IRenderable_c* Overlay)
{
	std::erase(Overlays, Overlay);
}

// Makes a view projection accept positions relative to an origin moved by Shift. In doubles, as large terms cancel.
static matrix ShiftViewOrigin(const matrix& ViewProjection, const double3& Shift)
{
	matrix Shifted = ViewProjection;
	for (uint32_t Column = 0; Column < 4; Column++)
	{
		Shifted.r[3].v[Column] = static_cast<float>(Shift.x * ViewProjection.r[0].v[Column] + Shift.y * ViewProjection.r[1].v[Column]
			+ Shift.z * ViewProjection.r[2].v[Column] + ViewProjection.r[3].v[Column]);
	}
	return Shifted;
}

void SpaceRenderer_c::RenderSpace(const SpaceRendererScreenInfo_s& Screen, Space_c* Space, rl::CommandListSubmissionGroup& clGroup)
{
	if (!Space)
		return;

	RenderScene_s& Scene = Space->RenderScene;

	const CameraInfo_s* PrimaryCamera = Scene.GetCamera();
	if (!PrimaryCamera)
		return;

	GameStats::UpdateCamera(PrimaryCamera, Space->GetOrigin());

	CollectorFlags_e CollectorFlags = CollectorFlags_e::DISTANCE_FIELD_INSTANCES;

	const RaytracingSceneFrameData_s RTFrameData = G.RaytracingScene.PrepareFrame(Scene.RenderSceneDirty);
	if (RTFrameData.RaytracingBuildRequired)
	{
		CollectorFlags |= CollectorFlags_e::RAYTRACING_INSTANCES;
	}

	if (DebugDraw)
	{
		CollectorFlags |= CollectorFlags_e::DEBUG_DRAW;
	}

	RenderGraphBuilder_s RGBuilder(RenderGraphResourcePool);

	FrameIndex++;	

	const double3 OriginShift = Space->GetOrigin() - PrevOrigin;
	PrevOrigin = Space->GetOrigin();
	GlobalDistanceField.ShiftOrigin(OriginShift);

	SpatialRenderingCollector_s Collector(RGBuilder.GetMainFrameBuffer(), FrameIndex, OriginShift, CollectorFlags);

	for (IRenderable_c* Renderable : Scene.GetRenderables())
	{
		Renderable->Render(Collector);
	}

	Collector.ForceDebugDraw = true;
	for (IRenderable_c* Overlay : Overlays)
	{
		Overlay->Render(Collector);
	}
	Collector.ForceDebugDraw = false;

	GameStats::UpdatePrimCount(static_cast<uint32_t>(Collector.GetNumBatches()));

	G.RaytracingScene.AddRaytracingBuildPass(RGBuilder, RTFrameData, Collector.GetRaytracingInstances());
	DistanceFieldScene.Update(Collector.GetDistanceFieldInstances());

	const SkylightOutputs_s Sky = SkylightRenderer.AddPasses(RGBuilder, Scene.GetSkylight(), Skylight);

	Clock.Tick();
	const float EffectStepSeconds = FixedEffectStepSeconds > 0.0f ? FixedEffectStepSeconds : Clock.GetDeltaSeconds();
	const float EffectDeltaSeconds = EffectStepSeconds * EffectTimeScale;
	EffectSeconds += EffectDeltaSeconds;

	Scene.RenderSceneDirty = false;

	matrix ProjectionMatrix = PrimaryCamera->CalculateProjectionMatrix(Screen.Width, Screen.Height);
	matrix ViewMatrix = PrimaryCamera->CalculateViewMatrix();
	const matrix ViewProjection = ViewMatrix * ProjectionMatrix;
	const matrix InverseViewProjection = InverseMatrix(ViewProjection);

	if (Scene.CameraChanged)
	{
		ResetTemporalHistory();
		Scene.CameraChanged = false;
	}

	if (!HasPrevView)
	{
		PrevViewProjection = ViewProjection;
		HasPrevView = true;
	}
	else
	{
		PrevViewProjection = ShiftViewOrigin(PrevViewProjection, OriginShift);
	}

	// Nits, the fallback when there is no skylight
	const float3 AmbientLuminance = float3(0.25f, 0.3f, 0.4f) * (0.3f / kPreExposure);

	const DirectionalLightInfo_s* DirectionalLight = Scene.GetDirectionalLight();
	const float3 LightIrradiance = DirectionalLight ? NormalizeToUnitLuminance(DirectionalLight->Color) * (DirectionalLight->IlluminanceLux * kPreExposure) : float3(0.0f);
	const float3 LightDirection = DirectionalLight ? DirectionalLight->Direction : float3(0.0f, 1.0f, 0.0f);
	const float SunSoftAngle = DirectionalLight ? DirectionalLight->SoftAngle : 0.0f;

	SpaceViewUniforms_s ViewUniforms = {};
	ViewUniforms.ViewProjection = ViewProjection;
	ViewUniforms.PrevViewProjection = PrevViewProjection;
	ViewUniforms.CamPos = PrimaryCamera->Position;
	ViewUniforms.Time = static_cast<float>(EffectSeconds);
	ViewUniforms.InvViewportSize = float2(1.0f / Screen.Width, 1.0f / Screen.Height);

	// Same basis as MakeMatrixLookAtLH in CameraInfo_s::CalculateViewMatrix.
	const float3 CamForward = PrimaryCamera->Forward;
	ViewUniforms.CamRight = Normalize(Cross(float3(0.0f, 1.0f, 0.0f), CamForward));
	ViewUniforms.CamUp = Cross(CamForward, ViewUniforms.CamRight);
	ViewUniforms.PreExposure = kPreExposure;

	const double3& Origin = Space->GetOrigin();
	ViewUniforms.LargeWorldOrigin = float3(GetBlockFraction(Origin.x), GetBlockFraction(Origin.y), GetBlockFraction(Origin.z));
	ViewUniforms.LargeWorldBlockSize = static_cast<float>(LargeWorldBlockSize);

	FrameBufferAlloc_s ViewUniformsBuffer = RGBuilder.Alloc(ViewUniforms);

	RenderGraphTextureDesc_s GBufferTextureDesc = {};
	GBufferTextureDesc.Width = Screen.Width;
	GBufferTextureDesc.Height = Screen.Height;
	GBufferTextureDesc.Format = rl::RenderFormat::R16G16B16A16_FLOAT;
	GBufferTextureDesc.AccessTypes = RenderGraphResourceAccessType_e::RTV | RenderGraphResourceAccessType_e::SRV;

	RenderGraphResourceHandle_t SceneColorMetallicTexture = RGBuilder.CreateTexture(GBufferTextureDesc, L"SceneColorMetallicTexture");
	RenderGraphResourceHandle_t SceneNormalRoughnessTexture = RGBuilder.CreateTexture(GBufferTextureDesc, L"SceneNormalRoughnessTexture");
	RenderGraphResourceHandle_t SceneEmissiveSpecularTexture = RGBuilder.CreateTexture(GBufferTextureDesc, L"SceneEmissiveSpecularTexture");	
	RenderGraphResourceHandle_t SceneVelocityTexture = RGBuilder.CreateTexture(GBufferTextureDesc, L"SceneVelocityTexture");

	RenderGraphTextureDesc_s AOSceneTextureDesc = GBufferTextureDesc;
	AOSceneTextureDesc.Format = rl::RenderFormat::R8_UNORM;
	AOSceneTextureDesc.ClearValue = float4(1.f, 0.f, 0.f, 0.f);
	RenderGraphResourceHandle_t SceneAOTexture = RGBuilder.CreateTexture(AOSceneTextureDesc, L"SceneAOTexture");

	RenderGraphTextureDesc_s SceneDepthTextureDesc = GBufferTextureDesc;
	SceneDepthTextureDesc.Format = rl::RenderFormat::R32_FLOAT;
	SceneDepthTextureDesc.ClearValue = float4(0.0f); // Depth is reversed, so 0 is the far plane
	SceneDepthTextureDesc.AccessTypes = RenderGraphResourceAccessType_e::DSV | RenderGraphResourceAccessType_e::SRV;
	RenderGraphResourceHandle_t SceneDepthTexture = RGBuilder.CreateTexture(SceneDepthTextureDesc, L"SceneDepthTexture");

	RenderGraphPass_s& MeshDrawPass = RGBuilder.AddPass(RenderGraphPassType_e::GRAPHICS, L"Mesh Pass")
	.AccessResource(SceneColorMetallicTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::CLEAR)
	.AccessResource(SceneNormalRoughnessTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::CLEAR)
	.AccessResource(SceneEmissiveSpecularTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::CLEAR)
	.AccessResource(SceneAOTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::CLEAR)
	.AccessResource(SceneVelocityTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::CLEAR)
	.AccessResource(SceneDepthTexture, RenderGraphResourceAccessType_e::DSV, RenderGraphLoadOp_e::CLEAR)
	.SetExecuteCallback([=, &Collector](RenderGraph_s& RG, GPUContext_s& Ctx)
	{
		Ctx.SetRootSignature(G.RootSignature);
		rl::RenderTargetView_t SceneRTVs[] =
		{
			RG.GetRTV(SceneColorMetallicTexture),
			RG.GetRTV(SceneNormalRoughnessTexture),
			RG.GetRTV(SceneEmissiveSpecularTexture),
			RG.GetRTV(SceneAOTexture),
			RG.GetRTV(SceneVelocityTexture),
		};

		rl::DepthStencilView_t SceneDSV = RG.GetDSV(SceneDepthTexture);
		Ctx.SetRenderTargets(SceneRTVs, ARRAYSIZE(SceneRTVs), SceneDSV); // TODO: this should be set by the graph

		rl::Viewport vp{ Screen.Width, Screen.Height };
		Ctx.SetViewports(&vp, 1);
		Ctx.SetDefaultScissor(); // Could also be captured by the command context

		Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_VIEW_BUF, ViewUniformsBuffer);
		Ctx.SetGraphicsRootDescriptorTable(SpaceRendererRootSigSlots::RS_SRV_TABLE); // Root sig stuff is trickier

		for (const SpatialRenderingBatch_s& Batch : Collector.GetBatches(SpatialShaderPass_e::MAIN))
		{
			Ctx.SetPipelineState(Batch.PSO); // TODO: check when PSO has changed in the command list
			Ctx.SetGraphicsRootSRV(SpaceRendererRootSigSlots::RS_DRAWCONSTANTS, Batch.DynamicUniforms);
			Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_MODEL_BUF, Batch.MeshUniforms);
			Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_MAT_BUF, Batch.MaterialUniforms);

			Ctx.SetIndexBuffer(Batch.IndexBuffer, Batch.IndexBufferFormat, 0);
			Ctx.DrawIndexedInstanced(Batch.IndexCount, 1, Batch.IndexOffset, 0, 0);
		}
	});

	RenderGraphResourceHandle_t RaytracingSceneResource = G.RaytracingScene.GetRTSceneHandle(RGBuilder);
	RenderGraphResourceHandle_t ShadowTexture = RGBuilder.CreateTexture(Screen.Width, Screen.Height, rl::RenderFormat::R8_UNORM, RenderGraphResourceAccessType_e::SRV_UAV, L"ShadowTexture");

	uint32_t BlueNoiseSrvIndex = BlueNoiseTexture && BlueNoiseTexture->IsReady() ? rl::GetDescriptorIndex(BlueNoiseTexture->SRV) : 0;
	RenderGraphPass_s& ShadowPass = RGBuilder.AddPass(RenderGraphPassType_e::COMPUTE, L"Shadow Pass")
	.AccessResource(RaytracingSceneResource, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneDepthTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(ShadowTexture, RenderGraphResourceAccessType_e::UAV, RenderGraphLoadOp_e::DONT_CARE)
	.SetExecuteCallback([=, &InverseViewProjection](RenderGraph_s& RG, GPUContext_s& Ctx)
	{
		struct ShadowUniforms_s
		{
			matrix CamToWorld;
			
			float3 SunDirection;
			float SunSoftAngle;

			float2 ScreenResolution;
			uint32_t SceneDepthTexture;
			uint32_t SceneShadowTexture;

			uint32_t BlueNoiseTexture;
			uint32_t FrameID;
			float2 __Pad;
		};
		static_assert(sizeof(ShadowUniforms_s) == 112, "Must match Uniforms_s in RTShadowsInline.hlsl");

		ShadowUniforms_s Uniforms;
		Uniforms.CamToWorld = InverseViewProjection;
		Uniforms.SunDirection = LightDirection;
		Uniforms.SunSoftAngle = SunSoftAngle;
		Uniforms.ScreenResolution = float2(static_cast<float>(Screen.Width), static_cast<float>(Screen.Height));
		Uniforms.SceneDepthTexture = RG.GetSRVIndex(SceneDepthTexture);
		Uniforms.SceneShadowTexture = RG.GetUAVIndex(ShadowTexture);
		Uniforms.BlueNoiseTexture = BlueNoiseSrvIndex;
		Uniforms.FrameID = static_cast<uint32_t>(FrameIndex);

		Ctx.SetRootSignature(G.RootSignature);
		Ctx.SetComputeRootDescriptorTable(SpaceRendererRootSigSlots::RS_UAV_TABLE);
		Ctx.SetComputeRootDescriptorTable(SpaceRendererRootSigSlots::RS_SRV_TABLE);

		Ctx.SetPipelineState(G.ShadowPSO);

		Ctx.SetComputeRootSRV(SpaceRendererRootSigSlots::RS_DRAWCONSTANTS, RG.Alloc(Uniforms));
		Ctx.SetComputeRootSRV(SpaceRendererRootSigSlots::RS_TLAS, RG.GetRaytracingScene(RaytracingSceneResource));

		Ctx.Dispatch(DivideRoundUp(Screen.Width, 8u), DivideRoundUp(Screen.Height, 8u), 1u);
	});

	const ShadowDenoiseOutputs_s DenoisedShadow = ShadowDenoiser.AddPasses(RGBuilder, ShadowDenoise, ShadowTexture, SceneDepthTexture, SceneVelocityTexture,
		SceneNormalRoughnessTexture, InverseViewProjection, uint2(Screen.Width, Screen.Height));

	const bool IsDistanceFieldView = DebugViewMode == DebugViewMode_e::GlobalDistanceFieldSlice || DebugViewMode == DebugViewMode_e::GlobalDistanceField;

	RenderGraphResourceHandle_t GlobalVolume = {};
	if (DistanceFieldScene.GetInstanceCount() > 0 || IsDistanceFieldView)
	{
		GlobalVolume = GlobalDistanceField.AddPasses(RGBuilder, PrimaryCamera->Position, DistanceFieldScene);
	}

	RenderGraphResourceHandle_t DistanceFieldAOTexture = G.DistanceFieldAORenderer.AddPass(RGBuilder, DistanceFieldAO, GlobalDistanceField, GlobalVolume,
		SceneDepthTexture, SceneNormalRoughnessTexture, InverseViewProjection, uint2(Screen.Width, Screen.Height));

	RenderGraphResourceHandle_t LitTexture = RGBuilder.CreateTexture(Screen.Width, Screen.Height, rl::RenderFormat::R16G16B16A16_FLOAT, RenderGraphResourceAccessType_e::SRV_UAV_RTV,  L"LitTexture");

	const DeferredLightingMode_e LightingMode = GetDeferredLightingMode(DebugViewMode, ShadowDenoise.Visualise);
	const float MaxConfidence = ShadowDenoise.MaxConfidence;

	RenderGraphPass_s& DeferredPass = RGBuilder.AddPass(RenderGraphPassType_e::GRAPHICS, L"Deferred Pass")
	.AccessResource(SceneColorMetallicTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneNormalRoughnessTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneEmissiveSpecularTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneAOTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(DistanceFieldAOTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneDepthTexture, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(DenoisedShadow.Shadow, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(DenoisedShadow.History, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(LitTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::DONT_CARE)
	.SetExecuteCallback([=, &InverseViewProjection](RenderGraph_s& RG, GPUContext_s& Ctx)
	{
		struct DeferredConstants_s
		{
			matrix InvViewProjection;

			float3 LightDirection;
			uint32_t SceneColorMetallicTextureIndex;

			float3 LightIrradiance;
			uint32_t SceneNormalRoughnessTextureIndex;

			float3 AmbientColor;
			uint32_t SceneEmissiveSpecularTextureIndex;

			uint32_t SceneDepthTextureIndex;
			uint32_t ShadowTextureIndex;
			uint32_t SceneAOTextureIndex;
			uint32_t DistanceFieldAOTextureIndex;

			uint32_t LightingMode;
			uint32_t ShadowHistoryTextureIndex;
			float MaxConfidence;
			float __Pad;

			uint32_t SkyIrradianceTextureIndex;
			uint32_t SkyPrefilterTextureIndex;
			uint32_t SkyEnabled;
			float SkyIntensity;

			float SkyPrefilterMaxMip;
			float3 __Pad1;
		};
		static_assert(sizeof(DeferredConstants_s) == 176, "Must match DeferredData_s in Deferred.hlsl");

		FrameBufferAlloc_s DeferredCBuf;
		DeferredConstants_s* Uniforms = RG.Alloc<DeferredConstants_s>(DeferredCBuf);

		Uniforms->InvViewProjection = InverseViewProjection;
		Uniforms->LightDirection = LightDirection;
		Uniforms->LightIrradiance = LightIrradiance;
		Uniforms->AmbientColor = AmbientLuminance * kPreExposure;

		Uniforms->SceneColorMetallicTextureIndex = RG.GetSRVIndex(SceneColorMetallicTexture);
		Uniforms->SceneNormalRoughnessTextureIndex = RG.GetSRVIndex(SceneNormalRoughnessTexture);
		Uniforms->SceneEmissiveSpecularTextureIndex = RG.GetSRVIndex(SceneEmissiveSpecularTexture);
		Uniforms->SceneDepthTextureIndex = RG.GetSRVIndex(SceneDepthTexture);
		Uniforms->ShadowTextureIndex = RG.GetSRVIndex(DenoisedShadow.Shadow);
		Uniforms->SceneAOTextureIndex = RG.GetSRVIndex(SceneAOTexture);
		Uniforms->DistanceFieldAOTextureIndex = RG.GetSRVIndex(DistanceFieldAOTexture);
		Uniforms->LightingMode = static_cast<uint32_t>(LightingMode);
		Uniforms->ShadowHistoryTextureIndex = RG.GetSRVIndex(DenoisedShadow.History);
		Uniforms->MaxConfidence = MaxConfidence;

		Uniforms->SkyIrradianceTextureIndex = Sky.IsValid() ? RG.GetSRVIndex(Sky.Irradiance) : 0u;
		Uniforms->SkyPrefilterTextureIndex = Sky.IsValid() ? RG.GetSRVIndex(Sky.Prefilter) : 0u;
		Uniforms->SkyEnabled = Sky.IsValid() ? 1u : 0u;
		Uniforms->SkyIntensity = Sky.LuminanceScale * kPreExposure;
		Uniforms->SkyPrefilterMaxMip = Sky.PrefilterMaxMip;

		Ctx.SetRootSignature(G.RootSignature);

		rl::RenderTargetView_t RTV = RG.GetRTV(LitTexture);

		Ctx.SetRenderTargets(&RTV, 1, {}); // TODO: this should be set by the graph

		rl::Viewport vp{ Screen.Width, Screen.Height };
		Ctx.SetViewports(&vp, 1);
		Ctx.SetDefaultScissor(); // Could also be captured by the command context

		Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_VIEW_BUF, ViewUniformsBuffer);
		Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_MODEL_BUF, DeferredCBuf);
		Ctx.SetGraphicsRootDescriptorTable(SpaceRendererRootSigSlots::RS_SRV_TABLE); // Root sig stuff is trickier

		Ctx.SetPipelineState(G.DeferredPSO);

		Ctx.DrawInstanced(6u, 1u, 0u, 0u);
	});

	if (Sky.IsValid())
	{
		DeferredPass.AccessResource(Sky.Irradiance, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD);
		DeferredPass.AccessResource(Sky.Prefilter, RenderGraphResourceAccessType_e::SRV, RenderGraphLoadOp_e::LOAD);
	}

	// Before particles, which would otherwise be fogged by the opaque depth behind them
	const HeightFogInfo_s* HeightFog = Scene.GetHeightFog();
	if (HeightFog && DebugViewMode == DebugViewMode_e::Lit)
	{
		HeightFogInputs_s FogInputs;
		FogInputs.SceneColor = LitTexture;
		FogInputs.SceneDepth = SceneDepthTexture;
		FogInputs.SkyPrefilter = Sky.IsValid() ? Sky.Prefilter : RenderGraphResourceHandle_t::NONE;
		FogInputs.SkyIntensity = Sky.LuminanceScale * kPreExposure;
		FogInputs.SkyPrefilterMaxMip = Sky.PrefilterMaxMip;
		FogInputs.InvViewProjection = InverseViewProjection;
		FogInputs.CameraPosition = PrimaryCamera->Position;
		FogInputs.SunDirection = LightDirection;
		FogInputs.SunIrradiance = LightIrradiance;
		FogInputs.AmbientLuminance = AmbientLuminance * kPreExposure;
		FogInputs.ScreenSize = uint2(Screen.Width, Screen.Height);

		G.FogRenderer.AddPass(RGBuilder, *HeightFog, FogInputs);
	}

	RenderGraphPass_s& TranslucentMeshDrawPass = RGBuilder.AddPass(RenderGraphPassType_e::GRAPHICS, L"Translucent Mesh Pass")
	.AccessResource(LitTexture, RenderGraphResourceAccessType_e::RTV, RenderGraphLoadOp_e::LOAD)
	.AccessResource(SceneDepthTexture, RenderGraphResourceAccessType_e::DSV, RenderGraphLoadOp_e::LOAD) // Reads only
	.SetExecuteCallback([=, &Collector](RenderGraph_s& RG, GPUContext_s& Ctx)
	{
		Ctx.SetRootSignature(G.RootSignature);
		rl::RenderTargetView_t SceneRTVs[] =
		{
			RG.GetRTV(LitTexture),
		};

		rl::DepthStencilView_t SceneDSV = RG.GetDSV(SceneDepthTexture);
		Ctx.SetRenderTargets(SceneRTVs, ARRAYSIZE(SceneRTVs), SceneDSV); // TODO: this should be set by the graph

		rl::Viewport vp{ Screen.Width, Screen.Height };
		Ctx.SetViewports(&vp, 1);
		Ctx.SetDefaultScissor(); // Could also be captured by the command context

		Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_VIEW_BUF, ViewUniformsBuffer);
		Ctx.SetGraphicsRootDescriptorTable(SpaceRendererRootSigSlots::RS_SRV_TABLE); // Root sig stuff is trickier

		for (const SpatialRenderingBatch_s& Batch : Collector.GetBatches(SpatialShaderPass_e::TRANSLUCENT))
		{
			Ctx.SetPipelineState(Batch.PSO); // TODO: check when PSO has changed in the command list
			Ctx.SetGraphicsRootSRV(SpaceRendererRootSigSlots::RS_DRAWCONSTANTS, Batch.DynamicUniforms);
			Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_MODEL_BUF, Batch.MeshUniforms);
			Ctx.SetGraphicsRootCBV(SpaceRendererRootSigSlots::RS_MAT_BUF, Batch.MaterialUniforms);

			Ctx.SetIndexBuffer(Batch.IndexBuffer, Batch.IndexBufferFormat, 0);
			Ctx.DrawIndexedInstanced(Batch.IndexCount, 1, Batch.IndexOffset, 0, 0);
		}
	});


	G.ParticleRenderer.AddPass(RGBuilder, Scene.GetParticleSystems(), LitTexture, SceneDepthTexture, ViewUniformsBuffer, uint2(Screen.Width, Screen.Height), EffectDeltaSeconds, FrameIndex, OriginShift,
		GlobalDistanceField, GlobalVolume);

	RenderGraphResourceHandle_t BackBufferTexture = RGBuilder.RefBackBufferTexture(Screen.RenderView->GetCurrentBackBufferTexture(), Screen.RenderView->GetCurrentBackBufferRTV(), rl::ResourceTransitionState::RENDER_TARGET, Screen.RenderView->Width, Screen.RenderView->Height);

	if (DebugViewMode == DebugViewMode_e::Lit || DebugViewMode == DebugViewMode_e::Lighting)
	{
		// The scene buffer is pre-exposed, so the camera's exposure divides that back out
		const float Exposure = ExposureFromEV100(PrimaryCamera->ExposureEV100) / kPreExposure;

		if (DebugViewMode == DebugViewMode_e::Lit)
		{
			G.BloomRenderer.AddPass(RGBuilder, LitTexture, uint2(Screen.Width, Screen.Height), Exposure);
		}

		// Visualised values are written as is
		const bool IsVisualise = LightingMode == DeferredLightingMode_e::Variance || LightingMode == DeferredLightingMode_e::Confidence;
		G.TonemapRenderer.AddPass(RGBuilder, IsVisualise ? TonemapMode_e::None : TonemapMode_e::ACES, LitTexture, BackBufferTexture, Exposure);
	}
	else if (IsDistanceFieldView)
	{
		const DistanceFieldVisualiseMode_e VisualiseMode = DebugViewMode == DebugViewMode_e::GlobalDistanceFieldSlice ? DistanceFieldVisualiseMode_e::GlobalSlice : DistanceFieldVisualiseMode_e::GlobalTrace;
		const RenderGraphResourceHandle_t VisualiseTexture = G.DistanceFieldVisualiseRenderer.AddPass(RGBuilder, VisualiseMode, DistanceFieldVisualise, GlobalDistanceField, GlobalVolume, InverseViewProjection, uint2(Screen.Width, Screen.Height));

		// The visualisation is already display ready, so this is a straight copy
		G.TonemapRenderer.AddPass(RGBuilder, TonemapMode_e::None, VisualiseTexture, BackBufferTexture);
	}
	else
	{
		DebugViewInputs_s DebugViewInputs = {};
		DebugViewInputs.SceneColorMetallic = SceneColorMetallicTexture;
		DebugViewInputs.SceneNormalRoughness = SceneNormalRoughnessTexture;
		DebugViewInputs.SceneEmissiveSpecular = SceneEmissiveSpecularTexture;
		DebugViewInputs.SceneDepth = SceneDepthTexture;
		DebugViewInputs.SceneAO = SceneAOTexture;
		DebugViewInputs.DistanceFieldAO = DistanceFieldAOTexture;
		DebugViewInputs.Frame = static_cast<uint32_t>(FrameIndex);
		DebugViewInputs.Time = static_cast<float>(EffectSeconds);

		G.DebugViewRenderer.AddPass(RGBuilder, DebugViewMode, DebugViewInputs, BackBufferTexture);
	}

	G.DebugDrawRenderer.AddPass(RGBuilder, Collector, BackBufferTexture, SceneDepthTexture, ViewUniformsBuffer, uint2(Screen.Width, Screen.Height));

	RenderGraph_s Graph = RGBuilder.Build();

	// Distance field instances were updated above, after the app uploaded its buffers
	rl::UploadBuffers(clGroup.CreateCommandList());

	Graph.Execute(&clGroup);

	PrevViewProjection = ViewProjection;

	ShadowDenoiser.EndFrame();
}

void SpaceRenderer_c::ResetTemporalHistory()
{
	HasPrevView = false;
	ShadowDenoiser.ResetHistory();
}

rl::RootSignature_t SpaceRenderer_c::GetRootSignature()
{
	ASSERTMSG(G.RootSignature.IsValid(), "SpaceRenderer has not been initialized");

	return G.RootSignature;
}

const rl::GraphicsPipelineTargetDesc& SpaceRenderer_c::GetMaterialPipelineTargetDesc(SpatialShaderPass_e Pass)
{
	static rl::GraphicsPipelineTargetDesc OpaqueMaterialPipelineTargetDesc = rl::GraphicsPipelineTargetDesc(
		{ 
			rl::RenderFormat::R16G16B16A16_FLOAT, // Albedo + Metallic
			rl::RenderFormat::R16G16B16A16_FLOAT, // Normal + Roughness
			rl::RenderFormat::R16G16B16A16_FLOAT, // Emissive + Specular
			rl::RenderFormat::R8_UNORM, // AO
			rl::RenderFormat::R16G16B16A16_FLOAT, // Velocity + previous view depth
		},
		{
			rl::BlendMode::None(),
			rl::BlendMode::None(),
			rl::BlendMode::None(),
			rl::BlendMode::None(),
			rl::BlendMode::None(),
		}, 
		GetMaterialPipelineDepthFormat());

	static rl::GraphicsPipelineTargetDesc TranslucentMaterialPipelineTargetDesc = rl::GraphicsPipelineTargetDesc(
		{
			rl::RenderFormat::R16G16B16A16_FLOAT, // Albedo + Metallic
		},
		{
			rl::BlendMode::Default(),
		},
		GetMaterialPipelineDepthFormat());

	switch (Pass)
	{
	case SpatialShaderPass_e::MAIN:
		return OpaqueMaterialPipelineTargetDesc;
	case SpatialShaderPass_e::TRANSLUCENT:
		return TranslucentMaterialPipelineTargetDesc;
	}

	ASSERT0MSG("[SpaceRenderer_c::GetMaterialPipelineTargetDesc] Invalid shader pass");
	return OpaqueMaterialPipelineTargetDesc;
}

const rl::RenderFormat SpaceRenderer_c::GetMaterialPipelineDepthFormat()
{
	return rl::RenderFormat::D32_FLOAT;
}
