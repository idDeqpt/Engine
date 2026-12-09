#ifndef INPUT_DEVICE_CLASS_HEADER
#define INPUT_DEVICE_CLASS_HEADER

#include <Engine/Export.hpp>

namespace eng::sys
{
	class ENGINE_EXPORT InputDevice
	{
	public:
		InputDevice() : m_current_frame(0) {}
		virtual ~InputDevice() = default;

		void nextFrame() {m_current_frame++;}

	protected:
		unsigned int m_current_frame;
	};
}

#endif //INPUT_DEVICE_CLASS_HEADER