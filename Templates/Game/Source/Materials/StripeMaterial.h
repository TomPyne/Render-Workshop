#pragma once

#include <Rendering/Materials.h>
#include <Shared/FileUtils/PathUtils.h>

class StripeMaterialShader_c : public MaterialShader_c
{
	struct Parameters_s
	{
		float3 Color = float3(1.0f, 0.2f, 0.6f);
		float Luminance = 3000.0f;
	};

public:
	StripeMaterialShader_c()
	{
		ShaderFilePath = ShaderPath_s(L"Materials/Stripe.hlsl");
		ShaderDebugName = L"StripeShader";

		ASSIGN_SHADER_PARAM(float3, Color);
		ASSIGN_SHADER_PARAM(float, Luminance);
	}

	virtual uint32_t GetShaderParamBufferSize() const override { return static_cast<uint32_t>(sizeof(Parameters_s)); }
	virtual void GetDefaultParams(std::vector<uint8_t>& OutData) const override { InitDefaultParams<Parameters_s>(OutData); }
};
