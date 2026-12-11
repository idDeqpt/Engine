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


namespace eng::gfx
{

RenderWorld::RenderWorld():
	RenderScene(),
	m_active_camera(&m_default_camera)
{}


bool RenderWorld::addObject(Drawable& object)
{
	return RenderScene::addObject<Mesh>(m_objects, &object);
}

bool RenderWorld::removeObject(Drawable& object)
{
	return RenderScene::removeObject<Mesh>(m_objects, &object);
}


void RenderWorld::setActiveCamera(Camera3D& camera)
{
	m_active_camera = &camera;
}

gfx::Camera3D& RenderWorld::getActiveCamera()
{
	return *m_active_camera;
}


bool RenderWorld::draw()
{
	if (m_objects.empty())
		return false;
	
	gl::Capability cap;
	cap.depth_test = gl::Capability::Mode::ENABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->setDepthFunction(gl::DepthFunction::LESS);

	//render scene
	auto& first_pass = m_pipeline.front();
	
	first_pass.shader->use();
	if (first_pass.uniforms_handler) first_pass.uniforms_handler(first_pass.shader);

	Camera3D& active_camera = *m_active_camera;
	first_pass.shader->setUniform("uVertParams3D.uProjection", active_camera.getProjectionMatrix());
	first_pass.shader->setUniform("uVertParams3D.uView",       active_camera.getViewMatrix());

	if (m_framebuffers.size() > 1) m_framebuffers[0]->clear(Color(0, 0, 0, 0));

	for (auto* obj : m_objects)
		if (obj && obj->isVisible())
		{
			auto material = obj->getMaterial();
			material.bind(*first_pass.shader);
			m_framebuffers[0]->draw(*obj, {first_pass.shader});
		}
	
	return true;
}

} // namespace eng::gfx
