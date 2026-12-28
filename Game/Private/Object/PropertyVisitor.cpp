#include "Object/PropertyVisitor.h"

#include "Utility/Transform.h"

#include <Shared/FileUtils/JsonHelpers.h>
#include <Shared/FileUtils/JsonValue.h>

// Far from zero a float rounds to a few millimetres, so an axis that wasn't edited keeps its exact value
static float ApplyPositionEdit(float Position, float Shown, float Edited, double Origin)
{
	return Edited == Shown ? Position : static_cast<float>(static_cast<double>(Edited) - Origin);
}

bool VisitTransformProperties(PropertyVisitor_c& Visitor, Transform_s& Transform, const double3& Origin)
{
	float3 Position = Transform.GetPosition();
	quat Rotation = Transform.GetRotationQuat();
	float3 Scale = Transform.GetScale();

	const float3 ShownPosition = float3(Origin + double3(Position));
	float3 EditedPosition = ShownPosition;
	bool Changed = Visitor.Float3("Position", EditedPosition);
	if (Changed)
	{
		Position.x = ApplyPositionEdit(Position.x, ShownPosition.x, EditedPosition.x, Origin.x);
		Position.y = ApplyPositionEdit(Position.y, ShownPosition.y, EditedPosition.y, Origin.y);
		Position.z = ApplyPositionEdit(Position.z, ShownPosition.z, EditedPosition.z, Origin.z);
	}

	Changed |= Visitor.Rotation("Rotation", Rotation);
	Changed |= Visitor.Scale("Scale", Scale);

	if (Changed)
	{
		Transform.Set(Position, Rotation, Scale);
	}
	return Changed;
}

bool JsonReadVisitor_c::Bool(const char* Name, bool& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseBool(Data, Name, Value);
}

bool JsonReadVisitor_c::Int(const char* Name, int32_t& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseInt(Data, Name, Value);
}

bool JsonReadVisitor_c::Float(const char* Name, float& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseFloat(Data, Name, Value);
}

bool JsonReadVisitor_c::Float3(const char* Name, float3& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseFloat3(Data, Name, Value);
}

bool JsonReadVisitor_c::Color3(const char* Name, float3& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseFloat3(Data, Name, Value);
}

bool JsonReadVisitor_c::String(const char* Name, std::string& Value, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseString(Data, Name, Value);
}

bool JsonReadVisitor_c::Angle(const char* Name, float& Radians, const PropertyMeta_s& Meta)
{
	float Degrees = 0.0f;
	if (JsonHelpers::ParseFloat(Data, Name, Degrees))
	{
		Radians = ConvertToRadians(Degrees);
		return true;
	}
	return false;
}

bool JsonReadVisitor_c::Rotation(const char* Name, quat& Value, const PropertyMeta_s& Meta)
{
	float3 Degrees = {};
	if (JsonHelpers::ParseFloat3(Data, Name, Degrees))
	{
		Value = Normalize(QuatFromEuler(ConvertToRadians(Degrees)));
		return true;
	}
	return false;
}

bool JsonReadVisitor_c::Scale(const char* Name, float3& Value, const PropertyMeta_s& Meta)
{
	float Uniform = 1.0f;
	if (JsonHelpers::ParseFloat(Data, Name, Uniform, true))
	{
		Value = float3(Uniform);
		return true;
	}
	return JsonHelpers::ParseFloat3(Data, Name, Value);
}

bool JsonReadVisitor_c::Path(const char* Name, std::wstring& TokenisedPath, const PropertyMeta_s& Meta)
{
	return JsonHelpers::ParseWString(Data, Name, TokenisedPath);
}
