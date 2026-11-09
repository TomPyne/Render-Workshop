#include "AIGymFlowComponent.h"

#include <Input/Input.h>
#include <Rendering/RenderScene.h>
#include <Space/Space.h>

#include <cstdlib>

void AIGymFlowComponent_c::OnCreate()
{
	Super::OnCreate();

	if (!IsActiveFlow())
		return;

	Space_c* Space = GetSpace();
	if (!Space)
		return;

	NavGrid.Build(*Space);
	EnemyManager.Init(*Space, NavGrid, Entities, Health);
	ProjectileManager.Init(Health);

	if (RenderScene_s* RenderScene = GetRenderScene())
		RenderScene->RegisterRenderable(&ProjectileManager);
}

void AIGymFlowComponent_c::Update(float Delta)
{
	Super::Update(Delta);

	if (!IsActiveFlow())
		return;

	EnemyManager.Update(Delta);
	ProjectileManager.Update(Delta);

	// Temporary for check 2
	if (Input::IsKeyPressed(KeyCode_e::_J) && EnemyManager.GetLiveCount() > 0)
	{
		const size_t Index = static_cast<size_t>(std::rand() % EnemyManager.GetLiveCount());
		ProjectileManager.Fire(float3(0.0f, 10.0f, 0.0f), EnemyManager.GetPosition(Index), 150.0f, 10.0f, EnemyManager.GetEntity(Index));
	}
}

void AIGymFlowComponent_c::PreDestroy()
{
	if (RenderScene_s* RenderScene = GetRenderScene())
		RenderScene->UnregisterRenderable(&ProjectileManager);

	ProjectileManager.Shutdown();
	EnemyManager.Shutdown();
	Health.Clear();
	Entities.Clear();

	Super::PreDestroy();
}
