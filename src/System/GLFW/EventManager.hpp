#ifndef SYSTEM_API_GLFW_EVENT_MANAGER_CLASS_HEADER
#define SYSTEM_API_GLFW_EVENT_MANAGER_CLASS_HEADER

#include <Engine/System/EventManager.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/Mouse.hpp>

namespace eng
{
namespace core {class SignalBus;}
namespace sys::GLFW
{
	class Window;

	class EventManager : public sys::EventManager
	{
	public:
		EventManager(sys::Window& window, core::SignalBus& sbus);
		~EventManager() = default;

		void pull() override;
		void setCursorMode(Mouse::CursorMode mode) override;

	protected:
		GLFW::Window& m_window;
	};
}}

#endif //SYSTEM_API_GLFW_EVENT_MANAGER_CLASS_HEADER