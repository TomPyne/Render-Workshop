#include "HealthStore.h"

void HealthStore_c::Add(EntityHandle_s Entity, float Health)
{
	if (Entity.Generation == 0)
		return;

	if (Entity.Index >= Sparse.size())
	{
		Sparse.resize(Entity.Index + 1);
	}

	// A stale owner left in the slot is overwritten in place
	u32& Entry = Sparse[Entity.Index];
	if (Entry != 0)
	{
		Owners[Entry - 1] = Entity;
		Values[Entry - 1] = Health;
		return;
	}

	Owners.push_back(Entity);
	Values.push_back(Health);
	Entry = static_cast<u32>(Values.size());
}

void HealthStore_c::Remove(EntityHandle_s Entity)
{
	const u32* Entry = Find(Entity);
	if (!Entry)
		return;

	const u32 Dense = *Entry - 1;
	const u32 Last = static_cast<u32>(Values.size() - 1);
	Owners[Dense] = Owners[Last];
	Values[Dense] = Values[Last];
	Sparse[Owners[Dense].Index] = Dense + 1;
	Sparse[Entity.Index] = 0;

	Owners.pop_back();
	Values.pop_back();
}

bool HealthStore_c::Has(EntityHandle_s Entity) const
{
	return Find(Entity) != nullptr;
}

void HealthStore_c::ApplyDamage(EntityHandle_s Entity, float Amount)
{
	if (const u32* Entry = Find(Entity))
	{
		Values[*Entry - 1] -= Amount;
	}
}

float HealthStore_c::Get(EntityHandle_s Entity) const
{
	const u32* Entry = Find(Entity);
	return Entry ? Values[*Entry - 1] : 0.0f;
}

void HealthStore_c::Clear()
{
	Sparse.clear();
	Owners.clear();
	Values.clear();
}

const u32* HealthStore_c::Find(EntityHandle_s Entity) const
{
	if (Entity.Index >= Sparse.size())
		return nullptr;

	const u32& Entry = Sparse[Entity.Index];
	return Entry != 0 && Owners[Entry - 1] == Entity ? &Entry : nullptr;
}
