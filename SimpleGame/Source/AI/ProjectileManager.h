#pragma once

#include "Entity/EntityRegistry.h"

#include <Rendering/IRenderable.h>
#include <SurfMath.h>

#include <vector>

class HealthStore_c;

// Owns every shot in flight. Shots are visual only, the target takes the damage once the travel time has passed.
class ProjectileManager_c : public IRenderable_c
{
public:
	void Init(HealthStore_c& InHealth);
	void Update(float Delta);
	void Shutdown();

	void Fire(float3 Origin, float3 Destination, float Speed, float Damage, EntityHandle_s Target);

	int GetInFlightCount() const { return static_cast<int>(Shots.size()); }

	// Begin IRenderable_c interface
	virtual void Render(SpatialRenderingCollector_s& Collector) override;
	// End IRenderable_c interface

	float TracerLength = 3.0f;
	float4 TracerColor = float4(1.0f, 0.8f, 0.3f, 1.0f);

private:
	// Position is computed from time, so another path shape only needs a second formula
	struct Shot_s
	{
		float3 Origin;
		float3 Destination;
		float StartTime = 0.0f;
		float Speed = 0.0f;
		float Damage = 0.0f;
		EntityHandle_s Target;
	};

	float GetTravelled(const Shot_s& Shot) const { return (Time - Shot.StartTime) * Shot.Speed; }

	HealthStore_c* Health = nullptr;
	std::vector<Shot_s> Shots;
	float Time = 0.0f;
};
