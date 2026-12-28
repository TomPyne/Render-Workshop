#pragma once

// Must match Particle_s in ParticleRenderer.cpp
struct Particle_s
{
    float3 Position;
    float Age;

    float3 Velocity;
    float Lifetime; // Age >= Lifetime is dead
};

// Must match ParticleDrawArgs_s in ParticleRenderer.cpp, laid out as indirect draw arguments
struct ParticleDrawArgs_s
{
    uint VertexCountPerInstance;
    uint InstanceCount;
    uint StartVertexLocation;
    uint StartInstanceLocation;
};

// Must match ParticleSystemUniforms_s in ParticleRenderer.cpp
struct ParticleSystemUniforms_s
{
    float3 EmitterPosition;
    float DeltaTime;

    float3 SpawnDirection;
    float MaxAngleRadians;

    float VelocityMin;
    float VelocityMax;
    float Lifetime;
    float Scale;

    uint MaxCount;
    uint SpawnStart; // First ring slot spawned this frame
    uint SpawnCount;
    uint Seed;

    uint FrameIndex;
    uint ParticlesUAV;
    uint AliveListUAV;
    uint DrawArgsUAV;

    uint ParticlesSRV;
    uint AliveListSRV;
    uint CollisionMode; // ParticleCollisionMode_e
    uint __Pad;

    float CollisionRadius;
    float Restitution;
    float Friction;
    float RestSpeed;

    float3 OriginShift; // How far the render origin moved since the last frame drawn
    float __Pad1;
};

ConstantBuffer<ParticleSystemUniforms_s> c_Particles : register(b2);

static const uint kCollisionNone = 0u;
static const uint kCollisionKill = 1u;
static const uint kCollisionBounce = 2u;

uint PCGHash(uint Input)
{
    const uint State = Input * 747796405u + 2891336453u;
    const uint Word = ((State >> ((State >> 28u) + 4u)) ^ State) * 277803737u;
    return (Word >> 22u) ^ Word;
}

// Returns [0, 1) and advances State
float NextRandom(inout uint State)
{
    State = PCGHash(State);
    return float(State >> 8u) * (1.0f / 16777216.0f);
}
