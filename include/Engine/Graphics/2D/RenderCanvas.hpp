#ifndef RENDER_CANVAS_CLASS_HEADER
#define RENDER_CANVAS_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/RenderScene.hpp>

#include <vector>

namespace eng::gfx
{
	class CanvasItem;

	class ENGINE_EXPORT RenderCanvas : public RenderScene
	{
	public:
		RenderCanvas();
		~RenderCanvas() = default;

		bool addObject(Drawable& object) override;
		bool removeObject(Drawable& object) override;

		void setActiveCamera(Camera2D& camera);
		Camera2D& getActiveCamera();

		bool draw() override;

	protected:
		std::vector<CanvasItem*> m_objects;
		Camera2D* m_active_camera;
		Camera2D m_default_camera;
	};
}

#endif //RENDER_CANVAS_CLASS_HEADER
