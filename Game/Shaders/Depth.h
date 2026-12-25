#pragma once

// Scene depth is reversed: 1 at the near plane, 0 at the far plane
static const float kNearDepth = 1.0f;
static const float kFarDepth = 0.0f;

// True where nothing was drawn, or only a sky dome placed on the far plane
bool IsSky(float Depth)
{
    return Depth <= kFarDepth;
}
