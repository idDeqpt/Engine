#include <Engine/System/Api.hpp>

#include <memory>

#include "Null/Api.hpp"
#include "GLFW/Api.hpp"


namespace eng::sys
{

std::unique_ptr<Api> Api::s_instance = nullptr;


Api* Api::getInstance()
{
	if (!s_instance)
		createInstance(Type::AUTO);
	return s_instance.get();
}

void Api::createInstance(Type type)
{
	s_instance = createImpl(type);
}


bool Api::initialize()
{
	return initialize_impl();
}

void Api::finalize()
{
	finalize_impl();
}


void Api::pollEvents()
{
	for (auto& w : m_windows)
		if (auto p = w.lock()) p->getInputState().nextFrame();

	pollEvents_impl();
}


std::shared_ptr<Window> Api::createWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config)
{
	auto w = createWindow_impl(width, height, title, gl_config);
	m_windows.push_back(w);
	return w;
}


std::unique_ptr<Api> Api::createImpl(Type type)
{
	if (type == Type::AUTO)
	{
		#ifdef _WIN32
			#ifdef USE_GLFW
				return std::make_unique<GLFW::Api>();
			#endif
		#endif

		#ifdef __linux__
			#ifdef USE_GLFW
				return std::make_unique<GLFW::Api>();
			#endif
		#endif
		
		return std::make_unique<Null::Api>();
	}
	
	switch (type)
	{
		#ifdef USE_GLFW
		case Type::GLFW:
			return std::make_unique<GLFW::Api>();
		#endif
		
		default:
			return std::make_unique<Null::Api>();
	}
}

} //namespace eng::sys