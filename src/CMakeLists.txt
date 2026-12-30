if(BUILD_ENGINE_MODULE_MATH)
	add_subdirectory(Math)
endif()

if(BUILD_ENGINE_MODULE_CORE)
	add_subdirectory(Core)
endif()

if(BUILD_ENGINE_MODULE_SYSTEM)
	add_subdirectory(System)
endif()

if(BUILD_ENGINE_MODULE_PHYSICS)
	add_subdirectory(Physics)
endif()

if(BUILD_ENGINE_MODULE_GRAPHICS)
	add_subdirectory(Graphics)
endif()

if(BUILD_ENGINE_MONOLITHIC)
	if(BUILD_SHARED)
		add_library(Engine SHARED)
		target_link_options(Engine PRIVATE
			$<$<AND:$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--exclude-libs,ALL>
			$<$<AND:$<CONFIG:Release>,$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
			$<$<AND:$<CONFIG:Release>,$<PLATFORM_ID:Darwin>>:-Wl,-dead_strip>
		)
	else()
		add_library(Engine STATIC)
		target_link_options(Engine INTERFACE
			$<$<AND:$<CONFIG:Release>,$<NOT:$<PLATFORM_ID:Darwin>>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wl,--gc-sections>
			$<$<AND:$<CONFIG:Release>,$<PLATFORM_ID:Darwin>>:-Wl,-dead_strip>
		)
	endif()
	add_library(Engine::Engine ALIAS Engine)

	engine_configure_target(Engine)

	target_sources(Engine PRIVATE
		Engine.cpp
		RenderWindow.cpp
	)

	target_link_libraries(Engine
		PRIVATE
			$<BUILD_INTERFACE:
				Engine::Graphics
				Engine::Physics
				Engine::System
				Engine::Core
				Engine::Math
			>
	)

	set(ENGINE_EXPORTABLE_TARGETS ${ENGINE_EXPORTABLE_TARGETS} Engine CACHE INTERNAL "")
endif()
