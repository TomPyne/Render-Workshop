add_library(HalfPipe "${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HalfPipe.cpp")
add_library(Surf::HalfPipe ALIAS HalfPipe)

target_link_libraries(HalfPipe
	PUBLIC
		Surf::Include
		Surf::Render
		Surf::Shared
	PRIVATE
		Surf::Graphics
)

target_include_directories(HalfPipe
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/.."
		"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public"
)

set_target_properties(HalfPipe
					PROPERTIES
					OUTPUT_NAME_DEBUG HalfPipe_Debug
)

target_sources(HalfPipe
PUBLIC
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/GltfReader.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/HalfPipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/HPModel.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/HPTexture.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/HPWfMtlLib.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/MeshProcessing.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/ModelPipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Public/WaveFrontReader.h"
)

target_sources(HalfPipe
PRIVATE
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/GltfReader.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPPipe.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPPipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPModel.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPModelPipe.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPModelPipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPTexture.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPTexturePipe.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPTexturePipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPWfMtlLib.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPWfMtlLibPipe.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPWfMtlLibPipe.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPWavefrontMaterialLibraryFactory.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/HPWavefrontMaterialLibraryFactory.h"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/MeshProcessing.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/ModelPipe.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/Source/Private/WaveFrontReader.cpp"
)
