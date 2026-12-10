#include <Engine/System/Window.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Core/Logger.hpp>

#include <algorithm>
#include <GLFW/glfw3.h>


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


Window::Window(int width, int height, const std::string& title):
	m_size(width, height)
{
	glfwWindowHint(GLFW_POSITION_X, 0);
	glfwWindowHint(GLFW_POSITION_Y, 30);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);

	window_ptr = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (window_ptr == nullptr)
	{
		core::Logger::error("Failed to create window");
		return;
	}
	glfwMakeContextCurrent(window_ptr);
	glfwSwapInterval(0);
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


void Window::display()
{
	glfwSwapBuffers(window_ptr);
}


void* (*Window::getProcAddressLoader())(const char*)
{
    return [](const char* name) -> void* {
        return reinterpret_cast<void*>(glfwGetProcAddress(name));
    };
}

} //namespace eng::sys