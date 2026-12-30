engine_add_submodule(EngineCore Engine::Core)

embed_shader(EngineCore "${CMAKE_CURRENT_SOURCE_DIR}/shaders/default2d.frag" "default2d_frag" "default2d-frag.hpp")
embed_shader(EngineCore "${CMAKE_CURRENT_SOURCE_DIR}/shaders/default2d.vert" "default2d_vert" "default2d-vert.hpp")
embed_shader(EngineCore "${CMAKE_CURRENT_SOURCE_DIR}/shaders/default3d.vert" "default3d_vert" "default3d-vert.hpp")
embed_shader(EngineCore "${CMAKE_CURRENT_SOURCE_DIR}/shaders/default3d-deferred.frag" "default3d_deferred_frag" "default3d_deferred-frag.hpp")
embed_shader(EngineCore "${CMAKE_CURRENT_SOURCE_DIR}/shaders/default3d-deferred-light.frag" "default3d_deferred_light_frag" "default3d_deferred_light-frag.hpp")

target_sources(EngineCore PRIVATE
	ConfigManager.cpp
	DefaultAppPlugin.cpp
	Logger.cpp
	NameTag.cpp
	Node.cpp
	Node2D.cpp
	Node3D.cpp
	NodeNameTag.cpp
	PluginLoaderInProcess.cpp
	PluginManager.cpp
	ResourceManager.cpp
	SignalBus.cpp
	String.cpp
	SubscriptionGroup.cpp
	TimeManager.cpp
	Timer.cpp
)

target_link_libraries(EngineCore PUBLIC Engine::Math)
