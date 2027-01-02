#include "Core/GameApp.h"

#include "Assets/AssetManager.h"
#include "Assets/MaterialManager.h"
#include "Core/WindowsPlatform.h"
#include "Editor/SceneEditor.h"
#include "Input/Input.h"
#include "Level/LevelInstanceObject.h"
#include "Object/CameraComponent.h"
#include "Object/DebugCameraObject.h"
#include "Object/DirectionalLightComponent.h"
#include "Object/FlyControllerComponent.h"
#include "Object/HeightFogComponent.h"
#include "Object/MeshComponent.h"
#include "Object/ParticleSystemComponent.h"
#include "Object/RuntimeMeshComponent.h"
#include "Object/SkylightComponent.h"
#include "Rendering/Materials.h"
#include "Rendering/SpaceRenderer.h"
#include "Game/Private/Rendering/Materials/BRDFMaterial.h"
#include "Space/Space.h"
#include "Tools/PerfStats.h"
#include "Tools/ScreenshotRun.h"


#include <RenderImGui/imgui/imgui.h>
#include <RenderImGui/imgui/backends/imgui_impl_win32.h>
#include <RenderImGui/ImGuizmo/ImGuizmo.h>
#include <RenderImGui/Source/Public/imgui_impl_render.h>
#include <Render/Render.h>
#include <Shared/FileUtils/PathUtils.h>
#include <Shared/Jobs/JobSystem.h>
#include <Shared/Logging/Logging.h>
#include <Shared/StringUtils/StringUtils.h>

static CommandLineValue_c<std::string> DefaultLevel("DefaultLevel", "", "Startup level");
static CommandLineSwitch_c EditorMode("editor", "Start in editor mode: objects do not tick, outliner and inspector open");

GameApp_c* GApp;

GameApp_c::GameApp_c()
	: SceneEditor(std::make_unique<SceneEditor_c>())
{}

GameApp_c::~GameApp_c()
{}

bool GameApp_c::Init()
{
	if (ScreenshotRun_c::IsRequested())
	{
		LoggingEnableConsole(true);
		ScreenshotRun = std::make_unique<ScreenshotRun_c>();
	}

	// First so Shutdown is always balanced, it runs even when Init fails
	JobSystemInit({ .ReservedThreads = 1 });

	for (const ContentMount_s& Mount : GetContentMounts())
	{
		rl::AddShaderIncludeMount(WideToNarrow(Mount.Name).c_str(), WideToNarrow(Mount.Directory).c_str());
	}

	rl::RenderInitParams Params = GetAppRenderParams();	

	if (!rl::Render_Init(Params))
	{
		return false;
	}

	HWND Hwnd = (HWND)GetMainWindowHandle();

	MainRenderView = rl::CreateRenderViewPtr((intptr_t)Hwnd);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGui_ImplWin32_Init(Hwnd);
	ImGui_ImplRender_Init(rl::RenderFormat::R8G8B8A8_UNORM);

	ImGui_ImplRender_NewFrame();

	Clock = {};

	AssetManager = std::make_unique<AssetManager_c>();

	if (IsEditorMode())
	{
		SceneEditor->OpenDefaultWindows();
	}

	return true;
}

void GameApp_c::Main()
{
	PreUpdate();

	if (ScreenshotRun)
	{
		if (!ScreenshotCameraPlaced && !ScreenshotRun->PlaceCamera(*Space, *DefaultCamera))
		{
			RequestExit(1);
			return;
		}
		ScreenshotCameraPlaced = true;
		ScreenshotRun->BeginFrame();
	}

	const float DeltaSeconds = ScreenshotRun ? ScreenshotRun_c::StepSeconds : Clock.GetDeltaSeconds();
	PerfStats::RecordFrame(DeltaSeconds);

	PerfStats::BeginUpdate();
	Update(DeltaSeconds);
	PerfStats::EndUpdate();

	ImGuiUpdate();

	PerfStats::BeginRender();
	Render();
	PerfStats::EndRender();
}

