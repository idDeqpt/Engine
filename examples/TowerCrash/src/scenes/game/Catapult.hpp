#ifndef CATAPULT_CLASS_HEADER
#define CATAPULT_CLASS_HEADER

#include <Engine/Core/Node2D.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Graphics/2D/Sprite2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/RenderWindow.hpp>

#include <cmath>

class Catapult : public eng::core::Node2D
{
protected:
	eng::gfx::Sprite2D* m_sprite = nullptr;
	eng::gfx::Sprite2D* m_active_bullet = nullptr;

	float m_height = 100;
	eng::mth::Vec2 m_start_position = eng::mth::Vec2(0, -m_height*0.75);
	float m_max_shift = m_height;
	bool m_trace_mouse = false;
	float m_bullet_width = 30;

public:
	void onBuild() override
	{
		m_sprite = addChild<eng::gfx::Sprite2D>("sprite");
		m_active_bullet = addChild<eng::gfx::Sprite2D>("active_bullet");
	}

	void onSetup() override
	{
		auto& RM = m_context.get<eng::core::ResourceManager>();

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

		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_sprite);
		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_active_bullet);
	}

	void onDestroy() override
	{
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_sprite);
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_active_bullet);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		auto EM = m_context.get<eng::sys::EventManager>();
		auto mouse = EM.getMouse();

		if (mouse.isJustPressed(eng::sys::Mouse::Button::LEFT))
			m_trace_mouse = true;

		if (mouse.isJustReleased(eng::sys::Mouse::Button::LEFT))
		{
			m_trace_mouse = false;
			spawnBullet();
		}

		if (m_trace_mouse && mouse.moved())
			traceMouse(mouse.getPosition());
	}

	float getBulletWidth() {return m_bullet_width;}

protected:
	void spawnBullet()
	{
		eng::mth::Vec2 position = m_active_bullet->getPosition();
		eng::mth::Vec2 shift = m_start_position - position;
		eng::mth::Vec2 direction = eng::mth::norm(shift);
		float force = eng::mth::len(shift)/m_max_shift;

		m_context.get<eng::core::SignalBus>().emit("spawn_bullet", position, direction, force);
		m_active_bullet->setPosition(m_start_position);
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
};

#endif //CATAPULT_CLASS_HEADER