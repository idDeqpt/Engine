#ifndef SYSTEM_API_NULL_NATIVE_GL_CONTEXT_CLASS_HEADER
#define SYSTEM_API_NULL_NATIVE_GL_CONTEXT_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>

namespace eng::sys::Null
{
	class NativeGLContext : public core::NativeGLContext
	{
	public:
		NativeGLContext() = default;

		void setSwapInterval(int interval) override {}
		void swapBuffers()                 override {}
	};
}

#endif //SYSTEM_API_NULL_NATIVE_GL_CONTEXT_CLASS_HEADER