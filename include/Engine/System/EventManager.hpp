#ifndef EVENT_MANAGER_CLASS_HEADER
#define EVENT_MANAGER_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/Keyboard.hpp>
#include <Engine/System/Mouse.hpp>

namespace eng
{

namespace core
{
	class SignalBus;
} //namespace core

namespace sys
{
	class Window;

	class ENGINE_EXPORT EventManager
	{
	public:
		EventManager(core::SignalBus& sbus);

		void setActiveWindow(Window& window);
		void pull();

		Keyboard& getKeyboard();
		Mouse&    getMouse();
		core::SignalBus& getSignalBus();

		void setCursorMode(Mouse::CursorMode mode);
		Mouse::CursorMode getCursorMode();

	protected:
		core::SignalBus& m_sbus;
		Window*    m_active_window;
		Keyboard   m_keyboard;
		Mouse      m_mouse;
		Mouse::CursorMode m_cursor_mode;
	};
} //namespace sys
} //namespace eng

#endif //EVENT_MANAGER_CLASS_HEADER