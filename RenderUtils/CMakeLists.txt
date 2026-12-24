set(
	source_list
    "FrameBuffer/FrameBuffer.cpp"
    "FrameBuffer/FrameBuffer.h"
    "FrameBuffer/FrameBufferAlloc.h"
    "GPUContext/GPUContext.cpp"
    "GPUContext/GPUContext.h"
    "RenderGraph/RenderGraph.cpp"
    "RenderGraph/RenderGraph.h"
    "RenderPasses/BloomRenderPass.cpp"
    "RenderPasses/BloomRenderPass.h"
    "RenderPasses/DisocclusionRenderPass.cpp"
    "RenderPasses/DisocclusionRenderPass.h"
    "RenderPasses/ScreenTracedAmbientOcclusion.cpp"
    "RenderPasses/ScreenTracedAmbientOcclusion.h"
    "RenderPasses/ScreenTracedReflections.cpp"
    "RenderPasses/ScreenTracedReflections.h"
    "RenderPasses/SkyRenderPass.cpp"
    "RenderPasses/SkyRenderPass.h"
    "RenderPasses/Tonemapping.cpp"
    "RenderPasses/Tonemapping.h"
)

set(
	shader_list
    "Shaders/Atmosphere/SkySphere.hlsl"
    "Shaders/Bloom/BloomApply.hlsl"
    "Shaders/Bloom/BloomDownsample.hlsl"
    "Shaders/Bloom/BloomUpsample.hlsl"
    "Shaders/Denoising/GenerateDisocclusion.hlsl"
    "Shaders/STAO/ScreenSpaceTracing.hlsl"
    "Shaders/STReflections/STReflectionCombine.hlsl"
    "Shaders/STReflections/STReflections.hlsl"
    "Shaders/ScreenPass/ScreenPassShared.h"
    "Shaders/ScreenPass/ScreenPassVS.hlsl"
    "Shaders/ScreenTracing/ScreenTracing.h"
    "Shaders/Tonemapping/Tonemapping.hlsl"
    "Shaders/Util/Macros.h"
    "Shaders/Util/Random.h"
    "Shaders/Util/Transforms.h"
)

foreach(source IN LISTS source_list shader_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

# Loaded and compiled at runtime (see rl::CreateXShader calls in RenderPasses) - keep them as
# HLSL items (so VS keeps IntelliSense/colorization) but excluded from the actual VS build step.
set_source_files_properties(${shader_list} PROPERTIES VS_SETTINGS "ExcludedFromBuild=true")

add_library(RenderUtils ${source_list} ${shader_list})
add_library(Surf::RenderUtils ALIAS RenderUtils)

target_link_libraries(RenderUtils
	PUBLIC
		Surf::Include
		Surf::Render
		Surf::Shared
	PRIVATE
		Surf::Graphics
		Surf::RenderImGui
)

target_include_directories(RenderUtils
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
)

set_target_properties(RenderUtils PROPERTIES OUTPUT_NAME_DEBUG RenderUtils_Debug)

surf_mount_content(RenderUtils "${CMAKE_CURRENT_SOURCE_DIR}")
