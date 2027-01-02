#pragma once

#include "View.h"

float GetLargeWorldRepeats(ViewUniforms_s View, float Size)
{
    return max(round(View.LargeWorldBlockSize / Size), 1.0f);
}

float GetLargeWorldSize(ViewUniforms_s View, float Size)
{
    return View.LargeWorldBlockSize / GetLargeWorldRepeats(View, Size);
}

float2 GetLargeWorldUV(ViewUniforms_s View, float2 DrawnPositionXZ, float Size)
{
    const float Repeats = GetLargeWorldRepeats(View, Size);
    return frac(View.LargeWorldOrigin.xz * Repeats) + DrawnPositionXZ * (Repeats / View.LargeWorldBlockSize);
}
