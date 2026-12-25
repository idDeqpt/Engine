#ifndef RENDER_WINDOW_CLASS_HEADER
#define RENDER_WINDOW_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/Math/Vec.hpp>

#include <optional>
#include <string>

namespace eng
{
	class ENGINE_EXPORT RenderWindow : public gfx::RenderTarget, public sys::Window
	{
	public:
		enum ViewportScaling
		{
			FIXED,
			STRETCH,
		};

		RenderWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config = std::nullopt);

		void resize(mth::Vec2 new_size) override;
		void setViewportSize(mth::Vec2 new_size);
		void setViewportCentering(mth::Vec2 ratio);
		void setViewportScaling(ViewportScaling mode);
		void updateViewport();

		void clear(const gfx::Color& color) override;

	protected:
		mth::Vec2 m_window_viewport_size;
		mth::Vec2 m_centering_ratio;
		ViewportScaling m_scaling_mode;
	};
}

#endif //RENDER_WINDOW_CLASS_HEADER