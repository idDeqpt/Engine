#ifndef SYSTEM_API_GLFW_API_CLASS_HEADER
#define SYSTEM_API_GLFW_API_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/Api.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/EventManager.hpp>

#include <memory>
#include <string>

namespace eng::sys::GLFW
{
	class Api : public sys::Api
	{
	public:
		static bool isAvailable();
		Type getType() const override;

		#ifdef USE_GLFW

		void* (*getProcAddressLoader())(const char*) const override;

		std::unique_ptr<sys::Window>       createWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config) override;
		std::unique_ptr<sys::EventManager> createEventManager(sys::Window& window, core::SignalBus& sbus) override;

	protected:
		bool initialize_impl() override;
		void finalize_impl() override;

		#endif
	};
}

#endif //SYSTEM_API_GLFW_API_CLASS_HEADER