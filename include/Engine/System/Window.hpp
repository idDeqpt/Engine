#ifndef SYSTEM_API_WINDOW_INTERFACE_HEADER
#define SYSTEM_API_WINDOW_INTERFACE_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/Math/Vec.hpp>

#include <string>

namespace eng::sys
{
	class ENGINE_EXPORT Window
	{
	public:
		virtual ~Window() = default;

		virtual void setTitle(const std::string& new_title) = 0;

		virtual bool isOpen() const = 0;
		virtual void close() = 0;

		virtual void resize(mth::Vec2 new_size) = 0;
		
		virtual core::NativeGLContext* getNativeGLContext() = 0;
		
		mth::Vec2 getSize() {return m_size;}
		
	protected:
		mth::Vec2 m_size;
	};
}

#endif //SYSTEM_API_WINDOW_INTERFACE_HEADER