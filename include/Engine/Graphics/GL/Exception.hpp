#ifndef GRAPHICS_GL_EXCEPTION_CLASS_HEADER
#define GRAPHICS_GL_EXCEPTION_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/Exception.hpp>

namespace eng::gfx::gl
{
	class ENGINE_EXPORT Error : virtual public gfx::Error {
		public: using gfx::Error::Error;
	};

	class ENGINE_EXPORT ShaderError : public Error, public gfx::ShaderError
	{
	public:
		explicit ShaderError(const std::string& msg): gfx::Error(msg), Error(msg), gfx::ShaderError(msg) {}
		explicit ShaderError(const char* msg):        gfx::Error(msg), Error(msg), gfx::ShaderError(msg) {}
	};
	
	class ENGINE_EXPORT ShaderCompilerError : public ShaderError {
	public:
		explicit ShaderCompilerError(const std::string& msg): gfx::Error(msg), ShaderError(msg) {}
		explicit ShaderCompilerError(const char* msg):        gfx::Error(msg), ShaderError(msg) {}
	};
}

#endif //GRAPHICS_GL_EXCEPTION_CLASS_HEADER