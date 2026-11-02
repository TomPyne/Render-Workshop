#pragma once

#include "Entity/EntityRegistry.h"

#include <vector>

class HealthStore_c
{
public:
	void Add(EntityHandle_s Entity, float Health);
	void Remove(EntityHandle_s Entity);
	bool Has(EntityHandle_s Entity) const;

	void ApplyDamage(EntityHandle_s Entity, float Amount);

	float Get(EntityHandle_s Entity) const;

	void Clear();

private:
	// The entity's sparse entry, or null when it has no health
	const u32* Find(EntityHandle_s Entity) const;

	std::vector<u32> Sparse;
	std::vector<EntityHandle_s> Owners;
	std::vector<float> Values;
};
