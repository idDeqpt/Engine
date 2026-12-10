cmake_minimum_required(VERSION 3.28)

set(PROJECT_NAME Engine)
project(${PROJECT_NAME}
	VERSION 1.0.0
	LANGUAGES CXX C)


option(BUILD_WITH_PCH "Build library with precompiled frequently used headers" ON)
option(BUILD_WITH_OPENGL_3_3 "Build library with support of OpenGL 3.3"        ON)
option(BUILD_EXAMPLES        "Build examples for library"                      OFF)
option(BUILD_SHARED          "Build shared library"                            ON)


if(BUILD_SHARED)
	set(BUILD_TYPE_STRING "shared")
else()
	set(BUILD_TYPE_STRING "static")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
		Debug Release RelWithDebInfo MinSizeRel)
endif()

if(NOT MSVC)
	add_compile_options(
		$<$<CONFIG:Release>:-ffunction-sections>
		$<$<CONFIG:Release>:-fdata-sections>
	)
endif()


set(BUILD_DIR ${CMAKE_BINARY_DIR}/${BUILD_TYPE_STRING}/$<CONFIG>)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${BUILD_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BUILD_DIR})

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules" ${CMAKE_MODULE_PATH})

set(CMAKE_POSITION_INDEPENDENT_CODE ON)


find_package(stb REQUIRED)
find_package(GLFW3 REQUIRED)
find_package(glslang REQUIRED)
find_package(Freetype REQUIRED)
find_package(spirv-cross REQUIRED)


if(BUILD_SHARED)
	add_library(${PROJECT_NAME} SHARED)
	target_link_options(${PROJECT_NAME} PRIVATE
		$<$<CXX_COMPILER_ID:GNU,Clang>:-Wl,--exclude-libs,ALL>
		$<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
	)
else()
	add_library(${PROJECT_NAME} STATIC)
	target_link_options(${PROJECT_NAME} INTERFACE
		$<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
	)
endif()
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})


include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedShader.cmake")
embed_shader(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/shaders/default2d.frag" "default2d_frag" "default2d-frag.hpp")
embed_shader(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/shaders/default2d.vert" "default2d_vert" "default2d-vert.hpp")
embed_shader(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/shaders/default3d.vert" "default3d_vert" "default3d-vert.hpp")
embed_shader(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/shaders/default3d-deferred.frag" "default3d_deferred_frag" "default3d_deferred-frag.hpp")
embed_shader(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/shaders/default3d-deferred-light.frag" "default3d_deferred_light_frag" "default3d_deferred_light-frag.hpp")


include(GenerateExportHeader)
generate_export_header(${PROJECT_NAME}
	BASE_NAME ENGINE
	EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/generated/public/Engine/Export.hpp"
)

set_target_properties(${PROJECT_NAME} PROPERTIES
	CXX_VISIBILITY_PRESET hidden
	C_VISIBILITY_PRESET hidden
	VISIBILITY_INLINES_HIDDEN ON
)

if(BUILD_WITH_PCH)
	target_precompile_headers(${PROJECT_NAME} PRIVATE
		<string>
		<vector>
		<memory>
		<cmath>
		<algorithm>
		<Engine/Export.hpp>
		<Engine/Math/Vec.hpp>
		<Engine/Math/Mat.hpp>
	)
endif()

add_subdirectory(src)

target_include_directories(${PROJECT_NAME}
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated/public>
		$<INSTALL_INTERFACE:include>
	PRIVATE
		"${STB_INCLUDE_DIR}"
		"${CMAKE_CURRENT_BINARY_DIR}/generated/private")

set(ENGINE_DEPENDENCIES
	spirv-cross::spirv-cross
	Freetype::Freetype
	glslang::glslang
	GLFW3::GLFW3)

target_link_libraries(${PROJECT_NAME} PRIVATE $<BUILD_INTERFACE:${ENGINE_DEPENDENCIES}>)


if(BUILD_WITH_OPENGL_3_3)
	find_package(glad REQUIRED)
	target_sources(${PROJECT_NAME} PRIVATE $<TARGET_OBJECTS:glad_objects>)
	target_include_directories(${PROJECT_NAME} PRIVATE "${GLAD_INCLUDE_DIR}")
	target_compile_definitions(${PROJECT_NAME} PRIVATE USE_OPENGL_3_3)
endif()

get_target_property(ENGINE_SOURCES ${PROJECT_NAME} SOURCES)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${ENGINE_SOURCES})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)


include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS ${PROJECT_NAME}
	EXPORT ${PROJECT_NAME}Targets
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR} COMPONENT runtime
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR} COMPONENT runtime
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} COMPONENT development)

install(DIRECTORY include/
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	COMPONENT development)

install(DIRECTORY cmake/modules/
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}/modules
	COMPONENT development)

install(EXPORT ${PROJECT_NAME}Targets
	NAMESPACE ${PROJECT_NAME}::
	FILE ${PROJECT_NAME}Targets.cmake
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
	COMPONENT development)

configure_package_config_file(
	"${CMAKE_CURRENT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in"
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
	INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})

write_basic_package_version_file(
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
	VERSION ${PROJECT_VERSION}
	COMPATIBILITY SameMajorVersion)

install(FILES
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
	COMPONENT development)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/generated/public/Engine/Export.hpp"
	DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/Engine"
	COMPONENT development)

if(BUILD_EXAMPLES)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIR}/examples)
	add_subdirectory(examples)
endif()