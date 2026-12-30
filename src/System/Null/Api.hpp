#ifndef SYSTEM_API_NULL_API_CLASS_HEADER
#define SYSTEM_API_NULL_API_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/Api.hpp>
#include <Engine/System/Window.hpp>

#include <memory>
#include <string>

#include "Window.hpp"

namespace eng::sys::Null
{
	class Api : public sys::Api
	{
	public:
		static bool isAvailable() {return true;}
		Type getType() const override {return sys::Api::Type::NULL_API;}

		void* (*getProcAddressLoader())(const char*) const override {return [](const char*) -> void* {return nullptr;};}

	protected:
		bool initialize_impl() override {return true;}
		void finalize_impl()   override {}

		void pollEvents_impl() override {}
		std::shared_ptr<sys::Window> createWindow_impl(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config) override {return std::make_shared<Null::Window>(width, height, title, gl_config);}
	};
}

#endif //SYSTEM_API_NULL_API_CLASS_HEADER