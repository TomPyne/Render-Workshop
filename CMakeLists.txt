cmake_minimum_required(VERSION 3.21)

set(RENDER_API Dx12 CACHE STRING "Rendering backend")
set_property(CACHE RENDER_API PROPERTY STRINGS Dx11 Dx12)

project(RenderWorkshop${RENDER_API} VERSION 1.0)

message(STATUS "Render API: ${RENDER_API}")

option(SURF_BUILD_DEMOS "Build the demo and tool executables" ${PROJECT_IS_TOP_LEVEL})

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

if( CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "19.15" )
    add_compile_options( /JMC )
endif()

# A consuming project chooses its own output directories
if(PROJECT_IS_TOP_LEVEL)
	set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/lib/${RENDER_API})
	set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/lib/${RENDER_API})

	set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/lib/${RENDER_API})
	set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/lib/${RENDER_API})

	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/bin/${RENDER_API})
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/bin/${RENDER_API})
endif()

# Executables keep the API in their name, e.g. SunTempleDx12.exe / SunTempleDx12_Debug.exe
function(set_render_api_exe_name target)
	set_target_properties(${target}
		PROPERTIES
		RUNTIME_OUTPUT_NAME "${target}${RENDER_API}"
		RUNTIME_OUTPUT_NAME_DEBUG "${target}${RENDER_API}_Debug"
	)
endfunction()

add_subdirectory(Include)
add_subdirectory(Render)
add_subdirectory(Shared)
add_subdirectory(RenderImgui)
add_subdirectory(Graphics)
add_subdirectory(RenderUtils)
add_subdirectory(HalfPipe)
add_subdirectory(Game)

# Render is its own repo and doesn't export its include directory
target_include_directories(Render INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Render")
add_library(Surf::Render ALIAS Render)

include(CMake/SurfGame.cmake)

if(SURF_BUILD_DEMOS)
	add_subdirectory(RenderExample)
	add_subdirectory(RenderExampleImgui)
	add_subdirectory(ComputeSeminar)
	add_subdirectory(HalfPipeApp)

	if(RENDER_API STREQUAL "Dx12")
		add_subdirectory(RaytracingDemo)
		add_subdirectory(SimpleGame)
		add_subdirectory(SunTemple)
	endif()
endif()

if(PROJECT_IS_TOP_LEVEL AND SURF_BUILD_DEMOS)
	if(RENDER_API STREQUAL "Dx12")
		set_property(DIRECTORY ${PROJECT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT SunTemple)
	else()
		set_property(DIRECTORY ${PROJECT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT RenderExampleImGui)
	endif()
endif()
