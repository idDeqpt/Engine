#include "Window.hpp"

#include <Engine/Math/Vec.hpp>
#include <Engine/Core/Logger.hpp>

#include <GLFW/glfw3.h>

#include "NativeGLContext.hpp"

#include <optional>
#include <string>

namespace eng::sys::GLFW
{

Window::Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config)
{
	m_size = {width, height};

	if (gl_config == std::nullopt)
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	else
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_config.value().major);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_config.value().minor);
		if (gl_config.value().core_profile) glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		if (gl_config.value().es)           glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
	}
	
	glfwWindowHint(GLFW_POSITION_X, 30);
	glfwWindowHint(GLFW_POSITION_Y, 30);
	//glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);

	m_window_ptr = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (m_window_ptr == nullptr)
	{
		core::Logger::error("Failed to create window");
		return;
	}

	if (gl_config != std::nullopt)
	{
		m_gl_context.emplace();
		m_gl_context.value().setActiveWindow(m_window_ptr);
		m_gl_context.value().setSwapInterval(0);
	}
}


void Window::setTitle(const std::string& new_title)
{
	glfwSetWindowTitle(m_window_ptr, new_title.c_str());
}


bool Window::isOpen() const
{
	return !glfwWindowShouldClose(m_window_ptr);
}

void Window::close()
{
	glfwSetWindowShouldClose(m_window_ptr, true);
}


void Window::resize(mth::Vec2 new_size)
{
	m_size = new_size;
	glfwSetWindowSize(m_window_ptr, new_size.x, new_size.y);
}


core::NativeGLContext* Window::getNativeGLContext()
{
	return (m_gl_context.has_value() ? &(m_gl_context.value()) : nullptr);
}

} //namespace eng::sys