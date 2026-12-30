#include <Engine/System/Keyboard.hpp>

#include <Engine/Core/Logger.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/System/ButtonDevice.hpp>


namespace eng::sys
{

Keyboard::Keyboard(core::SignalBus& sbus):
	m_sbus(sbus),
	ButtonDevice<349>() {}


bool Keyboard::isPressed(Keyboard::Key key) const
{
	return ButtonDevice::isPressed(int(key));
}

bool Keyboard::isJustPressed(Keyboard::Key key) const
{
	return ButtonDevice::isJustPressed(int(key));
}

bool Keyboard::isReleased(Keyboard::Key key) const
{
	return ButtonDevice::isReleased(int(key));
}

bool Keyboard::isJustReleased(Keyboard::Key key) const
{
	return ButtonDevice::isJustReleased(int(key));
}


void Keyboard::action_handler(int key, int scancode, int action, int mode)
{
	unsigned int key_i = key;
	if (key == -1) key_i = 0;

	if (action == Action::PRESSED)
	{
		m_buttons_states[key_i] = {true,  m_current_frame};
		m_sbus.emit<Keyboard::Key>("keyboard_just_pressed", static_cast<Keyboard::Key>(key_i));
	}
	else if (action == Action::RELEASED)
	{
		m_buttons_states[key_i] = {false, m_current_frame};
		m_sbus.emit<Keyboard::Key>("keyboard_just_released", static_cast<Keyboard::Key>(key_i));
	}
	else if (action == Action::REPEATED)
		m_sbus.emit<Keyboard::Key>("keyboard_repeated", static_cast<Keyboard::Key>(key_i));
}

} //namespace eng::sys