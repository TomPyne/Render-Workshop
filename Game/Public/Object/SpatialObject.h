#pragma once

#include "Object/Object.h"

#include "Utility/Transform.h"

#include <SurfMath.h>

class SpatialObject_c : public Object_c
{
	OBJECT_BODY(SpatialObject_c, Object_c)

	SpatialObject_c(const ObjectArgs_s& Args);

	// Begin Object_c interface
	virtual void VisitProperties(PropertyVisitor_c& Visitor) override;
	virtual void OnDestroy() override;
	// End Object_c interface

	// Local to the parent, or world when there is no parent
	const Transform_s& GetTransform() const { return Transform; }

	matrix GetWorldMatrix() const;
	float3 GetWorldPosition() const { return GetWorldMatrix().r[3].xyz; }
	quat GetWorldRotation() const;

	// The local transform is kept, so the object follows its new parent rather than holding its world placement
	void SetParent(SpatialObject_c* NewParent);
	SpatialObject_c* GetParent() const { return Parent.lock().get(); }
	const std::vector<std::weak_ptr<SpatialObject_c>>& GetChildren() const { return Children; }

	// Each setter calls OnTransformed on the spatial components, as their world matrix includes this transform
	void SetPosition(const float3& NewPosition);
	void SetRotation(const float3& NewRotation);
	void SetRotation(quat NewRotation);
	void SetScale(const float3& NewScale);
	void SetScale(float NewScale);

	void Translate(const float3& Translation);

	void Rotate(quat Delta);
	void RotateLocal(quat Delta);

	// Call after a teleport, resets motion on every spatial component as their world matrix includes this transform
	void ResetMotion();

	// For the Space, when its origin moves by Shift. Only for objects without a parent, as children follow theirs.
	void ApplyOriginShift(const double3& Shift);

protected:
	Transform_s Transform;

private:
	// Recurses into children, as their world matrix includes this transform
	void NotifyComponentsTransformed();

	// What rounding took off Position in the last origin shift, so shifting out and back returns to the same place
	float3 ShiftRemainder = float3(0.0f);

	std::weak_ptr<SpatialObject_c> Parent;
	std::vector<std::weak_ptr<SpatialObject_c>> Children;
};