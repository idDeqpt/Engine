#ifndef SYSTEM_API_NULL_EVENT_MANAGER_CLASS_HEADER
#define SYSTEM_API_NULL_EVENT_MANAGER_CLASS_HEADER

#include <Engine/System/EventManager.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/Mouse.hpp>

namespace eng
{
namespace core {class SignalBus;}
namespace sys::Null
{
	class EventManager : public sys::EventManager
	{
	public:
		EventManager(sys::Window& window, core::SignalBus& sbus): sys::EventManager(sbus) {}
		~EventManager() = default;

		void pull() override {}
		void setCursorMode(Mouse::CursorMode mode) override {m_cursor_mode = mode;}
	};
}}

#endif //SYSTEM_API_NULL_EVENT_MANAGER_CLASS_HEADER