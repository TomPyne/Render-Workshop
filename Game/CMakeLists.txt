set(
	source_list
	"Public/Assets/AssetManager.h"
	"Private/Assets/AssetManager.cpp"	
	"Public/Assets/MaterialManager.h"
	"Private/Assets/MaterialManager.cpp"		
	"Private/Assets/MeshAsset.cpp"
	"Public/Assets/MeshAsset.h"
	"Private/Assets/MeshManager.cpp"
	"Public/Assets/MeshManager.h"
	"Private/Assets/TextureManager.cpp"
	"Public/Assets/TextureManager.h"
	"Private/Core/GameApp.cpp"
	"Public/Core/GameApp.h"
	"Private/Core/WindowsPlatform.cpp"
	"Public/Core/WindowsPlatform.h"
	"Private/Editor/ImGuiPropertyVisitor.cpp"
	"Public/Editor/ImGuiPropertyVisitor.h"
	"Private/Editor/SceneEditor.cpp"
	"Public/Editor/SceneEditor.h"
	"Private/Entity/Entity.cpp"
	"Public/Entity/Entity.h"
	"Private/Entity/EntityFragments.cpp"
	"Public/Entity/EntityFragments.h"
	"Private/Entity/Fragments/CameraFragment.cpp"
	"Public/Entity/Fragments/CameraFragment.h"
	"Private/Entity/Fragments/DirectionalLightFragment.cpp"
	"Public/Entity/Fragments/DirectionalLightFragment.h"
	"Private/Entity/Fragments/TransformFragment.cpp"
	"Public/Entity/Fragments/TransformFragment.h"
	"Public/Input/Input.h"
	"Private/Input/Input.cpp"
	"Private/Level/Level.cpp"
	"Public/Level/Level.h"
	"Private/Level/LevelInstanceObject.cpp"
	"Public/Level/LevelInstanceObject.h"
	"Private/Object/CameraComponent.cpp"
	"Public/Object/CameraComponent.h"
	"Private/Object/ControllerComponent.cpp"
	"Public/Object/ControllerComponent.h"
	"Public/Object/DebugCameraObject.h"
	"Private/Object/DebugCameraObject.cpp"
	"Private/Object/FlyControllerComponent.cpp"
	"Public/Object/DirectionalLightComponent.h"
	"Private/Object/DirectionalLightComponent.cpp"
	"Public/Object/FlyControllerComponent.h"
	"Public/Object/HeightFogComponent.h"
	"Private/Object/HeightFogComponent.cpp"
	"Public/Object/MeshComponent.h"
	"Private/Object/MeshComponent.cpp"
	"Private/Object/Object.cpp"
	"Public/Object/Object.h"
	"Public/Object/ObjectMacros.h"
	"Private/Object/ObjectComponent.cpp"
	"Public/Object/ObjectComponent.h"
	"Public/Object/ParticleSystemComponent.h"
	"Private/Object/ParticleSystemComponent.cpp"
	"Public/Object/PropertyVisitor.h"
	"Private/Object/PropertyVisitor.cpp"
	"Public/Object/SkylightComponent.h"
	"Private/Object/SkylightComponent.cpp"
	"Private/Object/RuntimeMeshComponent.cpp"
	"Public/Object/RuntimeMeshComponent.h"
	"Private/Object/SpatialObject.cpp"
	"Public/Object/SpatialObject.h"
	"Private/Object/SpatialObjectComponent.cpp"
	"Public/Object/SpatialObjectComponent.h"
	"Public/Particles/ParticleRenderer.h"
	"Private/Particles/ParticleRenderer.cpp"
	"Public/Physics/IPhysical.h"
	"Private/Physics/Intersection.cpp"
	"Public/Physics/Intersection.h"
	"Public/Physics/IntersectionKernels.h"
	"Public/Physics/IntersectionTypes.h"
	"Public/Rendering/IRenderable.h"
	"Private/Rendering/Bloom.cpp"
	"Private/Rendering/Bloom.h"
	"Private/Rendering/DebugDraw.cpp"
	"Private/Rendering/DebugDrawPass.cpp"
	"Private/Rendering/DebugDrawPass.h"
	"Private/Rendering/DebugViewPass.cpp"
	"Private/Rendering/Fog.cpp"
	"Private/Rendering/Fog.h"
	"Private/Rendering/DistanceFieldAOPass.cpp"
	"Public/Rendering/DistanceFieldAOPass.h"
	"Private/Rendering/DistanceFieldScene.cpp"
	"Public/Rendering/DistanceFieldScene.h"
	"Private/Rendering/DistanceFieldVisualisePass.cpp"
	"Public/Rendering/DistanceFieldVisualisePass.h"
	"Private/Rendering/GlobalDistanceField.cpp"
	"Public/Rendering/GlobalDistanceField.h"
	"Public/Rendering/CameraInfo.h"
	"Public/Rendering/DebugDraw.h"
	"Public/Rendering/DebugViewPass.h"
	"Public/Rendering/DirectionalLightInfo.h"
	"Private/Rendering/GameRenderer.cpp"
	"Public/Rendering/GameRenderer.h"
	"Public/Rendering/HeightFogInfo.h"
	"Public/Rendering/LightingUnits.h"
	"Private/Rendering/Materials.cpp"
	"Public/Rendering/Materials.h"
	"Private/Rendering/Mesh.cpp"
	"Public/Rendering/Mesh.h"
	"Private/Rendering/RaytracingScene.cpp"
	"Private/Rendering/RaytracingScene.h"
	"Private/Rendering/RenderScene.cpp"
	"Public/Rendering/RenderScene.h"
	"Private/Rendering/SpaceRenderer.cpp"
	"Private/Rendering/SpatialRenderingCollector.cpp"
	"Public/Rendering/SpaceRenderer.h"
	"Public/Rendering/SpatialRenderingCollector.h"
	"Private/Rendering/ShadowDenoiser.cpp"
	"Public/Rendering/ShadowDenoiser.h"
	"Private/Rendering/Skylight.cpp"
	"Public/Rendering/Skylight.h"
	"Public/Rendering/SkylightInfo.h"
	"Private/Rendering/Texture.cpp"
	"Public/Rendering/Texture.h"
	"Private/Rendering/Materials/BRDFMaterial.cpp"
	"Private/Rendering/Materials/BRDFMaterial.h"
	"Private/Space/Space.cpp"
	"Public/Space/Space.h"
	"Private/Tools/DistanceFieldViewer.cpp"
	"Public/Tools/DistanceFieldViewer.h"
	"Private/Tools/GameStats.cpp"
	"Public/Tools/GameStats.h"
	"Private/Tools/LightingViewer.cpp"
	"Public/Tools/LightingViewer.h"
	"Private/Tools/PerfStats.cpp"
	"Public/Tools/PerfStats.h"
	"Private/Tools/ScreenshotRun.cpp"
	"Public/Tools/ScreenshotRun.h"
	"Public/Utility/SharedPtr.h"
	"Public/Utility/Transform.h"
)

