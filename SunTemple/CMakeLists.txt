
set(
	source_list
	"Source/SunTemple.cpp"
	"Source/SunTempleApp.cpp"
	"Source/SunTempleApp.h"
	"Source/Components/MoverComponent.cpp"
	"Source/Components/MoverComponent.h"
	"Source/Components/RotatorComponent.cpp"
	"Source/Components/RotatorComponent.h"
	"Source/Materials/SunTempleMaterials.h"
	"Source/Materials/SunTempleMaterials.cpp"
)

add_executable(SunTemple ${source_list})

foreach(source IN LISTS source_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

target_link_libraries(SunTemple
	PRIVATE
		Surf::Game
)

set_render_api_exe_name(SunTemple)

set_target_properties(SunTemple
					PROPERTIES
					VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)

target_include_directories(SunTemple
	PRIVATE
		"${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

surf_mount_content(SunTemple "${CMAKE_CURRENT_SOURCE_DIR}")
