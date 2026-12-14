engine_add_submodule(EngineGraphics Engine::Graphics)

find_package(stb REQUIRED)
find_package(Freetype REQUIRED)
find_package(glslang REQUIRED)
find_package(spirv-cross REQUIRED)

target_sources(EngineGraphics PRIVATE
	Color.cpp
	Image.cpp
	Font.cpp
	LightManager.cpp
	Material.cpp
	RenderScene.cpp
	RenderTarget.cpp
	Shader.cpp
	Texture.cpp

	2D/Camera2D.cpp
	2D/CanvasItem.cpp
	2D/RenderCanvas.cpp
	2D/Shape2D.cpp
	2D/Sprite2D.cpp
	2D/Text2D.cpp

	3D/Camera3D.cpp
	3D/GeometricMesh.cpp
	3D/Mesh.cpp
	3D/RenderWorld.cpp

	GL/Api.cpp
	GL/ShaderCompiler.cpp
	GL/TextureHandle.cpp
	GL/TexturePool.cpp

	GL/Null/Api.cpp
	GL/Null/ArrayBuffer.cpp
	GL/Null/FrameBuffer.cpp
	GL/Null/TextureImpl.cpp
)

target_link_libraries(EngineGraphics
	PUBLIC
		Engine::Core
	PRIVATE
		$<BUILD_INTERFACE:
			spirv-cross::spirv-cross
			Freetype::Freetype
			glslang::glslang
		>
)

target_include_directories(EngineGraphics PRIVATE "${STB_INCLUDE_DIR}")

if(BUILD_WITH_OPENGL_3_3)
	find_package(ogl33 REQUIRED)

	target_sources(EngineGraphics PRIVATE
		GL/OpenGL33/Api.cpp
		GL/OpenGL33/ArrayBuffer.cpp
		GL/OpenGL33/FrameBuffer.cpp
		GL/OpenGL33/Shader.cpp
		GL/OpenGL33/ShaderCompiler.cpp
		GL/OpenGL33/TextureImpl.cpp
	)

	target_include_directories(EngineGraphics PRIVATE
		"${OGL33_INCLUDE_DIR}"
	)

	target_compile_definitions(EngineGraphics PRIVATE
		USE_OPENGL_3_3
	)
endif()
