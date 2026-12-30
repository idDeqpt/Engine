#include "Window.hpp"

#include <Engine/Platform.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Core/Logger.hpp>

#include <GLFW/glfw3.h>

#include "NativeGLContext.hpp"

#include <optional>
#include <string>

namespace eng::sys::GLFW
{

namespace
{

void window_resize_callback(GLFWwindow* window_ptr, int width, int height)
{
	eng::sys::GLFW::Window* self = static_cast<eng::sys::GLFW::Window*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
	{
		self->onNativeResize({width, height});
		self->getInputState().getBus().emit("window_resized", eng::mth::Vec2(width, height));
	}
}

void key_callback(GLFWwindow* window_ptr, int key, int scancode, int action, int mode)
{
	eng::sys::GLFW::Window* self = static_cast<eng::sys::GLFW::Window*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getInputState().getKeyboard().action_handler(key, scancode, action, mode);
}

void mouse_button_callback(GLFWwindow* window_ptr, int button, int action, int mode)
{
	eng::sys::GLFW::Window* self = static_cast<eng::sys::GLFW::Window*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getInputState().getMouse().click_handler(button, action, mode);
}

void cursor_position_callback(GLFWwindow* window_ptr, double xpos, double ypos)
{
	eng::sys::GLFW::Window* self = static_cast<eng::sys::GLFW::Window*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getInputState().getMouse().move_handler(xpos, ypos);
}

int cursorModeToGlfwCursorMode(eng::sys::Window::CursorMode mode)
{
	switch (mode)
	{
		case eng::sys::Window::CursorMode::NORMAL:   return 0x00034001;
		case eng::sys::Window::CursorMode::DISABLE:  return 0x00034003;
		case eng::sys::Window::CursorMode::CAPTURED: return 0x00034004;
		case eng::sys::Window::CursorMode::HIDDEN:   return 0x00034002;
	}
}

} //namespace


Window::Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config)
{
	m_size = {width, height};

	if (gl_config == std::nullopt)
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	else
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_config.value().major);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_config.value().minor);
		if (gl_config.value().es)
			glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
		if (gl_config.value().core_profile)
		{
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
			#if defined(ENGINE_PLATFORM_MACOS) || defined(ENGINE_PLATFORM_IOS)
				glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
			#endif
		}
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

	glfwSetWindowUserPointer(m_window_ptr, this);

	glfwSetWindowSizeCallback( m_window_ptr, window_resize_callback);
	glfwSetKeyCallback(        m_window_ptr, key_callback);
	glfwSetMouseButtonCallback(m_window_ptr, mouse_button_callback);
	glfwSetCursorPosCallback(  m_window_ptr, cursor_position_callback);
}


void Window::setTitle(const std::string& new_title)
{
	glfwSetWindowTitle(m_window_ptr, new_title.c_str());
}

void Window::setCursorMode(CursorMode mode)
{
	m_cursor_mode = mode;

	glfwSetInputMode(m_window_ptr, GLFW_CURSOR, cursorModeToGlfwCursorMode(mode));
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

void Window::onNativeResize(mth::Vec2 new_size)
{
	m_size = new_size;
}


core::NativeGLContext* Window::getNativeGLContext()
{
	return (m_gl_context.has_value() ? &(m_gl_context.value()) : nullptr);
}

} //namespace eng::sys