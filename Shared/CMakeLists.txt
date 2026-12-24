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

set(content_mounts_file "${CMAKE_CURRENT_BINARY_DIR}/ContentMounts.cpp")

add_library(Shared ${source_list} "${content_mounts_file}")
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

# Makes Path_s and shader includes find Name/... in directory, wherever that is on disk.
# Every package or game that loads files at runtime should call this.
function(surf_mount_content name directory)
	get_filename_component(absolute_directory "${directory}" ABSOLUTE)
	set_property(TARGET Shared APPEND PROPERTY SURF_CONTENT_MOUNTS "{ L\"${name}\", L\"${absolute_directory}\" },")
endfunction()

# Generated after all configuring is done, so it includes mounts added after this point.
# The empty entry keeps the array valid when there are no mounts.
file(GENERATE OUTPUT "${content_mounts_file}" CONTENT
"#include <Shared/FileUtils/PathUtils.h>

extern const ContentMount_s GGeneratedContentMounts[] =
{
	$<JOIN:$<TARGET_PROPERTY:Shared,SURF_CONTENT_MOUNTS>,
	>
	{ L\"\", L\"\" }
};

extern const size_t GGeneratedContentMountCount = sizeof(GGeneratedContentMounts) / sizeof(GGeneratedContentMounts[0]) - 1;
")
