#pragma once

#include "Object/Object.h"

#include "Rendering/RenderScene.h"

#include <SurfMath.h>

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

class CameraComponent_c;
class ControllerComponent_c;
class IRenderable_c;
class IPhysical_c;
class Level_c;
class MaterialShader_c;

class Space_c : public std::enable_shared_from_this<Space_c>
{
public:

	RenderScene_s RenderScene;

	void Update(float Delta);

	// Objects ////////////////////////////////////////////////////////////////////////////////////
	template<class ObjectType>
	std::shared_ptr<ObjectType> CreateObject()
	{
		static_assert(std::is_same_v<ObjectType, typename ObjectType::Self>, "Object class is missing an OBJECT_BODY declaration");

		std::shared_ptr<ObjectType> NewObject = std::make_shared<ObjectType>(ObjectArgs_s{this});
		Objects.push_back(NewObject);
		NewObject->OnConstruct();
		NewObject->OnCreate();
		return NewObject;
	}

	// OnDestroy runs straight away. During Update the object stays in the list, skipped, until the update ends.
	void DestroyObject(Object_c* Object);

	// Includes objects destroyed during the current update until it ends
	size_t GetObjectCount() const { return Objects.size(); }

	// Skips destroyed objects. Function must not create or destroy objects.
	template<class Func>
	void ForEachObject(Func&& Function) const
	{
		for (const std::shared_ptr<Object_c>& Object : Objects)
		{
			if (!Object->IsDestroyed())
			{
				Function(Object.get());
			}
		}
	}

	// Walks every object, so only for rare lookups such as spawning, never per frame.
	template<class ComponentType>
	void GetComponentsOfType(std::vector<ComponentType*>& OutComponents) const
	{
		for (const std::shared_ptr<Object_c>& Object : Objects)
		{
			Object->GetComponents(OutComponents);
		}
	}

	// Origin /////////////////////////////////////////////////////////////////////////////////////
	// Where zero in the drawn world really is. Everything in the Space is placed relative to it, so that floats stay
	// accurate near the camera. Moves every object, so anything kept across a move should be stored as a true position.
	// Not for use during Update.
	void SetOrigin(const double3& NewOrigin);
	const double3& GetOrigin() const { return Origin; }

	float3 ToDrawnPosition(const double3& TruePosition) const { return float3(TruePosition - Origin); }
	double3 ToTruePosition(const float3& DrawnPosition) const { return Origin + double3(DrawnPosition); }

	// Factory ////////////////////////////////////////////////////////////////////////////////////
	template<class ObjectType>
	void RegisterObjectClass()
	{
		static_assert(std::is_same_v<ObjectType, typename ObjectType::Self>, "Object class is missing an OBJECT_BODY declaration");

		ObjectFactoryCallbacks[std::wstring(ObjectType::StaticClassName())] = [](const ObjectArgs_s& Args) -> std::shared_ptr<Object_c>
		{
			return std::make_shared<ObjectType>(Args);
		};
	}

	template<class ComponentType>
	void RegisterComponentClass()
	{
		static_assert(std::is_same_v<ComponentType, typename ComponentType::Self>, "Component class is missing an OBJECTCOMPONENT_BODY declaration");

		ComponentFactoryCallbacks[std::wstring(ComponentType::StaticClassName())] = [](const ObjectComponentArgs_s& Args) -> std::shared_ptr<ObjectComponent_c>
		{
			return std::make_shared<ComponentType>(Args);
		};
	}
	
	std::shared_ptr<Object_c> ConstructObjectByName(const std::wstring& ClassName, const JsonValue_s* const Data = nullptr);
	std::shared_ptr<ObjectComponent_c> ConstructComponentByName(Object_c* Owner, const std::wstring& ClassName, const JsonValue_s* const Data = nullptr);
	std::shared_ptr<Object_c> CreateObjectByName(const std::wstring& ClassName, const JsonValue_s* const Data = nullptr);
	std::shared_ptr<ObjectComponent_c> CreateComponentByName(Object_c* Owner, const std::wstring& ClassName, const JsonValue_s* const Data = nullptr);

	// Level //////////////////////////////////////////////////////////////////////////////////////
	template<class LevelType>
	Level_c* LoadLevel()
	{
		std::shared_ptr<LevelType> NewLevel = std::make_shared<LevelType>(shared_from_this());
		Levels.push_back(NewLevel);
		LoadLevelInternal(NewLevel.get(), L"");
		return NewLevel.get();
	}

	Level_c* LoadLevel(const struct Path_s& Path);

	void UnloadLevel(Level_c* InLevel);

	// Camera /////////////////////////////////////////////////////////////////////////////////////
	void PushCameraComponent(CameraComponent_c* Camera);
	void PopCameraComponent(CameraComponent_c* Camera);
	CameraComponent_c* GetCamera() const;

	// Controllers ////////////////////////////////////////////////////////////////////////////////
	void PushControllerComponent(ControllerComponent_c* Controller);
	void PopControllerComponent(ControllerComponent_c* Controller);
	ControllerComponent_c* GetController() const;
	bool IsControllerActive(const ControllerComponent_c* Controller) const;

	// Tracing ////////////////////////////////////////////////////////////////////////////////////
	void RegisterPhysical(IPhysical_c* Physical);
	void UnregisterPhysical(IPhysical_c* Physical);
	// The trace and its hits are in drawn positions
	void Trace(struct IntersectionCtx_s& Context) const;

protected:

	std::vector<std::shared_ptr<Object_c>> Objects;
	std::vector<std::shared_ptr<Level_c>> Levels;

	double3 Origin = double3(0.0);

	bool Updating = false;
	bool HasPendingDestroy = false;

	// Camera
	std::vector<std::weak_ptr<CameraComponent_c>> CameraStack;

	// Controllers
	std::vector<std::weak_ptr<ControllerComponent_c>> ControllerStack;

	// Tracing
	std::vector<IPhysical_c*> PhysicalComponents;

	void LoadLevelInternal(Level_c* InLevel, const std::wstring& LevelPath);

	// Keeps the RenderScene's camera in step with the top of the camera stack
	void UpdateRenderSceneCamera(const CameraComponent_c* PrevActiveCamera);

private:

	std::unordered_map<std::wstring, std::function<std::shared_ptr<Object_c>(const ObjectArgs_s&)>> ObjectFactoryCallbacks;
	std::unordered_map<std::wstring, std::function<std::shared_ptr<ObjectComponent_c>(const ObjectComponentArgs_s&)>> ComponentFactoryCallbacks;

	friend class SpaceRenderer_c;
};