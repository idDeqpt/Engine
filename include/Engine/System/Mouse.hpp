#ifndef MOUSE_CLASS_HEADER
#define MOUSE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/ButtonDevice.hpp>
#include <Engine/System/AxisDevice.hpp>
#include <Engine/Math/Vec.hpp>

namespace eng::core
{
	class SignalBus;
}

namespace eng::sys
{
	class ENGINE_EXPORT Mouse : public ButtonDevice<8>, public AxisDevice<3>
	{
	public:
		enum Button
		{
			BUTTON_1 = 0,
			BUTTON_2 = 1,
			BUTTON_3 = 2,
			BUTTON_4 = 3,
			BUTTON_5 = 4,
			BUTTON_6 = 5,
			BUTTON_7 = 6,
			BUTTON_8 = 7,
			LEFT   = BUTTON_1,
			RIGHT  = BUTTON_2,
			MIDDLE = BUTTON_3
		};

		enum Axis
		{
			X,
			Y,
			WHEEL
		};

		enum CursorMode
		{
			NORMAL   = 0x00034001,
			DISABLE  = 0x00034003,
			CAPTURED = 0x00034004,
			HIDDEN   = 0x00034002
		};

		Mouse(core::SignalBus& sbus);

		bool isPressed(Mouse::Button button) const;
		bool isJustPressed(Mouse::Button button) const;
		bool isReleased(Mouse::Button button) const;
		bool isJustReleased(Mouse::Button button) const;

		bool moved() const;
		mth::Vec2 getPosition() const;
		mth::Vec2 getDelta() const;

		bool axisChanged(Mouse::Axis axis) const;
		float getValue(Mouse::Axis axis) const;
		float getDelta(Mouse::Axis axis) const;

		void click_handler(int button, int action, int mode);
		void move_handler(int x, int y);

		void nextFrame();

	protected:
		bool m_moved;
		core::SignalBus& m_sbus;
	};
}

#endif //MOUSE_CLASS_HEADER