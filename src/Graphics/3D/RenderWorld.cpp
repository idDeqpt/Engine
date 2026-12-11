#include <Engine/Graphics/3D/RenderWorld.hpp>

#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/Capability.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/3D/Camera3D.hpp>
#include <Engine/Graphics/3D/Mesh.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Graphics/Material.hpp>

#include <algorithm>


namespace eng::gfx
{

RenderWorld::RenderWorld():
	RenderScene(),
	m_active_camera(&m_default_camera)
{}


void RenderWorld::setActiveCamera(Camera3D& camera)
{
	m_active_camera = &camera;
}

gfx::Camera3D& RenderWorld::getActiveCamera()
{
	return *m_active_camera;
}


void RenderWorld::draw(RenderTarget& target)
{
	if (m_objects.empty() || m_pipeline.empty())
		return;
	
	gl::Capability cap;
	cap.depth_test = gl::Capability::Mode::ENABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->setDepthFunction(gl::DepthFunction::LESS);

	m_framebuffers.back() = &target;

	//render scene
	auto& first_pass = m_pipeline.front();
	
	first_pass.shader->use();
	if (first_pass.uniforms_handler) first_pass.uniforms_handler(first_pass.shader);

	Camera3D& active_camera = *m_active_camera;
	first_pass.shader->setUniform("uVertParams3D.uProjection", active_camera.getProjectionMatrix());
	first_pass.shader->setUniform("uVertParams3D.uView",       active_camera.getViewMatrix());

	if (m_framebuffers.size() > 1) m_framebuffers[0]->clear(Color(0, 0, 0, 0));

	for (Drawable* obj : m_objects)
		if (obj && obj->isVisible())
		{
			auto& mesh = *(static_cast<Mesh*>(obj));
			auto material = mesh.getMaterial();
			material.bind(*first_pass.shader);
			m_framebuffers[0]->draw(mesh, {first_pass.shader});
		}

	// deferred render
	for (unsigned int i = 1; i < m_pipeline.size(); i++)
	{
		if (m_framebuffers[i] != &target) m_framebuffers[i]->clear(Color(0, 0, 0, 0));
		auto& pass = m_pipeline[i];

		pass.shader->use();

		// bind past data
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