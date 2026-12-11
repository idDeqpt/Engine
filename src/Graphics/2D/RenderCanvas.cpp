#include <Engine/Graphics/2D/RenderCanvas.hpp>

#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/Capability.hpp>
#include <Engine/Graphics/2D/CanvasItem.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Color.hpp>

#include <algorithm>
#include <vector>


namespace eng::gfx
{

RenderCanvas::RenderCanvas():
	RenderScene(),
	m_active_camera(&m_default_camera)
{}


bool RenderCanvas::addObject(Drawable& object)
{
	return RenderScene::addObject<CanvasItem>(m_objects, &object);
}

bool RenderCanvas::removeObject(Drawable& object)
{
	return RenderScene::removeObject<CanvasItem>(m_objects, &object);
}


void RenderCanvas::setActiveCamera(Camera2D& camera)
{
	m_active_camera = &camera;
}

Camera2D& RenderCanvas::getActiveCamera()
{
	return *m_active_camera;
}


bool RenderCanvas::draw()
{
	if (m_objects.empty())
		return false;

	gl::Capability cap;
	cap.blend = gl::Capability::Mode::ENABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->setDepthFunction(gl::DepthFunction::ALWAYS);
	gl::Api::getInstance()->setBlendFunction(gl::BlendFactor::SRC_ALPHA, gl::BlendFactor::ONE_MINUS_SRC_ALPHA);

	//render scene
	auto& first_pass = m_pipeline.front();

	first_pass.shader->use();
	if (first_pass.uniforms_handler) first_pass.uniforms_handler(first_pass.shader);
	
	Camera2D& active_camera = *m_active_camera;
	first_pass.shader->setUniform("uVertParams2D.uProjection", active_camera.getProjectionMatrix());
	first_pass.shader->setUniform("uVertParams2D.uView",       active_camera.getViewMatrix());

	if (m_framebuffers.size() > 1) m_framebuffers[0]->clear(Color(0, 0, 0, 0));

	std::vector<CanvasItem*> opaque, transparent;
	opaque.reserve(m_objects.size());
	transparent.reserve(m_objects.size());

	//check transparency
	for (auto* obj : m_objects)
		if (obj && obj->isVisible())
		{
			Texture* texture = obj->getTexture();
			if (texture && texture->isTransparent())
				transparent.push_back(obj);
			else
				opaque.push_back(obj);
		}
	std::sort(transparent.begin(), transparent.end(), [](CanvasItem* a, CanvasItem* b){
		return a->getLayer() < b->getLayer();
	});

	//draw transparent
	cap.blend = gl::Capability::Mode::DISABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->useDepthMask(true);
	for (CanvasItem* obj : opaque)
		m_framebuffers.front()->draw(*obj, {first_pass.shader});

	//draw opaque
	cap.blend = gl::Capability::Mode::ENABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->useDepthMask(false);
	gl::Api::getInstance()->setBlendFunction(gl::BlendFactor::SRC_ALPHA, gl::BlendFactor::ONE_MINUS_SRC_ALPHA);

	for (CanvasItem* obj : transparent)
		m_framebuffers.front()->draw(*obj, {first_pass.shader});

	// deferred render
	cap.blend = gl::Capability::Mode::DISABLED;
	gl::Api::getInstance()->setCapability(cap);
	gl::Api::getInstance()->useDepthMask(false);

	return true;
}

} // namespace eng::gfx
