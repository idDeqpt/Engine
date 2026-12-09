#include <Engine/Graphics/Shader.hpp>

#include <Engine/Graphics/GL/Exception.hpp>
#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/Shader.hpp>
#include <Engine/Graphics/Exception.hpp>
#include <Engine/Math/Vec.hpp>

#include <fstream>
#include <sstream>
#include <string>


namespace eng
{

gfx::Shader::Shader():
	m_shader(gl::Api::getInstance()->createShader())
{}


bool gfx::Shader::loadFromFile(std::initializer_list<std::string> paths)
{
	try
	{
		loadFromFile(*paths.begin(), *(paths.begin() + 1));
		return true;
	}
	catch (const gl::ShaderError& e)
	{
		return false;
	}
}

void gfx::Shader::loadFromFile(const std::string& vertex_path, const std::string& fragment_path)
{
	std::string vertex_source;
	std::ifstream vertex_file(vertex_path);
	if (!vertex_file)
	{
		vertex_file.close();
		throw gfx::ShaderError("Vertex shader file does not exist in the path: " + vertex_path);
	}
	std::stringstream vertex_buffer;
	vertex_buffer << vertex_file.rdbuf();
	vertex_file.close();

	std::string fragment_source;
	std::ifstream fragment_file(fragment_path);
	if (!fragment_file)
	{
		fragment_file.close();
		throw gfx::ShaderError("Fragment shader file does not exist in the path: " + fragment_path);
	}
	std::stringstream fragment_buffer;
	fragment_buffer << fragment_file.rdbuf();
	fragment_file.close();

	try
	{
		loadFromBuffer(vertex_buffer.str().c_str(), fragment_buffer.str().c_str());
	}
	catch (const gl::ShaderError& e)
	{
		throw e;
	}
}

void gfx::Shader::loadFromBuffer(const char* vertex_buffer, const char* fragment_buffer)
{
	try
	{
		m_shader->loadFromBuffer(vertex_buffer, fragment_buffer);
	}
	catch (const gl::ShaderError& e)
	{
		throw e;
	}
}


bool gfx::Shader::use()
{
	m_shader->use();
	return true;
}

} //namespace eng