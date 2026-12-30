#ifndef CATAPULT_CLASS_HEADER
#define CATAPULT_CLASS_HEADER

#include <Engine/RenderWindow.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Core/Node2D.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Graphics/2D/Sprite2D.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/RenderWindow.hpp>

#include <vector>
#include <cmath>

class Catapult : public eng::core::Node2D
{
protected:
	eng::gfx::Sprite2D* m_sprite = nullptr;
	eng::gfx::Sprite2D* m_active_bullet = nullptr;
	std::vector<eng::gfx::Shape2D*> m_trajectory_dots;

	float m_height = 100;
	float m_bullet_width = 30;
	eng::mth::Vec2 m_start_position = eng::mth::Vec2(0, -m_height*0.75);
	float m_max_shift = m_height - m_bullet_width;
	bool m_trace_mouse = false;

	float m_bullet_mass = 10;
	float m_max_impulse = 7000;
	eng::mth::Vec2 m_gravity = eng::mth::Vec2(0, 200);

	static constexpr size_t DOTS_COUNT = 25;
	static constexpr float TIME_STEP = 0.06;

public:
	void onBuild() override
	{
		m_sprite = addChild<eng::gfx::Sprite2D>("sprite");
		m_active_bullet = addChild<eng::gfx::Sprite2D>("active_bullet");

		m_trajectory_dots.reserve(DOTS_COUNT);
		for (size_t i = 0; i < DOTS_COUNT; i++)
		{
			auto dot = addChild<eng::gfx::Shape2D>("traj_dot");
			m_trajectory_dots.push_back(dot);
		}
	}

	void onSetup() override
	{
		auto& RM = m_context.get<eng::core::ResourceManager>();
		auto& RC = m_context.get<eng::gfx::RenderCanvas>();

		auto tex = RM.load<eng::gfx::Texture>({"resources/catapult.png"}).second;
		if (tex)
		{
			tex->setSmooth(false);
			m_sprite->setTexture(tex);
			m_sprite->setScale(m_height/tex->getSize().y);
		}
		m_sprite->move({0, -m_height/2});
		m_sprite->setLayer(0);

		tex = RM.load<eng::gfx::Texture>({"resources/bullet.png"}).second;
		if (tex)
		{
			tex->setSmooth(true);
			m_active_bullet->setTexture(tex);
			m_active_bullet->setScale(m_bullet_width/tex->getSize().x);
		}
		m_active_bullet->setPosition(m_start_position);
		m_active_bullet->setLayer(1);

		RC.addObject(*m_sprite);
		RC.addObject(*m_active_bullet);

		for (unsigned int i = 0; i < DOTS_COUNT; i++)
		{
			auto* dot = m_trajectory_dots[i];
			float progress = static_cast<float>(i)/DOTS_COUNT;
			float radius = 5*(1 - progress*0.6);

			dot->setType(eng::gfx::Shape2D::Type::CIRCLE);
			dot->setSize(eng::mth::Vec2(radius*2));
			dot->setLayer(0);
			dot->setColor(eng::gfx::Color(255, 255, 255, 0));

			RC.addObject(*dot);
		}
	}

	void onDestroy() override
	{
		auto& canvas = m_context.get<eng::gfx::RenderCanvas>();
		canvas.removeObject(*m_sprite);
		canvas.removeObject(*m_active_bullet);

		for (auto* dot : m_trajectory_dots)
			canvas.removeObject(*dot);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		const auto& IS = m_context.get<eng::RenderWindow>().getInputState();
		const auto& mouse = IS.getMouse();

		if (mouse.isJustPressed(eng::sys::Mouse::Button::LEFT))
		{
			m_trace_mouse = true;
			traceMouse(mouse.getPosition());
			updateTrajectory();
		}

		if (mouse.isJustReleased(eng::sys::Mouse::Button::LEFT))
		{
			m_trace_mouse = false;

			eng::mth::Vec2 shift = m_start_position - m_active_bullet->getPosition();
			float force = eng::mth::len(shift)/m_max_shift;
			if (force > 0.3)
				spawnBullet();

			m_active_bullet->setPosition(m_start_position);
			hideTrajectory();
		}

		if (m_trace_mouse && mouse.moved())
		{
			traceMouse(mouse.getPosition());

			eng::mth::Vec2 shift = m_start_position - m_active_bullet->getPosition();
			float force = eng::mth::len(shift)/m_max_shift;
			if (force > 0.3)
				updateTrajectory();
			else
				hideTrajectory();
		}
	}

	float getBulletWidth() const {return m_bullet_width;}
	float getBulletMass()  const {return m_bullet_mass;}
	float getMaxImpulse()  const {return m_max_impulse;}
	eng::mth::Vec2 getGravity() const {return m_gravity;}

protected:
	void spawnBullet()
	{
		eng::mth::Vec2 position = m_active_bullet->getPosition();
		eng::mth::Vec2 shift = m_start_position - position;
		eng::mth::Vec2 direction = eng::mth::norm(shift);
		float force = eng::mth::len(shift)/m_max_shift;

		m_context.get<eng::core::SignalBus>().emit("spawn_bullet", position, direction, force);
	}

	void traceMouse(eng::mth::Vec2 mouse_pos)
	{
		eng::mth::Vec2 global = m_context.get<eng::gfx::RenderCanvas>().getActiveCamera().convertTargetPoint(
			mouse_pos,
			m_context.get<eng::RenderWindow>()
		);
		eng::mth::Vec2 local = convertPointGlobalToLocal(global);
		eng::mth::Vec2 shift = local - m_start_position;

		if (eng::mth::len(shift) > m_max_shift)
			shift = eng::mth::norm(shift, m_max_shift);

		m_active_bullet->setPosition(m_start_position + shift);
	}

	void updateTrajectory()
	{
		eng::mth::Vec2 start_pos = m_active_bullet->getPosition();
		eng::mth::Vec2 shift = m_start_position - start_pos;
		float shift_len = eng::mth::len(shift);

		if (shift_len < 1)
		{
			hideTrajectory();
			return;
		}

		eng::mth::Vec2 direction = eng::mth::norm(shift);
		float force = shift_len / m_max_shift;

		eng::mth::Vec2 v0 = direction*(m_max_impulse*force/m_bullet_mass);

		for (unsigned int i = 0; i < DOTS_COUNT; i++)
		{
			float t = static_cast<float>(i + 1)*TIME_STEP;
			
			eng::mth::Vec2 pos = start_pos + v0*t + m_gravity*(0.5*t*t);

			auto* dot = m_trajectory_dots[i];
			dot->setPosition(pos);

			float alpha_ratio = 1 - (static_cast<float>(i)/DOTS_COUNT);
			color_t alpha = static_cast<color_t>(alpha_ratio * 220);
			dot->setColor(eng::gfx::Color(255, 255, 255, alpha));
		}
	}

	void hideTrajectory()
	{
		for (auto* dot : m_trajectory_dots)
			dot->setColor(eng::gfx::Color(255, 255, 255, 0));
	}
};

#endif //CATAPULT_CLASS_HEADER
