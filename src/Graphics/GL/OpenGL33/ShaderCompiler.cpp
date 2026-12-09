#include "ShaderCompiler.hpp"

#include <Engine/Graphics/GL/ShaderCompiler.hpp>

#include <spirv_glsl.hpp>


namespace eng::gfx::gl::OpenGL33
{

std::string ShaderCompiler::compileTarget()
{
	spirv_cross::CompilerGLSL glsl(std::move(m_spirv_source));

	spirv_cross::CompilerGLSL::Options options;
	options.version = 330;
	options.es = false;
	options.emit_uniform_buffer_as_plain_uniforms = true;
	
	glsl.set_common_options(options);

	for (auto& ub : glsl.get_shader_resources().uniform_buffers)
	{
		std::string block_name = glsl.get_name(ub.base_type_id);
		if (block_name.empty())
			block_name = "ubo_" + std::to_string(ub.base_type_id);
		glsl.set_name(ub.id, "u" + block_name);
	}

	return glsl.compile();
}

} //namespace eng::gfx::gl::OpenGL33
