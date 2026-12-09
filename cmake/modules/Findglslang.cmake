include(FindPackageHandleStandardArgs)
include(FetchContent)

set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(ENABLE_SPVREMAPPER      OFF CACHE BOOL "" FORCE)
set(ENABLE_HLSL             OFF CACHE BOOL "" FORCE)
set(ENABLE_CTEST            OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT              OFF CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL          OFF CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_JS       OFF CACHE BOOL "" FORCE)
set(ENABLE_AMD_EXTENSIONS   OFF CACHE BOOL "" FORCE)
set(ENABLE_NV_EXTENSIONS    OFF CACHE BOOL "" FORCE)
set(ENABLE_RTTI             OFF CACHE BOOL "" FORCE)
set(ENABLE_EXCEPTIONS       OFF CACHE BOOL "" FORCE)
set(SKIP_GLSLANG_INSTALL    ON  CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS       OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	glslang
	URL https://github.com/KhronosGroup/glslang/archive/refs/tags/16.7.0.tar.gz
	TIMEOUT 10
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	OVERRIDE_FIND_PACKAGE
	EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(glslang)

if(TARGET glslang)
	set(glslang_TARGET glslang)
else()
	message(FATAL_ERROR "glslang target not found after FetchContent")
endif()

if(NOT TARGET glslang::glslang)
	add_library(glslang::glslang INTERFACE IMPORTED)
	target_link_libraries(glslang::glslang INTERFACE glslang)
	target_include_directories(glslang::glslang INTERFACE
		"${glslang_SOURCE_DIR}"
		"${glslang_BINARY_DIR}/include"
		$<TARGET_PROPERTY:glslang,INTERFACE_INCLUDE_DIRECTORIES>
		$<TARGET_PROPERTY:SPIRV,INTERFACE_INCLUDE_DIRECTORIES>
	)
endif()

set(glslang_FOUND TRUE)
find_package_handle_standard_args(glslang REQUIRED_VARS glslang_TARGET)
