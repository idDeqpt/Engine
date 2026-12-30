function(engine_configure_target TARGET_NAME)
	set_target_properties(${TARGET_NAME} PROPERTIES
		CXX_VISIBILITY_PRESET hidden
		C_VISIBILITY_PRESET hidden
		VISIBILITY_INLINES_HIDDEN ON
		DEFINE_SYMBOL Engine_EXPORTS
	)

	target_compile_features(${TARGET_NAME} PUBLIC cxx_std_17)

	target_include_directories(${TARGET_NAME}
		PUBLIC
			$<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
			$<INSTALL_INTERFACE:include>
		PRIVATE
			"${CMAKE_BINARY_DIR}/generated/private"
	)

	if(BUILD_WITH_PCH)
		target_precompile_headers(${TARGET_NAME} PRIVATE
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

	get_target_property(TARGET_SOURCES ${TARGET_NAME} SOURCES)
	if(TARGET_SOURCES)
		source_group(TREE "${CMAKE_SOURCE_DIR}" FILES ${TARGET_SOURCES})
	endif()

	if(NOT BUILD_SHARED)
		target_compile_definitions(${TARGET_NAME} PUBLIC ENGINE_STATIC_DEFINE)
	endif()
endfunction()

function(engine_add_submodule MODULE_NAME ALIAS_NAME)
	if(BUILD_ENGINE_MONOLITHIC)
		set(LIB_TYPE OBJECT)
	elseif(BUILD_SHARED)
		set(LIB_TYPE SHARED)
	else()
		set(LIB_TYPE STATIC)
	endif()

	add_library(${MODULE_NAME} ${LIB_TYPE})
	add_library(${ALIAS_NAME} ALIAS ${MODULE_NAME})

	string(REPLACE "Engine::" "" EXPORT_SHORT_NAME "${ALIAS_NAME}")
	set_target_properties(${MODULE_NAME} PROPERTIES
		EXPORT_NAME "${EXPORT_SHORT_NAME}"
	)

	engine_configure_target(${MODULE_NAME})

	if(NOT BUILD_ENGINE_MONOLITHIC)
		if(BUILD_SHARED)
			target_link_options(${MODULE_NAME} PRIVATE
				$<$<AND:$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--exclude-libs,ALL>
				$<$<AND:$<CONFIG:Release>,$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
				$<$<AND:$<CONFIG:Release>,$<PLATFORM_ID:Darwin>>:-Wl,-dead_strip>
			)
		else()
			target_link_options(${MODULE_NAME} INTERFACE
				$<$<AND:$<CONFIG:Release>,$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
				$<$<AND:$<CONFIG:Release>,$<PLATFORM_ID:Darwin>>:-Wl,-dead_strip>
			)
		endif()
		set(ENGINE_EXPORTABLE_TARGETS ${ENGINE_EXPORTABLE_TARGETS} ${MODULE_NAME} CACHE INTERNAL "")
	endif()
endfunction()