struct MaterialUniforms_s
{
    float3 Color;
    float Luminance;
};

#include "Game/Shaders/MeshMaterial.h"

struct Interpolants_s
{
    float4 Position : SV_POSITION;
    float4 PrevPosition : PREV_POSITION;
    float3 Normal : NORMAL;
    float2 UV0 : TEXCOORD0;
};

#ifdef _VS

void main(in uint VertexID : SV_VertexID, out Interpolants_s Output)
{
    VS_PosNormalUV0(VertexID, Output.Position, Output.PrevPosition, Output.Normal, Output.UV0);
}

#endif // #ifdef _VS

#ifdef _PS

void main(in Interpolants_s Input, out PSOutput_s Output)
{
    const float Stripe = frac(Input.UV0.y * 10.0f) > 0.5f ? 1.0f : 0.1f;

    MaterialOutput_Default(normalize(Input.Normal), Output);
    MaterialOutput_Emissive(c_Material.Color * c_Material.Luminance * Stripe, Output);
    MaterialOutput_Velocity(Input.Position, Input.PrevPosition, Output);
}

#endif // #ifdef _PS
