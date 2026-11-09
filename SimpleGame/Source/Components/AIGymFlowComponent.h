#pragma once

#include "AI/EnemyManager.h"
#include "AI/NavGrid.h"
#include "AI/ProjectileManager.h"
#include "Components/GameFlowComponent.h"
#include "Entity/EntityRegistry.h"
#include "Entity/HealthStore.h"

// Runs the AI gym: spawns enemies from nests and sends them to death volumes
class AIGymFlowComponent_c : public GameFlowComponent_c
{
	OBJECTCOMPONENT_BODY(AIGymFlowComponent_c, GameFlowComponent_c)

	// Begin ObjectComponent_c
	virtual void OnCreate() override;
	virtual void Update(float Delta) override;
	virtual void PreDestroy() override;
	// End ObjectComponent_c

protected:
	EntityRegistry_c Entities;
	HealthStore_c Health;
	NavGrid_c NavGrid;
	EnemyManager_c EnemyManager;
	ProjectileManager_c ProjectileManager;
};
