#ifndef SYSTEM_API_NULL_WINDOW_CLASS_HEADER
#define SYSTEM_API_NULL_WINDOW_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/Math/Vec.hpp>

#include <optional>
#include <string>

#include "NativeGLContext.hpp"

namespace eng::sys::Null
{
	class Window : public sys::Window
	{
	public:
		Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config)
		{
			m_size = {width, height};
			if (gl_config != std::nullopt)
				m_gl_context.emplace();
		}

		void setTitle(const std::string& new_title) override {}
		void setCursorMode(CursorMode mode) override {m_cursor_mode = mode;}

		bool isOpen() const override {return m_opened;}
		void close() override {m_opened = false;}

		void resize(mth::Vec2 new_size) override {m_size = new_size;}

		core::NativeGLContext* getNativeGLContext() override {return m_gl_context.has_value() ? &(m_gl_context.value()) : nullptr;}

	protected:
		bool m_opened = true;
		std::optional<NativeGLContext> m_gl_context = std::nullopt;
	};
}

#endif //SYSTEM_API_NULL_WINDOW_CLASS_HEADER