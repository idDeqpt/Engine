#ifndef SYSTEM_API_GLFW_WINDOW_CLASS_HEADER
#define SYSTEM_API_GLFW_WINDOW_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/Math/Vec.hpp>

#include <optional>
#include <string>

#include "NativeGLContext.hpp"

struct GLFWwindow;

namespace eng::sys::GLFW
{
	class Window : public sys::Window
	{
	public:
		Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config);

		GLFWwindow* getHandler() {return m_window_ptr;}

		void setTitle(const std::string& new_title) override;
		void setCursorMode(CursorMode mode) override;

		bool isOpen() const override;
		void close() override;

		void resize(mth::Vec2 new_size) override;

		void onNativeResize(mth::Vec2 new_size);

		core::NativeGLContext* getNativeGLContext() override;

	protected:
		GLFWwindow* m_window_ptr = nullptr;
		std::optional<NativeGLContext> m_gl_context = std::nullopt;
	};
}

#endif //SYSTEM_API_GLFW_WINDOW_CLASS_HEADER