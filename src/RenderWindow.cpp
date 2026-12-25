#include <Engine/RenderWindow.hpp>

#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/Capability.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/Math/Vec.hpp>

#include <algorithm>
#include <string>


namespace eng
{

RenderWindow::RenderWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config):
	m_window(sys::Api::getInstance()->createWindow(width, height, title, gl_config)),
	gfx::RenderTarget()
{
	setViewport(0, 0, width, height);
	setViewportSize(m_window->getSize());
	setViewportCentering(0.5);
	setViewportScaling(ViewportScaling::FIXED);
	updateViewport();
}


void RenderWindow::resize(mth::Vec2 new_size)
{
    m_window->resize(new_size);
	updateViewport();
}

void RenderWindow::setViewportCentering(mth::Vec2 ratio)
{
	m_centering_ratio = ratio;
}

void RenderWindow::setViewportSize(mth::Vec2 new_size)
{
	m_window_viewport_size = new_size;
}

void RenderWindow::setViewportScaling(RenderWindow::ViewportScaling mode)
{
	m_scaling_mode = mode;
}

void RenderWindow::updateViewport()
{
	switch (m_scaling_mode)
	{
	case ViewportScaling::FIXED:
		{
			m_viewport_size = m_window_viewport_size;
			break;
		}
	case ViewportScaling::STRETCH:
		{
			m_viewport_size = m_window->getSize();
			break;
		}
	}

	mth::Vec2 pocket = m_window->getSize() - m_viewport_size;
	m_viewport_pos.x = std::clamp<float>(m_centering_ratio.x, 0, 1)*pocket.x;
	m_viewport_pos.y = std::clamp<float>(m_centering_ratio.y, 0, 1)*pocket.y;
	setViewport(m_viewport_pos.x, m_viewport_pos.y, m_viewport_size.x, m_viewport_size.y);
}


void RenderWindow::clear(const gfx::Color& color)
{
	mth::Vec2 w_size = m_window->getSize();
	
	gfx::gl::Capability cap;
	cap.scissor_test = gfx::gl::Capability::Mode::ENABLED;
	gfx::gl::Api::getInstance()->setCapability(cap);
	gfx::gl::Api::getInstance()->setScissor(0, 0, w_size.x, w_size.y);
	RenderTarget::clear(gfx::Color(0));

	gfx::gl::Api::getInstance()->setScissor(m_viewport_pos.x, m_viewport_pos.y, m_viewport_size.x, m_viewport_size.y);
	RenderTarget::clear(color);
}

} //namespace eng::sys