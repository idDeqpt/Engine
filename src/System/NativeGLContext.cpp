#include "./NativeGLContext.hpp"

#include <GLFW/glfw3.h>

namespace eng::sys
{

NativeGLContext::NativeGLContext(GLFWwindow* window):
    m_window(window)
{}


void NativeGLContext::makeCurrent()
{
    glfwMakeContextCurrent(m_window);
}

void NativeGLContext::swapBuffers()
{
    glfwSwapBuffers(m_window);
}

void NativeGLContext::setSwapInterval(int interval)
{
    glfwSwapInterval(interval);
}

} //namespace eng::sys