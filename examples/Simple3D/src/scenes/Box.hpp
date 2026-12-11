#ifndef BOX_CLASS_HEADER
#define BOX_CLASS_HEADER

#include <Engine/Graphics/3D/GeometricMesh.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>
#include <Engine/Graphics/Material.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Core/ResourceManager.hpp>

class Box : public eng::gfx::GeometricMesh
{
public:
	Box(eng::gfx::GeometricMesh::Type t) : eng::gfx::GeometricMesh(t) {}

	void onSetup() override
	{
		auto& RM = m_context.get<eng::core::ResourceManager>();

		m_material.albedo = RM.load<eng::gfx::Texture>({"resources/bricks/redbricks2b-albedo.png"}).second;
		m_material.normal = RM.load<eng::gfx::Texture>({"resources/bricks/redbricks2b-normal.png"}).second;
		//m_material.normal->setSmooth(true);
		m_material.normal->generateMipmaps();
		
		setMaterial(m_material);
	}

protected:
	eng::gfx::Material m_material;
};

#endif //BOX_CLASS_HEADER