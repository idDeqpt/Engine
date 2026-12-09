#ifndef GRAPHICS_OPENGL_3_3_SHADER_COMPILER_CLASS_HEADER
#define GRAPHICS_OPENGL_3_3_SHADER_COMPILER_CLASS_HEADER

#include <Engine/Graphics/GL/ShaderCompiler.hpp>

namespace eng::gfx::gl::OpenGL33
{
	class ShaderCompiler : public gl::ShaderCompiler
	{
	public:
		std::string compileTarget() override;
	};
}

#endif //GRAPHICS_OPENGL_3_3_SHADER_COMPILER_CLASS_HEADER