set(
	shader_list
	"Shaders/BasicMaterial.hlsl"
	"Shaders/DebugDraw.hlsl"
	"Shaders/DebugView.hlsl"
	"Shaders/Depth.h"
	"Shaders/DistanceFields/DistanceFieldAO.hlsl"
	"Shaders/DistanceFields/DistanceFieldVisualise.hlsl"
	"Shaders/DistanceFields/GlobalDistanceFieldComposite.hlsl"
	"Shaders/DrawConstants.h"
	"Shaders/Fog/HeightFog.hlsl"
	"Shaders/Fog/HeightFogShared.h"
	"Shaders/ShaderDefines.h"
	"Shaders/Skylight/CubeDownsample.hlsl"
	"Shaders/Skylight/CubeShared.h"
	"Shaders/Skylight/EquirectToCube.hlsl"
	"Shaders/Skylight/IrradianceConvolve.hlsl"
	"Shaders/Skylight/PrefilterSpecular.hlsl"
)

foreach(source IN LISTS source_list shader_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

# Loaded and compiled at runtime (see rl::CreateXShader calls) - keep them as HLSL items
# (so VS keeps IntelliSense/colorization) but excluded from the actual VS build step.
set_source_files_properties(${shader_list} PROPERTIES VS_SETTINGS "ExcludedFromBuild=true")

add_library(Game ${source_list} ${shader_list})
add_library(Surf::Game ALIAS Game)

target_link_libraries(Game
	PUBLIC
		Surf::Include
		Surf::Render
		Surf::RenderImGui
		Surf::RenderUtils
		Surf::Shared
	PRIVATE
		Surf::Graphics
		Surf::HalfPipe
)

target_include_directories(Game
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/Public"
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
)

set_target_properties(Game PROPERTIES OUTPUT_NAME_DEBUG "Game_Debug")

surf_mount_content(Game "${CMAKE_CURRENT_SOURCE_DIR}")
