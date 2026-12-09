#ifndef SHADER_CLASS_HEADER
#define SHADER_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/GL/Shader.hpp>
#include <Engine/Core/Resource.hpp>
#include <Engine/Math/Vec.hpp>

#include <string>
#include <memory>

namespace eng::gfx
{
	//Compiles from glsl v450
	class ENGINE_EXPORT Shader : public core::Resource
	{
	public:
		Shader();

		bool loadFromFile(std::initializer_list<std::string> paths) override;
		void loadFromFile(const std::string& vertex_path, const std::string& fragment_path);
		void loadFromBuffer(const char* vertex_buffer, const char* fragment_buffer);

		bool setUniform(const std::string& name, bool value)         {return m_shader->setUniform(name, value);}
		bool setUniform(const std::string& name, int value)          {return m_shader->setUniform(name, value);}
		bool setUniform(const std::string& name, unsigned int value) {return m_shader->setUniform(name, value);}
		bool setUniform(const std::string& name, float value)        {return m_shader->setUniform(name, value);}
		bool setUniform(const std::string& name, const mth::Vec3& vec) {return m_shader->setUniform(name, vec);}
		bool setUniform(const std::string& name, const mth::Mat3& mat) {return m_shader->setUniform(name, mat);}
		bool setUniform(const std::string& name, const mth::Mat4& mat) {return m_shader->setUniform(name, mat);}
		bool setUniform3fv(const std::string& name, const float* values_ptr) {return m_shader->setUniform3fv(name, values_ptr);}
		bool setUniform4fv(const std::string& name, const float* values_ptr) {return m_shader->setUniform4fv(name, values_ptr);}

		bool use();

	protected:
		std::unique_ptr<gl::Shader> m_shader;
	};
}

#endif //SHADER_CLASS_HEADER