set(
	source_list
	"imgui/imconfig.h"
	"imgui/imgui.cpp"
	"imgui/imgui.h"
	"imgui/imgui_demo.cpp"
	"imgui/imgui_draw.cpp"
	"imgui/imgui_internal.h"
	"imgui/imgui_tables.cpp"
	"imgui/imgui_widgets.cpp"
	"imgui/backends/imgui_impl_win32.cpp"
	"imgui/backends/imgui_impl_win32.h"
	"ImGuizmo/ImGuizmo.cpp"
	"ImGuizmo/ImGuizmo.h"
	"Source/Public/imgui_impl_render.h"
	"Source/Private/imgui_impl_render.cpp"
)

set(
	shader_list
	"Shaders/ImGui/ImGui.hlsl"
)

# Loaded and compiled at runtime - keep them as HLSL items (so VS keeps IntelliSense/colorization)
# but excluded from the actual VS build step.
set_source_files_properties(${shader_list} PROPERTIES VS_SETTINGS "ExcludedFromBuild=true")

add_library(RenderImGui ${source_list} ${shader_list})
add_library(Surf::RenderImGui ALIAS RenderImGui)

target_link_libraries(RenderImGui
	PUBLIC
		Surf::Render
	PRIVATE
		Surf::Shared
)

target_include_directories(RenderImGui
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
		"${CMAKE_CURRENT_SOURCE_DIR}/imgui"
	PRIVATE
		"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public"
)

foreach(source IN LISTS source_list shader_list)
    	get_filename_component(source_path "${source}" PATH)
    	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
    	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

set_target_properties(RenderImGui PROPERTIES
	OUTPUT_NAME_DEBUG "RenderImGui_Debug"
)

surf_mount_content(RenderImgui "${CMAKE_CURRENT_SOURCE_DIR}")
