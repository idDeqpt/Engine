#ifndef SYSTEM_API_GLFW_NATIVE_GL_CONTEXT_CLASS_HEADER
#define SYSTEM_API_GLFW_NATIVE_GL_CONTEXT_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>

#include <GLFW/glfw3.h>

namespace eng::sys::GLFW
{
	class NativeGLContext : public core::NativeGLContext
	{
	public:
		NativeGLContext() = default;

		void setActiveWindow(GLFWwindow* window)    {m_window = window; glfwMakeContextCurrent(m_window);}
		void setSwapInterval(int interval) override {                   glfwSwapInterval(interval);}
		void swapBuffers()                 override {                   glfwSwapBuffers(m_window);}

	protected:
		GLFWwindow* m_window = nullptr;
	};
}

#endif //SYSTEM_API_GLFW_NATIVE_GL_CONTEXT_CLASS_HEADER