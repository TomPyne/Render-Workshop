#pragma once

#include <SurfMath.h>

#include <vector>

struct EntityHandle_s
{
	u32 Index = 0;
	u32 Generation = 0;

	bool operator==(const EntityHandle_s&) const = default;
};

class EntityRegistry_c
{
public:
	EntityHandle_s Create();
	void Destroy(EntityHandle_s Handle);
	bool IsAlive(EntityHandle_s Handle) const;

	// Upper bound on handle indices, for stores that size a sparse table
	u32 GetSlotCount() const { return static_cast<u32>(Generations.size()); }

	void Clear();

private:
	std::vector<u32> Generations;
	std::vector<u32> FreeSlots;
};
