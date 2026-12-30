cmake_minimum_required(VERSION 3.28)

set(PROJECT_NAME Engine)
project(${PROJECT_NAME}
	VERSION 1.0.0
	LANGUAGES CXX C
)

if(NOT ANDROID AND NOT IOS)
	set(DEFAULT_WITH_GLFW ON)
else()
	set(DEFAULT_WITH_GLFW OFF)
endif()

option(BUILD_WITH_PCH "Build library with precompiled frequently used headers" ON)
option(BUILD_WITH_OPENGL_3_3 "Build library with support of OpenGL 3.3"        ON)
option(BUILD_WITH_GLFW       "Build library with support of GLFW"              ${DEFAULT_WITH_GLFW})
option(BUILD_EXAMPLES        "Build examples for library"                      OFF)
option(BUILD_SHARED          "Build shared libraries"                          ON)

option(BUILD_ENGINE_MONOLITHIC      "Build full monolithic Engine library" ON)
option(BUILD_ENGINE_MODULE_GRAPHICS "Build Graphics module" OFF)
option(BUILD_ENGINE_MODULE_PHYSICS  "Build Physics module"  OFF)
option(BUILD_ENGINE_MODULE_SYSTEM   "Build System module"   OFF)
option(BUILD_ENGINE_MODULE_CORE     "Build Core module"     OFF)
option(BUILD_ENGINE_MODULE_MATH     "Build Math module"     OFF)


if(BUILD_ENGINE_MONOLITHIC)
	set(BUILD_ENGINE_MODULE_GRAPHICS ON)
	set(BUILD_ENGINE_MODULE_PHYSICS  ON)
	set(BUILD_ENGINE_MODULE_SYSTEM   ON)
	set(BUILD_ENGINE_MODULE_CORE     ON)
	set(BUILD_ENGINE_MODULE_MATH     ON)
endif()

if(BUILD_ENGINE_MODULE_GRAPHICS OR BUILD_ENGINE_MODULE_PHYSICS OR BUILD_ENGINE_MODULE_SYSTEM)
	set(BUILD_ENGINE_MODULE_CORE ON)
endif()

if(BUILD_ENGINE_MODULE_CORE)
	set(BUILD_ENGINE_MODULE_MATH ON)
endif()

if(BUILD_SHARED)
	set(BUILD_TYPE_STRING "shared")
	set(BUILD_TYPE_LABEL  "Shared")
else()
	set(BUILD_TYPE_STRING "static")
	set(BUILD_TYPE_LABEL  "Static")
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
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIR})

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules" ${CMAKE_MODULE_PATH})
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(ENGINE_EXPORTABLE_TARGETS "" CACHE INTERNAL "")


include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedShader.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/EngineModulesFunctions.cmake")


add_subdirectory(src)

if(NOT ENGINE_EXPORTABLE_TARGETS)
	message(FATAL_ERROR "No Engine targets enabled. Enable BUILD_ENGINE_MONOLITHIC or at least one BUILD_ENGINE_MODULE_*.")
endif()


include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS ${ENGINE_EXPORTABLE_TARGETS}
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

if(BUILD_EXAMPLES)
	if(NOT BUILD_ENGINE_MONOLITHIC)
		message(FATAL_ERROR "BUILD_EXAMPLES requires BUILD_ENGINE_MONOLITHIC=ON")
	endif()

	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIR}/examples)
	add_subdirectory(examples)
endif()