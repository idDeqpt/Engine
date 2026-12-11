#include <Engine/Graphics/RenderScene.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/2D/CanvasItem.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/3D/Camera3D.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Color.hpp>

#include <algorithm>


namespace eng::gfx
{

RenderScene::RenderScene()
{
	gl::Api::getInstance()->setBlendFunction(gl::BlendFactor::SRC_ALPHA, gl::BlendFactor::ONE_MINUS_SRC_ALPHA);

	m_quad_view.setRect(0, 1, 0, 1);
	m_deferred_quad.setType(Shape2D::Type::RECTANGLE);
	m_deferred_quad.setPosition(m_deferred_quad.getSize()/2);
	m_deferred_quad.setScale(mth::Vec2(1, -1));
}


void RenderScene::addObject(Drawable& object)
{
	auto it = std::find(m_objects.begin(), m_objects.end(), &object);
	if (it != m_objects.end()) return;
	
	m_objects.push_back(&object);
}


void RenderScene::removeObject(Drawable& object)
{
	auto it = std::find(m_objects.begin(), m_objects.end(), &object);
	if (it == m_objects.end()) return;
	
	m_objects.erase(it);
}


bool RenderScene::setRenderPipeline(const std::vector<RenderPass>& new_pipeline)
{
	m_pipeline = new_pipeline;

	for (const auto& pass : m_pipeline)
		if (!pass.shader) return false;

	m_framebuffers_container.clear();
	m_framebuffers_container.reserve(m_pipeline.size());
	for (int i = 0; i < (m_pipeline.size() - 1); i++)
	{
		m_framebuffers_container.push_back(std::make_unique<RenderTarget>(
			m_pipeline[i].color_attachments.size(),
			m_pipeline[i].color_attachments.data()
		));
		m_framebuffers_container.back()->setViewport(m_pipeline[i].viewport_position.x, m_pipeline[i].viewport_position.y,
		                                             m_pipeline[i].viewport_size.x,     m_pipeline[i].viewport_size.y);
	}

	m_framebuffers.clear();
	m_framebuffers.reserve(m_framebuffers_container.size() + 1);
	for (const auto& framebuffer : m_framebuffers_container)
		m_framebuffers.push_back(framebuffer.get());
	m_framebuffers.push_back(nullptr); //for final target in .render(RenderTarget)
	
	return true;
}

std::vector<RenderScene::RenderPass>& RenderScene::getRenderPipeline()
{
	return m_pipeline;
}


void RenderScene::render(RenderTarget& target)
{
	if (m_pipeline.empty())
		return;

	m_framebuffers.back() = &target;

	if (!draw())
		return;

	// deferred render
	for (unsigned int i = 1; i < m_pipeline.size(); i++)
	{
		if (m_framebuffers[i] != &target) m_framebuffers[i]->clear(Color(0, 0, 0, 0));
		auto& pass = m_pipeline[i];

		pass.shader->use();

		// bind last textures
		for (int j = 0; j < pass.input_buffers_names.size(); j++)
		{
			gfx::gl::Api::getInstance()->setActiveTexture(j);
			m_framebuffers[i - 1]->getTexture(j)->bind();
			pass.shader->setUniform(pass.input_buffers_names[j], j);
		}

		// bind user uniforms
		if (pass.uniforms_handler) pass.uniforms_handler(pass.shader);

		// draw computed quad
		pass.shader->setUniform("uVertParams2D.uProjection", m_quad_view.getProjectionMatrix());
		pass.shader->setUniform("uVertParams2D.uView",       m_quad_view.getViewMatrix());

		m_framebuffers[i]->draw(m_deferred_quad, {pass.shader});
	}
}

} // namespace eng::gfx