engine_add_submodule(EngineSystem Engine::System)

find_package(GLFW3 REQUIRED)

target_sources(EngineSystem PRIVATE
	Api.cpp
	DynamicLibrary.cpp
	EventManager.cpp
	Keyboard.cpp
	Mouse.cpp
	PluginLoaderLibrary.cpp
)

target_link_libraries(EngineSystem
	PUBLIC  Engine::Core
	PRIVATE ${CMAKE_DL_LIBS}
)

if(true)
	find_package(GLFW3 REQUIRED)

	target_sources(EngineSystem PRIVATE
		GLFW/Api.cpp
		GLFW/Window.cpp
	)

	target_link_libraries(EngineSystem PRIVATE $<BUILD_INTERFACE:GLFW3::GLFW3>)

	target_compile_definitions(EngineSystem PRIVATE
		USE_GLFW
	)
endif()
