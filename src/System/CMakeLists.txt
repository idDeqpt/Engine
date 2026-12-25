engine_add_submodule(EngineSystem Engine::System)

find_package(GLFW3 REQUIRED)

target_sources(EngineSystem PRIVATE
	DynamicLibrary.cpp
	EventManager.cpp
	Keyboard.cpp
	Mouse.cpp
	NativeGLContext.cpp
	PluginLoaderLibrary.cpp
	Window.cpp
)

target_link_libraries(EngineSystem
	PUBLIC
		Engine::Core
	PRIVATE
		$<BUILD_INTERFACE:GLFW3::GLFW3>
		${CMAKE_DL_LIBS}
)
