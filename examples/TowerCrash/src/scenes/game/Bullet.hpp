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

#include <algorithm>

class Bullet : public eng::phy::RigidBody2D
{
protected:
	eng::gfx::Sprite2D* m_sprite = nullptr;
	eng::mth::Vec2 m_gravity;
	float m_radius;
	float m_lifetime = 5;

public:
	Bullet(float radius, eng::mth::Vec2 gravity, float lifetime = 5):
		m_radius(radius),
		m_gravity(gravity),
		m_lifetime(lifetime)
	{}

	void onBuild() override
	{
		m_sprite = addChild<eng::gfx::Sprite2D>("sprite");
	}

	void onSetup() override
	{
		auto& RM = m_context.get<eng::core::ResourceManager>();

		auto col = setCollider<eng::phy::CircleCollider2D>();
		col->setRadius(m_radius);

		auto tex = RM.load<eng::gfx::Texture>({"resources/bullet.png"}).second;
		if (tex)
		{
			tex->setSmooth(true);
			m_sprite->setTexture(tex);
			m_sprite->setScale(m_radius/tex->getSize().x*2);
		}

		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_sprite);
		m_context.get<eng::phy::PhysicsWorld>().addBody(*this);

		setDamping(0);
		setAngularDamping(0.2);
		setRestitution(0.45);
		setFriction(0.6);
	}

	void onDestroy() override
	{
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_sprite);
		m_context.get<eng::phy::PhysicsWorld>().removeBody(*this);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		m_lifetime -= delta.frame;
		if (m_lifetime <= 0)
		{
			if (auto* parent = getParent())
				parent->removeChild(this);
			return;
		}

		if (m_lifetime < 0.5)
		{
			color_t alpha = static_cast<color_t>(std::clamp(m_lifetime/0.5f, 0.0f, 1.0f)*255);
			m_sprite->setColor(eng::gfx::Color(255, 255, 255, alpha));
		}
	}

	void onFixedUpdate(double delta) override
	{
		applyForce(m_gravity*getMass());
	}
};

#endif //BULLET_CLASS_HEADER