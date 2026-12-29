#ifndef SYSTEM_API_EVENT_MANAGER_CLASS_HEADER
#define SYSTEM_API_EVENT_MANAGER_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/Keyboard.hpp>
#include <Engine/System/Mouse.hpp>

namespace eng
{
namespace core {class SignalBus;}
namespace sys
{
	class ENGINE_EXPORT EventManager
	{
	public:
		EventManager(core::SignalBus& sbus):
			m_sbus(sbus),
			m_keyboard(sbus),
			m_mouse(sbus)
		{}
		virtual ~EventManager() = default;

		virtual void pull() = 0;
		virtual void setCursorMode(Mouse::CursorMode mode) = 0;

		core::SignalBus& getSignalBus() {return m_sbus;}
		Keyboard& getKeyboard() {return m_keyboard;}
		Mouse&    getMouse()    {return m_mouse;}
		Mouse::CursorMode getCursorMode() const {return m_cursor_mode;}

	protected:
		core::SignalBus& m_sbus;
		Keyboard m_keyboard;
		Mouse    m_mouse;
		Mouse::CursorMode m_cursor_mode;
	};
}}

#endif //SYSTEM_API_EVENT_MANAGER_CLASS_HEADER