void GameApp_c::Shutdown()
{
	// Before anything jobs write into. Running loads finish, queued ones are discarded
	JobSystemShutdown();

	AssetManager.reset();
	SpaceRenderer.reset();
	rl::Render_ShutDown();
}

std::shared_ptr<SpaceRenderer_c> GameApp_c::CreateSpaceRenderer() const
{
	return std::make_shared<SpaceRenderer_c>();
}

void GameApp_c::RegisterClasses()
{
	if (!Space)
		return;

	// Objects
	Space->RegisterObjectClass<MeshObject_c>();
	Space->RegisterObjectClass<RuntimeMeshObject_c>();
	Space->RegisterObjectClass<SpatialObject_c>();
	Space->RegisterObjectClass<DebugCameraObject_c>();
	Space->RegisterObjectClass<LevelInstanceObject_c>();

	// Components
	Space->RegisterComponentClass<CameraComponent_c>();
	Space->RegisterComponentClass<FlyControllerComponent_c>();
	Space->RegisterComponentClass<MeshComponent_c>();
	Space->RegisterComponentClass<ParticleSystemComponent_c>();
	Space->RegisterComponentClass<SkylightComponent_c>();
	Space->RegisterComponentClass<DirectionalLightComponent_c>();
	Space->RegisterComponentClass<HeightFogComponent_c>();

	// Materials
	MaterialManager::RegisterMaterialShaderClass<DefaultMaterialShader_c>(L"DefaultMaterialShader");
	MaterialManager::RegisterMaterialShaderClass<ErrorMaterialShader_c>(L"ErrorMaterialShader");
	MaterialManager::RegisterMaterialShaderClass<BRDFMaterialShader_c>(L"DefaultBRDFMaterialShader");
}

void GameApp_c::Load()
{
	Space = std::make_shared<Space_c>();
	RegisterClasses();

	SpaceRenderer = CreateSpaceRenderer();
	SpaceRenderer->Init();
	SpaceRenderer->RegisterOverlay(SceneEditor.get());

	if (ScreenshotRun)
	{
		SpaceRenderer->FixedEffectStepSeconds = ScreenshotRun_c::StepSeconds;
		SpaceRenderer->DebugDraw = ScreenshotRun->ShowsUI();
	}

	AssetManager->Init();

	DefaultCamera = Space->CreateObject<DebugCameraObject_c>();
	DefaultCamera->SetPosition(float3{ 0.0f, 20.0f, -50.0f });
	DefaultCamera->SetRotation(float3{ ConvertToRadians(20.0f), 0.0f, 0.0f });

	if (DefaultLevel.IsSet())
	{
		AssetPath_s DefaultLevelPath(DefaultLevel.Get());
		if (Space)
		{
			Space->LoadLevel(DefaultLevelPath);
		}
	}
}

void GameApp_c::PreUpdate()
{
	Clock.Tick();

	// From last frame's ImGui::NewFrame, as this frame's UI is built after Update
	const ImGuiIO& IO = ImGui::GetIO();
	Input::SetUIWantsMouse(IO.WantCaptureMouse);
	Input::SetUIWantsKeyboard(IO.WantCaptureKeyboard);

	Input::NewFrame();
}

void GameApp_c::Update(float Delta)
{
	if (IsEditorMode())
	{
		// Only the default camera ticks, so the scene can still be flown around
		if (DefaultCamera)
		{
			DefaultCamera->Update(Delta);
		}
		return;
	}

	if (Space)
	{
		Space->Update(Delta);
	}
}

bool GameApp_c::IsEditorMode() const
{
	return EditorMode.Get();
}

