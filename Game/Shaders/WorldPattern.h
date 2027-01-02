#pragma once

#include "View.h"

float GetWorldPatternRepeats(ViewUniforms_s View, float Size)
{
    return max(round(View.WorldPatternBlockSize / Size), 1.0f);
}

float GetWorldPatternSize(ViewUniforms_s View, float Size)
{
    return View.WorldPatternBlockSize / GetWorldPatternRepeats(View, Size);
}

float2 GetWorldPatternUV(ViewUniforms_s View, float2 DrawnPositionXZ, float Size)
{
    const float Repeats = GetWorldPatternRepeats(View, Size);
    return frac(View.WorldPatternOrigin.xz * Repeats) + DrawnPositionXZ * (Repeats / View.WorldPatternBlockSize);
}
