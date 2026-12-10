set(ROOT_SOURCE_FILES
	Engine.cpp
	RenderWindow.cpp)

set(CORE_SOURCE_FILES
	Core/ConfigManager.cpp
	Core/DefaultAppPlugin.cpp
	Core/Logger.cpp
	Core/NameTag.cpp
	Core/Node.cpp
	Core/Node2D.cpp
	Core/Node3D.cpp
	Core/NodeNameTag.cpp
	Core/PluginLoaderInProcess.cpp
	Core/PluginManager.cpp
	Core/ResourceManager.cpp
	Core/SignalBus.cpp
	Core/String.cpp
	Core/Timer.cpp
	Core/TimeManager.cpp)

set(GRAPHICS_SOURCE_FILES
	Graphics/GL/Api.cpp
	Graphics/GL/ShaderCompiler.cpp
	Graphics/GL/TextureHandle.cpp
	Graphics/GL/TexturePool.cpp
	Graphics/GL/Null/Api.cpp
	Graphics/GL/Null/ArrayBuffer.cpp
	Graphics/GL/Null/FrameBuffer.cpp
	Graphics/GL/Null/TextureImpl.cpp
	Graphics/2D/Camera2D.cpp
	Graphics/2D/CanvasItem.cpp
	Graphics/2D/Shape2D.cpp
	Graphics/2D/Sprite2D.cpp
	Graphics/2D/Text2D.cpp
	Graphics/2D/RenderCanvas.cpp
	Graphics/3D/Camera3D.cpp
	Graphics/3D/GeometricMesh.cpp
	Graphics/3D/Mesh.cpp
	Graphics/3D/RenderWorld.cpp
	Graphics/Color.cpp
	Graphics/Font.cpp
	Graphics/LightManager.cpp
	Graphics/Material.cpp
	Graphics/RenderScene.cpp
	Graphics/RenderTarget.cpp
	Graphics/Shader.cpp
	Graphics/Texture.cpp)

set(MATH_SOURCE_FILES
	Math/Quaternion.cpp
	Math/Transform2.cpp
	Math/Transform3.cpp)

set(PHYSICS_SOURCE_FILES
	Physics/2D/BVH.cpp
	Physics/2D/BVHNode.cpp
	Physics/2D/CircleCollider2D.cpp
	Physics/2D/Collider2D.cpp
	Physics/2D/CollisionData.cpp
	Physics/2D/CollisionDetector2D.cpp
	Physics/2D/RectangleCollider2D.cpp
	Physics/2D/RigidBody2D.cpp
	Physics/2D/SimpleCollisionDetectors2D.cpp
	Physics/2D/StaticBody2D.cpp
	Physics/PhysicsWorld.cpp)

set(SYSTEM_SOURCE_FILES
	System/DynamicLibrary.cpp
	System/EventManager.cpp
	System/Keyboard.cpp
	System/Mouse.cpp
	System/PluginLoaderLibrary.cpp
	System/Window.cpp)

target_sources(${PROJECT_NAME} PRIVATE
	${ROOT_SOURCE_FILES}
	${CORE_SOURCE_FILES}
	${GRAPHICS_SOURCE_FILES}
	${MATH_SOURCE_FILES}
	${PHYSICS_SOURCE_FILES}
	${SYSTEM_SOURCE_FILES})

if(BUILD_WITH_OPENGL_3_3)
	target_sources(${PROJECT_NAME} PRIVATE
		Graphics/GL/OpenGL33/Api.cpp
		Graphics/GL/OpenGL33/ShaderCompiler.cpp
		Graphics/GL/OpenGL33/ArrayBuffer.cpp
		Graphics/GL/OpenGL33/FrameBuffer.cpp
		Graphics/GL/OpenGL33/Shader.cpp
		Graphics/GL/OpenGL33/TextureImpl.cpp)
endif()