void GameApp_c::Render()
{
	rl::Render_BeginFrame();

	ImGui_ImplRender_NewFrame();
	ImGui::Render();

	ImRenderFrameData* FrameData = ImGui_ImplRender_PrepareFrameData(ImGui::GetDrawData());

	rl::Render_BeginRenderFrame();

	rl::CommandListSubmissionGroup CLGroup(rl::CommandListType::GRAPHICS);

	rl::CommandList* MainCL = CLGroup.CreateCommandList();

	rl::UploadBuffers(MainCL);

	MainCL->TransitionResource(MainRenderView->GetCurrentBackBufferTexture(), rl::ResourceTransitionState::PRESENT, rl::ResourceTransitionState::RENDER_TARGET);

	MainRenderView->ClearCurrentBackBufferTarget(MainCL);

	if (Space && SpaceRenderer)
	{
		SpaceRendererScreenInfo_s Info = {};
		Info.Width = MainRenderView->Width;
		Info.Height = MainRenderView->Height;
		Info.RenderView = MainRenderView.get();
		SpaceRenderer->RenderSpace(Info, Space.get(), CLGroup);
	}

	rl::CommandList* PostCL = CLGroup.CreateCommandList();

	PostCL->SetRootSignature(ImGui_ImplRender_GetRootSignature());

	rl::RenderTargetView_t BackBufferRtv = MainRenderView->GetCurrentBackBufferRTV();

	PostCL->SetRenderTargets(&BackBufferRtv, 1, rl::DepthStencilView_t::INVALID);

	if (!ScreenshotRun || ScreenshotRun->ShowsUI())
	{
		ImGui_ImplRender_RenderDrawData(FrameData, ImGui::GetDrawData(), PostCL);
	}

	ImGui_ImplRender_ReleaseFrameData(FrameData);

	PostCL->TransitionResource(MainRenderView->GetCurrentBackBufferTexture(), rl::ResourceTransitionState::RENDER_TARGET, rl::ResourceTransitionState::PRESENT);

	CLGroup.Submit();

	rl::Render_EndFrame();

	if (ScreenshotRun && ScreenshotRun->IsLastFrame())
	{
		const bool Saved = ScreenshotRun->Save(MainRenderView->GetCurrentBackBufferTexture(), rl::ResourceTransitionState::PRESENT);
		RequestExit(Saved ? 0 : 1);
	}

	MainRenderView->Present(true);
}

void GameApp_c::ImGuiUpdate()
{
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	ImGuizmo::BeginFrame();
}

void GameApp_c::DrawViewModeMenu()
{
	if (!SpaceRenderer)
		return;

	if (ImGui::BeginMenu("View Mode"))
	{
		for (uint32_t ModeIt = 0; ModeIt < static_cast<uint32_t>(DebugViewMode_e::Count); ModeIt++)
		{
			const DebugViewMode_e Mode = static_cast<DebugViewMode_e>(ModeIt);
			if (ImGui::MenuItem(GetDebugViewModeName(Mode), nullptr, SpaceRenderer->DebugViewMode == Mode))
			{
				SpaceRenderer->DebugViewMode = Mode;
			}
		}
		ImGui::Separator();
		ImGui::MenuItem("Debug Draw", nullptr, &SpaceRenderer->DebugDraw);
		ImGui::EndMenu();
	}
}

void GameApp_c::DrawEditorMenu()
{
	SceneEditor->DrawMenu();
}

void GameApp_c::DrawEditorWindows()
{
	SceneEditor->DrawWindows(Space.get());
}

void GameApp_c::Resize(int Width, int Height)
{
	MainRenderView->Resize(Width, Height);

	if (SpaceRenderer)
	{
		SpaceRenderer->ResetTemporalHistory();
	}
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT GameApp_c::HandleWindowsMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	Input::Win_InputHandler((void*)hWnd, msg, wParam, lParam);
	ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam);
	return 0;
}

uint2 GameApp_c::GetScreenSize() const
{
	if (MainRenderView)
	{
		return uint2(MainRenderView->Width, MainRenderView->Height);
	}
	return uint2(0,0);
}

AssetManager_c* GameApp_c::GetAssetManager() const
{
	return AssetManager.get();
}

rl::RenderInitParams GameApp_c::GetAppRenderParams() const
{
	rl::RenderInitParams Params = {};
	Params.DebugEnabled = true;
	return Params;
}
