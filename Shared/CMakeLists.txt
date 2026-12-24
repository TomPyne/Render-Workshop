set(
	source_list
    "CommandLine/CommandLine.cpp"
    "CommandLine/CommandLine.h"
    "FileUtils/FileLoader.cpp"
    "FileUtils/FileLoader.h"
    "FileUtils/FileStream.cpp"
    "FileUtils/FileStream.h"
    "FileUtils/JsonHelpers.cpp"
    "FileUtils/JsonHelpers.h"
    "FileUtils/JsonValue.cpp"
    "FileUtils/JsonValue.h"
    "FileUtils/PathUtils.cpp"
    "FileUtils/PathUtils.h"
    "Jobs/JobSystem.cpp"
    "Jobs/JobSystem.h"
    "Logging/Logging.cpp"
    "Logging/Logging.h"
    "Noise/Perlin.cpp"
    "Noise/Perlin.h"
    "Profiling/ScopeTimer.cpp"
    "Profiling/ScopeTimer.h"
    "StringUtils/StringUtils.cpp"
    "StringUtils/StringUtils.h"
    "Types/Enum.h"
)

foreach(source IN LISTS source_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

add_library(Shared ${source_list})
add_library(Surf::Shared ALIAS Shared)

target_link_libraries(Shared
	PUBLIC
		Surf::Include
)

target_include_directories(Shared
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}"
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
)

set_target_properties(Shared PROPERTIES OUTPUT_NAME_DEBUG Shared_Debug)
