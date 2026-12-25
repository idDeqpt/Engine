#include <Engine/System/Window.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Core/Logger.hpp>

#include <GLFW/glfw3.h>

#include "./NativeGLContext.hpp"


namespace eng::sys
{

void Window::initialize()
{
	glfwInit();
}

void Window::finalize()
{
	glfwTerminate();
}


Window::Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config):
	m_size(width, height)
{
	if (gl_config == std::nullopt)
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	else
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_config.value().major);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_config.value().minor);
		if (gl_config.value().core_profile) glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		if (gl_config.value().es)           glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
	}
	
	glfwWindowHint(GLFW_POSITION_X, 0);
	glfwWindowHint(GLFW_POSITION_Y, 30);
	//glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);

	window_ptr = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (window_ptr == nullptr)
	{
		core::Logger::error("Failed to create window");
		return;
	}

	if (gl_config != std::nullopt)
	{
		glfwMakeContextCurrent(window_ptr);
		glfwSwapInterval(0);
	}

	m_gl_context = std::make_unique<sys::NativeGLContext>(window_ptr);
}


void Window::setTitle(const std::string& new_title)
{
	glfwSetWindowTitle(window_ptr, new_title.c_str());
}


GLFWwindow* Window::getHandler()
{
	return window_ptr;
}


bool Window::isOpen() const
{
	return !glfwWindowShouldClose(window_ptr);
}

void Window::close()
{
	glfwSetWindowShouldClose(window_ptr, true);
}


void Window::resize(mth::Vec2 new_size)
{
	m_size = new_size;
	glfwSetWindowSize(window_ptr, new_size.x, new_size.y);
}

core::NativeGLContext* Window::getNativeGLContext()
{
	return m_gl_context.get();
}


void* (*Window::getProcAddressLoader())(const char*)
{
    return [](const char* name) -> void* {
        return reinterpret_cast<void*>(glfwGetProcAddress(name));
    };
}

} //namespace eng::sys