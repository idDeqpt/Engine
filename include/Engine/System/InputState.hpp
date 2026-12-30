#ifndef SYSTEM_INPUT_STATE_CLASS_HEADER
#define SYSTEM_INPUT_STATE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/System/Keyboard.hpp>
#include <Engine/System/Mouse.hpp>

namespace eng::sys
{
	class ENGINE_EXPORT InputState
	{
	public:
		InputState();
		~InputState() = default;

		core::SignalBus& getBus() {return m_sbus;}
		Keyboard& getKeyboard() {return m_keyboard;}
		Mouse&    getMouse()    {return m_mouse;}

		const Keyboard& getKeyboard() const {return m_keyboard;}
		const Mouse&    getMouse()    const {return m_mouse;}

		void nextFrame();

	protected:
		core::SignalBus m_sbus;
		Keyboard m_keyboard;
		Mouse    m_mouse;
	};
}

#endif //SYSTEM_INPUT_STATE_CLASS_HEADER