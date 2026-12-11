#ifndef RENDER_WORLD_CLASS_HEADER
#define RENDER_WORLD_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/3D/Camera3D.hpp>
#include <Engine/Graphics/RenderScene.hpp>

#include <vector>

namespace eng::gfx
{
	class Mesh;

	class ENGINE_EXPORT RenderWorld : public RenderScene
	{
	public:
		RenderWorld();
		~RenderWorld() = default;

		bool addObject(Drawable& object) override;
		bool removeObject(Drawable& object) override;

		void setActiveCamera(Camera3D& camera);
		Camera3D& getActiveCamera();

		bool draw() override;

	protected:
		std::vector<Mesh*> m_objects;
		Camera3D* m_active_camera;
		Camera3D m_default_camera;
	};
}

#endif //RENDER_WORLD_CLASS_HEADER
