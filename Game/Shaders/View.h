#pragma once

struct ViewUniforms_s
{
    float4x4 ViewProjectionMatrix;
    float4x4 PrevViewProjectionMatrix;

    float3 CamPos;
    float Time;

    float2 InvViewportSize;
    float2 Pad0;

    float3 CamRight;
    // Nits to scene buffer units, see LightingUnits.h
    float PreExposure;

    float3 CamUp;
    float Pad2;

    float3 WorldPatternOrigin;
    float WorldPatternBlockSize;
};