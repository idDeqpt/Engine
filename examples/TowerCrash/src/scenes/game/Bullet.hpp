#ifndef BULLET_CLASS_HEADER
#define BULLET_CLASS_HEADER

#include <Engine/Physics/2D/RigidBody2D.hpp>

#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/PhysicsWorld.hpp>
#include <Engine/Graphics/2D/Sprite2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Math/Vec.hpp>

class Bullet : public eng::phy::RigidBody2D
{
protected:
	eng::gfx::Sprite2D* m_sprite = nullptr;

public:
	void onBuild() override
	{
		m_sprite = addChild<eng::gfx::Sprite2D>("sprite");
	}

	void onSetup() override
	{
		const float width = 50;

		auto& RM = m_context.get<eng::core::ResourceManager>();

		auto col = setCollider<eng::phy::CircleCollider2D>();
		col->setRadius(width/2);

		auto tex = RM.load<eng::gfx::Texture>({"resources/bullet.png"}).second;
		if (tex)
		{
			tex->setSmooth(true);
			m_sprite->setTexture(tex);
			m_sprite->setScale(width/tex->getSize().x);
		}

		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_sprite);
		m_context.get<eng::phy::PhysicsWorld>().addBody(*this);

		setDamping(0);
		setAngularDamping(0.2);
		setRestitution(0.5);
	}

	void onDestroy() override
	{
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_sprite);
		m_context.get<eng::phy::PhysicsWorld>().removeBody(*this);
	}

	void onFixedUpdate(double delta) override
	{
		applyForce(eng::mth::Vec2(0, 200)*getMass());
	}
};

#endif //BULLET_CLASS_HEADER