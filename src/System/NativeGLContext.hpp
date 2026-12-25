#ifndef NATIVE_GL_CONTEXT_CLASS_HEADER
#define NATIVE_GL_CONTEXT_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>

struct GLFWwindow;

namespace eng::sys
{
	class ENGINE_EXPORT NativeGLContext : public core::NativeGLContext
	{
	public:
		NativeGLContext(GLFWwindow* window);

		void makeCurrent() override;
		void swapBuffers() override;
		void setSwapInterval(int interval) override;

	protected:
		GLFWwindow* m_window;
	};
}

#endif //NATIVE_GL_CONTEXT_CLASS_HEADER