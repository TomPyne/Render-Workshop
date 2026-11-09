#include "ProjectileManager.h"

#include "Entity/HealthStore.h"

#include <Logging/Logging.h>
#include <Rendering/DebugDraw.h>

void ProjectileManager_c::Init(HealthStore_c& InHealth)
{
	Health = &InHealth;
}

void ProjectileManager_c::Shutdown()
{
	Shots.clear();
	Time = 0.0f;
}

void ProjectileManager_c::Fire(float3 Origin, float3 Destination, float Speed, float Damage, EntityHandle_s Target)
{
	Shots.push_back({ Origin, Destination, Time, Speed, Damage, Target });
}

void ProjectileManager_c::Update(float Delta)
{
	if (!Health)
		return;

	Time += Delta;

	for (size_t Index = 0; Index < Shots.size();)
	{
		const Shot_s& Shot = Shots[Index];
		const float Distance = Length(Shot.Destination - Shot.Origin);
		if (GetTravelled(Shot) < Distance)
		{
			++Index;
			continue;
		}

		Health->ApplyDamage(Shot.Target, Shot.Damage);

		// Temporary for check 2
		const float Expected = Shot.Speed > 0.0f ? Distance / Shot.Speed : 0.0f;
		if (Health->Has(Shot.Target))
			LOGINFO("[Projectiles] Shot arrived after %.3f s (expected %.3f s), target health %.1f", Time - Shot.StartTime, Expected, Health->Get(Shot.Target));
		else
			LOGINFO("[Projectiles] Shot arrived after %.3f s (expected %.3f s), target gone, no damage", Time - Shot.StartTime, Expected);

		Shots[Index] = Shots.back();
		Shots.pop_back();
	}
}

void ProjectileManager_c::Render(SpatialRenderingCollector_s& Collector)
{
	for (const Shot_s& Shot : Shots)
	{
		const float3 Offset = Shot.Destination - Shot.Origin;
		const float Distance = Length(Offset);
		if (Distance <= 0.0f)
			continue;

		const float3 Direction = Offset / Distance;
		const float Head = Min(GetTravelled(Shot), Distance);
		const float Tail = Max(Head - TracerLength, 0.0f);
		DebugLine(Collector, Shot.Origin + Direction * Tail, Shot.Origin + Direction * Head, TracerColor);
	}
}
