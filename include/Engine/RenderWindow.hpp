#ifndef RENDER_WINDOW_CLASS_HEADER
#define RENDER_WINDOW_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/System/Api.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Math/Vec.hpp>

#include <optional>
#include <string>
#include <memory>

namespace eng
{
	class ENGINE_EXPORT RenderWindow : public gfx::RenderTarget
	{
	public:
		enum ViewportScaling
		{
			FIXED,
			STRETCH,
		};

		RenderWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config = std::nullopt);

		void setViewportSize(mth::Vec2 new_size);
		void setViewportCentering(mth::Vec2 ratio);
		void setViewportScaling(ViewportScaling mode);
		void updateViewport();

		void resize(mth::Vec2 new_size);

		void clear(const gfx::Color& color) override;

		bool isOpen() const {return m_window->isOpen();}

		void setTitle(const std::string& title) {m_window->setTitle(title);}
		void setCursorMode(sys::Window::CursorMode mode) {m_window->setCursorMode(mode);}

		core::NativeGLContext* getNativeGLContext() {return m_window->getNativeGLContext();}

		const sys::InputState& getInputState() const {return m_window->getInputState();}
		sys::InputState& getInputState() {return m_window->getInputState();}

	protected:
		mth::Vec2 m_window_viewport_size;
		mth::Vec2 m_centering_ratio;
		ViewportScaling m_scaling_mode;
		std::shared_ptr<sys::Window> m_window;
	};
}

#endif //RENDER_WINDOW_CLASS_HEADER