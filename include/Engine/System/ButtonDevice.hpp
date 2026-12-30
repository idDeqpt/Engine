#ifndef BUTTON_DEVICE_CLASS_HEADER
#define BUTTON_DEVICE_CLASS_HEADER

#include <Engine/System/InputDevice.hpp>

namespace eng::sys
{
	template<unsigned int BUTTONS_COUNT>
	class ButtonDevice : public virtual InputDevice
	{
	public:
		enum Action
		{
			PRESSED = 1,
			REPEATED = 2,
			RELEASED = 0
		};

		struct ButtonState
		{
			bool is_pressed = false;
			unsigned int last_change_frame = 0;
		};

		ButtonDevice();
		virtual ~ButtonDevice() = default;

		bool isPressed(int key_code) const;
		bool isJustPressed(int key_code) const;
		bool isReleased(int key_code) const;
		bool isJustReleased(int key_code) const;

	protected:
		ButtonState m_buttons_states[BUTTONS_COUNT];
	};
}

#include <Engine/System/ButtonDevice.inl>

#endif //BUTTON_DEVICE_CLASS_HEADER