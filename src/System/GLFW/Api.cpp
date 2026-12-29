#include "Api.hpp"

namespace eng::sys::GLFW
{

bool Api::isAvailable()
{
	#ifdef USE_GLFW
	return true;
	#endif
	return false;
}

sys::Api::Type Api::getType() const
{
	return sys::Api::Type::GLFW;
}

} //namespace eng::sys::GLFW


#ifdef USE_GLFW

#include <Engine/Core/SignalBus.hpp>

#include <optional>
#include <memory>

#include <GLFW/glfw3.h>

#include "Window.hpp"
#include "EventManager.hpp"

namespace eng::sys::GLFW
{

bool Api::initialize_impl()
{
	if (!glfwInit())
		return false;

	return true;
}

void Api::finalize_impl()
{
	glfwTerminate();
}


void* (*Api::getProcAddressLoader())(const char*) const
{
	return [](const char* name) -> void* {
		return reinterpret_cast<void*>(glfwGetProcAddress(name));
	};
}


std::unique_ptr<sys::Window> Api::createWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config) 
{
	return std::make_unique<GLFW::Window>(width, height, title, gl_config);
}

std::unique_ptr<sys::EventManager> Api::createEventManager(sys::Window& window, core::SignalBus& sbus) 
{
	return std::make_unique<GLFW::EventManager>(window, sbus);
}

} //namespace eng::sys::GLFW

#endif //USE_GLFW