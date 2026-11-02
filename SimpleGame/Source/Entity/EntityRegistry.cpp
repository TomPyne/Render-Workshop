#include "EntityRegistry.h"

EntityHandle_s EntityRegistry_c::Create()
{
	if (FreeSlots.empty())
	{
		Generations.push_back(1);
		return { static_cast<u32>(Generations.size() - 1), 1 };
	}

	const u32 Index = FreeSlots.back();
	FreeSlots.pop_back();
	return { Index, Generations[Index] };
}

void EntityRegistry_c::Destroy(EntityHandle_s Handle)
{
	if (!IsAlive(Handle))
		return;

	u32& Generation = Generations[Handle.Index];
	Generation = Generation + 1 == 0 ? 1 : Generation + 1;
	FreeSlots.push_back(Handle.Index);
}

bool EntityRegistry_c::IsAlive(EntityHandle_s Handle) const
{
	return Handle.Generation != 0 && Handle.Index < Generations.size() && Generations[Handle.Index] == Handle.Generation;
}

void EntityRegistry_c::Clear()
{
	Generations.clear();
	FreeSlots.clear();
}
