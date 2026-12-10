#ifdef USE_OPENGL_3_3

#include "Api.hpp"
#include "Shader.hpp"
#include "ShaderCompiler.hpp"

#include <Engine/Graphics/GL/Exception.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Math/Mat.hpp>

#include <string>
#include <memory>

#include <glad/ogl33.h>


namespace eng::gfx::gl::OpenGL33
{

Shader::Shader():
	m_shader_compiler(Api::getInstance()->createShaderCompiler())
{}

void Shader::loadFromBuffer(const char* vertex_buffer, const char* fragment_buffer)
{
	if (m_shader_program_id)
	{
		glDeleteProgram(m_shader_program_id);
		m_shader_program_id = 0;
	}
	m_locations_dictionary.clear();
	
	constexpr unsigned int LOG_BUFFER_SIZE = 512;
	char log[LOG_BUFFER_SIZE];
	GLint success;
	std::string shader_source;
	const GLchar* shader_source_ptr;

	try
	{
		m_shader_compiler->compileSpirV(ShaderCompiler::ShaderType::VERTEX, vertex_buffer);
		shader_source = m_shader_compiler->compileTarget();
		shader_source_ptr = shader_source.data();
	}
	catch (const ShaderCompilerError& e)
	{
		throw e;
	}

	unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex_shader, 1, &shader_source_ptr, NULL);
	glCompileShader(vertex_shader);
	glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertex_shader, LOG_BUFFER_SIZE, 0, log);
		glDeleteShader(vertex_shader);
		throw ShaderError(log);
	}

	try
	{
		m_shader_compiler->compileSpirV(ShaderCompiler::ShaderType::FRAGMENT, fragment_buffer);
		shader_source = m_shader_compiler->compileTarget();
		shader_source_ptr = shader_source.data();
	}
	catch (const ShaderCompilerError& e)
	{
		glDeleteShader(vertex_shader);
		throw e;
	}

	unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment_shader, 1, &shader_source_ptr, NULL);
	glCompileShader(fragment_shader);
	glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragment_shader, LOG_BUFFER_SIZE, 0, log);
		glDeleteShader(vertex_shader);
		glDeleteShader(fragment_shader);
		throw ShaderError(log);
	}

	m_shader_program_id = glCreateProgram();
	glAttachShader(m_shader_program_id, vertex_shader);
	glAttachShader(m_shader_program_id, fragment_shader);
	glLinkProgram(m_shader_program_id);

	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

	glGetProgramiv(m_shader_program_id, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(m_shader_program_id, LOG_BUFFER_SIZE, 0, log);
		glDeleteProgram(m_shader_program_id);
		m_shader_program_id = 0;
		throw gl::ShaderError(log);
	}
}


bool Shader::setUniform(const std::string& name, bool value)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform1i(location, value);
	return true;
}

bool Shader::setUniform(const std::string& name, int value)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform1i(location, value);
	return true;
}

bool Shader::setUniform(const std::string& name, unsigned int value)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform1ui(location, value);
	return true;
}

bool Shader::setUniform(const std::string& name, float value)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform1f(location, value);
	return true;
}

bool Shader::setUniform(const std::string& name, const mth::Vec3& vec)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform3fv(location, 1, &vec.x);
	return true;
}

bool Shader::setUniform(const std::string& name, const mth::Mat3& mat)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniformMatrix3fv(location, 1, GL_TRUE, mat.values);
	return true;
}

bool Shader::setUniform(const std::string& name, const mth::Mat4& mat)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniformMatrix4fv(location, 1, GL_TRUE, mat.values);
	return true;
}

bool Shader::setUniform3fv(const std::string& name, const float* values_ptr)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform3fv(location, 1, values_ptr);
	return true;
}

bool Shader::setUniform4fv(const std::string& name, const float* values_ptr)
{
	int location = getUniformLocation(name);
	if (location == -1)
		return false;

	glUniform4fv(location, 1, values_ptr);
	return true;
}


void Shader::use()
{
	if (m_shader_program_id && (Api::s_cache.shader_id != m_shader_program_id))
	{
		glUseProgram(m_shader_program_id);
		Api::s_cache.shader_id = m_shader_program_id;
	}
}


int Shader::getUniformLocation(const std::string& name)
{
	auto [it, inserted] = m_locations_dictionary.try_emplace(name, -1);
	if (inserted)
		it->second = glGetUniformLocation(m_shader_program_id, name.c_str());
	return it->second;

}

} //namespace eng::gfx::gl::OpenGL33

#endif //USE_OPENGL_3_3
