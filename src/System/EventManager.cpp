#include <Engine/System/EventManager.hpp>

#include <Engine/Core/SignalBus.hpp>
#include <Engine/System/Keyboard.hpp>
#include <Engine/System/Mouse.hpp>
#include <Engine/System/Window.hpp>

#include <GLFW/glfw3.h>

#include "GLFW/Window.hpp"


namespace eng::sys
{

namespace
{

void window_resize_callback(GLFWwindow* window_ptr, int width, int height)
{
	eng::sys::EventManager* self = static_cast<eng::sys::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getSignalBus().emit("on_change_config_window_size", eng::mth::Vec2(width, height));
}

void key_callback(GLFWwindow* window_ptr, int key, int scancode, int action, int mode)
{
	eng::sys::EventManager* self = static_cast<eng::sys::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getKeyboard().action_handler(key, scancode, action, mode);
}

void mouse_button_callback(GLFWwindow* window_ptr, int button, int action, int mode)
{
	eng::sys::EventManager* self = static_cast<eng::sys::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getMouse().click_handler(button, action, mode);
}

void cursor_position_callback(GLFWwindow* window_ptr, double xpos, double ypos)
{
	eng::sys::EventManager* self = static_cast<eng::sys::EventManager*>(glfwGetWindowUserPointer(window_ptr));
	if (self)
		self->getMouse().move_handler(xpos, ypos);
}

} //namespace


EventManager::EventManager(core::SignalBus& sbus):
	m_sbus(sbus),
	m_keyboard(sbus),
	m_mouse(sbus),
	m_cursor_mode(Mouse::CursorMode::NORMAL),
	m_active_window(nullptr) {};


void EventManager::setActiveWindow(Window& window)
{
	m_active_window = &window;

	GLFWwindow* handle = static_cast<GLFW::Window*>(m_active_window)->getHandler();
	glfwSetWindowUserPointer(handle, this);

	glfwSetWindowSizeCallback( handle, window_resize_callback);
	glfwSetKeyCallback(        handle, key_callback);
	glfwSetMouseButtonCallback(handle, mouse_button_callback);
	glfwSetCursorPosCallback(  handle, cursor_position_callback);
}

void EventManager::pull()
{
	m_keyboard.nextFrame();
	m_mouse.nextFrame();

	glfwPollEvents();
}


Keyboard& EventManager::getKeyboard()
{
	return m_keyboard;
}

Mouse& EventManager::getMouse()
{
	return m_mouse;
}

core::SignalBus& EventManager::getSignalBus()
{
	return m_sbus;
}


void EventManager::setCursorMode(Mouse::CursorMode mode)
{
	m_cursor_mode = mode;
	glfwSetInputMode(static_cast<GLFW::Window*>(m_active_window)->getHandler(), GLFW_CURSOR, mode);
}

Mouse::CursorMode EventManager::getCursorMode()
{
	return m_cursor_mode;
}

} //namespace eng::sys