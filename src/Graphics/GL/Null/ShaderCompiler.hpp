#ifndef GRAPHICS_NULL_SHADER_COMPILER_CLASS_HEADER
#define GRAPHICS_NULL_SHADER_COMPILER_CLASS_HEADER

#include <Engine/Graphics/GL/ShaderCompiler.hpp>

namespace eng::gfx::gl::Null
{
	class ShaderCompiler : public gl::ShaderCompiler
	{
	public:
		void compileSpirV(ShaderType type, const char* glsl_450_buffer) override {}
		std::string compileTarget() override {return "";}
	};
}

#endif //GRAPHICS_NULL_SHADER_COMPILER_CLASS_HEADER