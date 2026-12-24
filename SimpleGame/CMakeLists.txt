
set(
	source_list
	"Source/SimpleGame.cpp"
	"Source/SimpleGameApp.cpp"
	"Source/SimpleGameApp.h"
	"Source/AI/EnemyManager.cpp"
	"Source/AI/EnemyManager.h"
	"Source/AI/NavGrid.cpp"
	"Source/AI/NavGrid.h"
	"Source/AI/NavPathfinder.cpp"
	"Source/AI/NavPathfinder.h"
	"Source/AI/ProjectileManager.cpp"
	"Source/AI/ProjectileManager.h"
	"Source/AI/SpatialHash.cpp"
	"Source/AI/SpatialHash.h"
	"Source/Components/AIGymFlowComponent.cpp"
	"Source/Components/AIGymFlowComponent.h"
	"Source/Components/CircleMoverComponent.cpp"
	"Source/Components/CircleMoverComponent.h"
	"Source/Components/DeathVolumeComponent.cpp"
	"Source/Components/DeathVolumeComponent.h"
	"Source/Components/GameFlowComponent.cpp"
	"Source/Components/GameFlowComponent.h"
	"Source/Components/HovercraftControllerComponent.cpp"
	"Source/Components/HovercraftControllerComponent.h"
	"Source/Components/HovercraftGymFlowComponent.cpp"
	"Source/Components/HovercraftGymFlowComponent.h"
	"Source/Components/LandingPadComponent.h"
	"Source/Components/NavObstacleComponent.h"
	"Source/Components/NestComponent.h"
	"Source/Entity/EntityRegistry.cpp"
	"Source/Entity/EntityRegistry.h"
	"Source/Entity/HealthStore.cpp"
	"Source/Entity/HealthStore.h"
	"Source/Materials/SimpleGameMaterials.cpp"
	"Source/Materials/SimpleGameMaterials.h"
	"Source/Modes/ColonyMode.cpp"
	"Source/Modes/ColonyMode.h"
	"Source/Modes/RoadMode.cpp"
	"Source/Modes/RoadMode.h"
	"Source/Objects/BuildingObject.cpp"
	"Source/Objects/BuildingObject.h"
	"Source/Objects/EnemyObject.cpp"
	"Source/Objects/EnemyObject.h"
	"Source/Objects/HovercraftObject.cpp"
	"Source/Objects/HovercraftObject.h"
	"Source/Objects/RoadObject.cpp"
	"Source/Objects/RoadObject.h"
	"Source/Objects/SelectionCursorObject.cpp"
	"Source/Objects/SelectionCursorObject.h"
	"Source/World/Ground.h"
)

add_executable(SimpleGame ${source_list})

foreach(source IN LISTS source_list)
	get_filename_component(source_path "${source}" PATH)
	string(REPLACE "/" "\\" source_path_msvc "${source_path}")
	source_group("${source_path_msvc}" FILES "${source}")
endforeach()

target_link_libraries(SimpleGame
	PRIVATE
		Surf::Game
)

set_render_api_exe_name(SimpleGame)

set_target_properties(SimpleGame
					PROPERTIES
					VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)

target_include_directories(SimpleGame
	PRIVATE
		"${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

surf_mount_content(SimpleGame "${CMAKE_CURRENT_SOURCE_DIR}")
