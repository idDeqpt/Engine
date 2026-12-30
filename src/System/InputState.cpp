#include <Engine/System/InputState.hpp>


namespace eng::sys
{

InputState::InputState():
	m_keyboard(m_sbus),
	m_mouse(m_sbus)
{}

void InputState::nextFrame()
{
	m_keyboard.nextFrame();
	m_mouse.nextFrame();
}

} //namespace eng::sys