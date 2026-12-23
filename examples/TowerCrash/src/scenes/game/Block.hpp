#ifndef BLOCK_CLASS_HEADER
#define BLOCK_CLASS_HEADER

#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/PhysicsWorld.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Core/Logger.hpp>
#include <Engine/Math/Vec.hpp>

#include <algorithm>
#include <cmath>

class Block : public eng::phy::RigidBody2D
{
protected:
	eng::gfx::Shape2D* m_shape = nullptr;
	eng::gfx::Color m_base_color;
	float m_max_hp = 100;
	float m_hp = 100;
	bool m_is_target = false;

public:
	Block(float hp, eng::gfx::Color color, bool is_target = false):
		m_base_color(color),
		m_max_hp(hp),
		m_hp(hp),
		m_is_target(is_target)
	{}

	void onBuild() override
	{
		m_shape = addChild<eng::gfx::Shape2D>("shape");
	}

	void onSetup() override
	{
		m_shape->setColor(m_base_color);
		m_context.get<eng::phy::PhysicsWorld>().addBody(*this);
		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_shape);
	}

	void onDestroy() override
	{
		m_context.get<eng::phy::PhysicsWorld>().removeBody(*this);
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_shape);
	}

	void onFixedUpdate(double delta) override
	{
		applyForce(eng::mth::Vec2(0, 200)*getMass());
	}

	bool isTarget() const {return m_is_target;}
	eng::gfx::Shape2D* getShape() {return m_shape;}

	void onCollisionEnter(const eng::phy::CollisionData& data) override
	{
		handleImpact(data);
	}

	void onCollisionStay(const eng::phy::CollisionData& data) override
	{
		handleImpact(data);
	}

protected:
	void handleImpact(const eng::phy::CollisionData& data)
	{
		if (isDestroyed() || m_max_hp <= 0) return;

		float impact = 0;
		for (unsigned int i = 0; i < data.contacts_count; i++)
			impact += std::abs(data.contacts[i].normal_impulse);

		constexpr float DAMAGE_THRESHOLD = 1000;
		constexpr float DAMAGE_SCALE     = 0.08;

		if (impact <= DAMAGE_THRESHOLD) return;

		float damage = (impact - DAMAGE_THRESHOLD)*DAMAGE_SCALE;
		m_hp -= damage;

		if (m_hp <= 0)
		{
			if (m_is_target)
				m_context.get<eng::core::SignalBus>().emit("target_destroyed");

			if (auto* parent = getParent())
				parent->removeChild(this);
		}
		else
		{
			float ratio = 0.35 + 0.65*(m_hp/m_max_hp);
			m_shape->setColor(eng::gfx::Color(
				static_cast<color_t>(m_base_color.r*ratio),
				static_cast<color_t>(m_base_color.g*ratio),
				static_cast<color_t>(m_base_color.b*ratio)
			));
		}
	}
};

#endif //BLOCK_CLASS_HEADER
