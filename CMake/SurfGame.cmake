# Links the engine, mounts the calling folder's content under the target's name, and copies the shader compiler DLLs
# next to the executable. SURF_GAME_NAME is the name to pass to Path_s::SetDefaultProject.
function(surf_setup_game target)
	target_link_libraries(${target} PRIVATE Surf::Game)

	target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source")

	target_compile_definitions(${target} PRIVATE SURF_GAME_NAME="${target}")

	surf_mount_content(${target} "${CMAKE_CURRENT_SOURCE_DIR}")

	set(redist_dir "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../Render/redist")
	set(redist_dlls "${redist_dir}/dxcompiler.dll")
	if(RENDER_API STREQUAL "Dx12")
		list(APPEND redist_dlls "${redist_dir}/dxil.dll")
	endif()

	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${redist_dlls} "$<TARGET_FILE_DIR:${target}>"
	)

	set_target_properties(${target} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()
