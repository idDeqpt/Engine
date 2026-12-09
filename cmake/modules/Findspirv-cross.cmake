include(FindPackageHandleStandardArgs)
include(FetchContent)

set(SPIRV_CROSS_CLI           OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_TESTS  OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_C_API  OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_SKIP_INSTALL  ON  CACHE BOOL "" FORCE)
set(SPIRV_CROSS_STATIC        ON  CACHE BOOL "" FORCE)
set(SPIRV_CROSS_SHARED        OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS         OFF CACHE BOOL "" FORCE)

set(SPIRV_CROSS_ENABLE_GLSL    ON  CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_HLSL    OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_MSL     OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_CPP     OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_REFLECT OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_UTIL    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	spirv-cross
	URL https://github.com/KhronosGroup/SPIRV-Cross/archive/refs/tags/vulkan-sdk-1.4.363.0.tar.gz
	TIMEOUT 10
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	OVERRIDE_FIND_PACKAGE
	EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(spirv-cross)

if(TARGET spirv-cross-glsl)
	set(spirv-cross_TARGET spirv-cross-glsl)
else()
	message(FATAL_ERROR "spirv-cross-glsl target not found after FetchContent")
endif()

if(NOT TARGET spirv-cross::spirv-cross)
	add_library(spirv-cross::spirv-cross INTERFACE IMPORTED)
	target_link_libraries(spirv-cross::spirv-cross INTERFACE
		spirv-cross-glsl
	)
	target_include_directories(spirv-cross::spirv-cross INTERFACE
		"${spirv-cross_SOURCE_DIR}"
		$<TARGET_PROPERTY:spirv-cross-glsl,INTERFACE_INCLUDE_DIRECTORIES>
	)
endif()

set(spirv-cross_FOUND TRUE)
find_package_handle_standard_args(spirv-cross REQUIRED_VARS spirv-cross_TARGET)
