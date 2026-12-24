set(
	source_list
    "Assets/Assets.cpp"
    "Assets/Assets.h"
    "Camera/Camera.cpp"
    "Camera/Camera.h"
    "Camera/FlyCamera.cpp"
    "Camera/FlyCamera.h"
    "Materials/Materials.cpp"
    "Materials/Materials.h"
    "ModelUtils/MikkTSpace.c"
    "ModelUtils/MikkTSpace.h"
    "ModelUtils/ModelLoader.cpp"
    "ModelUtils/ModelLoader.h"
    "ModelUtils/Model.cpp"
    "ModelUtils/Model.h"
    "ModelUtils/PlaneBuilder.cpp"
    "ModelUtils/PlaneBuilder.h"
    "ModelUtils/SphereBuilder.cpp"
    "ModelUtils/SphereBuilder.h"
    "ModelUtils/TangentSpace.cpp"
    "ModelUtils/TangentSpace.h"
    "ModelUtils/Voxelizer.cpp"
    "ModelUtils/Voxelizer.h"
    "TextureUtils/DDSTextureLoader.cpp"
    "TextureUtils/DDSTextureLoader.h"
    "TextureUtils/TextureManager.cpp"
    "TextureUtils/TextureManager.h"
)

foreach(source IN LISTS source_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

add_library(Graphics ${source_list})
add_library(Surf::Graphics ALIAS Graphics)

target_link_libraries(Graphics
	PUBLIC
		Surf::Include
		Surf::Render
		Surf::Shared
	PRIVATE
		Surf::RenderImGui
)

target_include_directories(Graphics
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}"
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
)

set_target_properties(Graphics PROPERTIES OUTPUT_NAME_DEBUG Graphics_Debug)
