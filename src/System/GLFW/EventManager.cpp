#include "EventManager.hpp"

#include <Engine/Core/SignalBus.hpp>
#include <Engine/System/Keyboard.hpp>
#include <Engine/System/Mouse.hpp>
#include <Engine/System/Window.hpp>

#include <GLFW/glfw3.h>

#include "Window.hpp"


namespace eng::sys::GLFW
{

namespace
{

void window_resize_callback(GLFWwindow* window_ptr, int width, int height)
{
	eng::sys::GLFW::EventManager* self = static_cast<eng::sys::GLFW::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getSignalBus().emit("on_change_config_window_size", eng::mth::Vec2(width, height));
}

void key_callback(GLFWwindow* window_ptr, int key, int scancode, int action, int mode)
{
	eng::sys::GLFW::EventManager* self = static_cast<eng::sys::GLFW::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getKeyboard().action_handler(key, scancode, action, mode);
}

void mouse_button_callback(GLFWwindow* window_ptr, int button, int action, int mode)
{
	eng::sys::GLFW::EventManager* self = static_cast<eng::sys::GLFW::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getMouse().click_handler(button, action, mode);
}

void cursor_position_callback(GLFWwindow* window_ptr, double xpos, double ypos)
{
	eng::sys::GLFW::EventManager* self = static_cast<eng::sys::GLFW::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getMouse().move_handler(xpos, ypos);
}

} //namespace


EventManager::EventManager(sys::Window& window, core::SignalBus& sbus):
	m_window(static_cast<GLFW::Window&>(window)),
	sys::EventManager(sbus)
{}


void EventManager::pull()
{
	m_keyboard.nextFrame();
	m_mouse.nextFrame();

	GLFWwindow* handle = m_window.getHandler();
	glfwSetWindowUserPointer(handle, this);

	glfwSetWindowSizeCallback( handle, window_resize_callback);
	glfwSetKeyCallback(        handle, key_callback);
	glfwSetMouseButtonCallback(handle, mouse_button_callback);
	glfwSetCursorPosCallback(  handle, cursor_position_callback);

	glfwPollEvents();
}


void EventManager::setCursorMode(Mouse::CursorMode mode)
{
	m_cursor_mode = mode;
	glfwSetInputMode(m_window.getHandler(), GLFW_CURSOR, mode);
}

} //namespace eng::sys