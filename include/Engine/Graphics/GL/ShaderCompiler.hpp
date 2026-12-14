#ifndef SHADER_COMPILER_CLASS_HEADER
#define SHADER_COMPILER_CLASS_HEADER

#include <Engine/Export.hpp>

#include <vector>
#include <string>

namespace eng::gfx::gl
{
	//Compiles from glsl v450
	class ENGINE_EXPORT ShaderCompiler
	{
	public:
		enum class ShaderType
		{
			VERTEX,
			FRAGMENT,
		};

		ShaderCompiler();
		virtual ~ShaderCompiler();

		virtual void compileSpirV(ShaderType type, const char* glsl_450_buffer);
		virtual std::string compileTarget() = 0;

		void clear() {m_spirv_source.clear();}

	protected:
		std::vector<unsigned int> m_spirv_source;
		static inline unsigned int s_instancies_count = 0;
	};
}

#endif //SHADER_COMPILER_CLASS_HEADER