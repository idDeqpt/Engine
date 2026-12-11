#ifndef RENDER_SCENE_CLASS_HEADER
#define RENDER_SCENE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/Color.hpp>

#include <functional>
#include <algorithm>
#include <vector>
#include <memory>

namespace eng::gfx
{
	class Drawable;
	class Shader;
	class RenderTarget;

	class ENGINE_EXPORT RenderScene
	{
	public:
		struct RenderPass
		{
			Shader* shader;
			std::vector<gl::PixelFormat> color_attachments;
			std::vector<std::string>     input_buffers_names;
			std::function<void(Shader*)> uniforms_handler;
			mth::Vec2 viewport_position;
			mth::Vec2 viewport_size;
		};

		RenderScene();
		virtual ~RenderScene() = default;

		virtual bool addObject(Drawable& object) = 0;
		virtual bool removeObject(Drawable& object) = 0;

		bool setRenderPipeline(const std::vector<RenderPass>& new_pipeline);
		std::vector<RenderPass>& getRenderPipeline();

		virtual bool draw() = 0;

		void render(RenderTarget& target);

	protected:
		std::vector<RenderPass>    m_pipeline;
		std::vector<std::unique_ptr<RenderTarget>> m_framebuffers_container;
		std::vector<RenderTarget*> m_framebuffers;
		Camera2D m_quad_view;
		Shape2D m_deferred_quad;

		template <class T> bool addObject(std::vector<T*>& buffer, Drawable* object);
		template <class T> bool removeObject(std::vector<T*>& buffer, Drawable* object);
	};

		template <class T>
		bool RenderScene::addObject(std::vector<T*>& buffer, Drawable* object)
		{
			auto* obj = dynamic_cast<T*>(object);
			if (!obj) return false;

			auto it = std::find(buffer.begin(), buffer.end(), obj);
			if (it != buffer.end()) return true;
			
			buffer.push_back(obj);
			return true;
		}
		
		template <class T>
		bool RenderScene::removeObject(std::vector<T*>& buffer, Drawable* object)
		{
			auto* obj = dynamic_cast<T*>(object);
			if (!obj) return false;

			auto it = std::find(buffer.begin(), buffer.end(), obj);
			if (it == buffer.end()) return true;
			
			buffer.erase(it);
			return true;
		}
}

#endif //RENDER_MANAGER_STATIC_CLASS_HEADER
