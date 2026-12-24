add_library(Include INTERFACE)
add_library(Surf::Include ALIAS Include)

target_compile_features(Include INTERFACE cxx_std_23)

target_include_directories(Include INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
