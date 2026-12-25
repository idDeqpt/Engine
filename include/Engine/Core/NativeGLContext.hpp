#ifndef NATIVE_GL_CONTEXT_INTERFACE_HEADER
#define NATIVE_GL_CONTEXT_INTERFACE_HEADER

#include <Engine/Export.hpp>

namespace eng::core
{
	class ENGINE_EXPORT NativeGLContext
	{
	public:
		struct Config
		{
			int major;
			int minor;
			bool core_profile;
			bool es;
		};

		virtual ~NativeGLContext() = default;

		virtual void makeCurrent() = 0;
		virtual void swapBuffers() = 0;
		virtual void setSwapInterval(int interval) = 0;
	};
}

#endif //NATIVE_GL_CONTEXT_INTERFACE_HEADER