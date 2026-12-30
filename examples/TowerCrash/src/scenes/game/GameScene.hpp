#ifndef GAME_SCENE_CLASS_HEADER
#define GAME_SCENE_CLASS_HEADER

#include <scenes/SceneLayer.hpp>
#include <scenes/game/Camera.hpp>
#include <scenes/game/Catapult.hpp>
#include <scenes/game/Bullet.hpp>
#include <scenes/game/Level.hpp>

#include <Engine/RenderWindow.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Core/ConfigManager.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Math/Vec.hpp>

class GameScene : public SceneLayer
{
protected:
	Camera* m_camera2d = nullptr;
	Catapult* m_catapult = nullptr;
	Level* m_level = nullptr;
	eng::core::Node* m_bullets = nullptr;

public:
	void onBuild() override
	{
		m_camera2d = addChild<Camera>("camera");
		m_catapult = addChild<Catapult>("catapult");
		m_bullets  = addChild<eng::core::Node>("bullets");
	}

	void onSetup() override
	{
		SceneLayer::onSetup();

		eng::mth::Vec2 v_size = m_context.get<eng::core::ConfigManager>().get<eng::mth::Vec2>("window_viewport_size");
		eng::mth::Vec2 c_size(1000*(v_size.x/v_size.y), 1000);
		m_camera2d->setSize(c_size);
		m_context.get<eng::gfx::RenderCanvas>().setActiveCamera(*m_camera2d);

		m_catapult->setPosition(eng::mth::Vec2(-500, 0));

		m_camera_signal_id = m_context.get<eng::core::SignalBus>().subscribe("on_change_config_window_viewport_size",
			[this](eng::mth::Vec2 size){
				m_camera2d->setSize(eng::mth::Vec2(1000*(size.x/size.y), 1000));
		});

		m_bullet_spawn_signal_id = m_context.get<eng::core::SignalBus>().subscribe("spawn_bullet",
			[this](eng::mth::Vec2 pos, eng::mth::Vec2 dir, float force){
				if (!force) return;
				auto bullet = m_bullets->addChild<Bullet>("bullet", m_catapult->getBulletWidth()/2, m_catapult->getGravity());
				bullet->setPosition(convertPointGlobalToLocal(m_catapult->convertPointLocalToGlobal(pos)));
				bullet->setMass(m_catapult->getBulletMass());
				bullet->applyImpulse(dir*m_catapult->getMaxImpulse()*force);
		});
	}

	void onDestroy() override
	{
		SceneLayer::onDestroy();
		m_context.get<eng::core::SignalBus>().unsubscribe(m_camera_signal_id);
		m_context.get<eng::core::SignalBus>().unsubscribe(m_bullet_spawn_signal_id);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		const auto& IS = m_context.get<eng::RenderWindow>().getInputState();

		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::L))
		{
			if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::D1))
				respawnLevel("1");
			else if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::D2))
				respawnLevel("2");
			else if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::D3))
				respawnLevel("3");
		}

		SceneLayer::onUpdate(delta);
	}

protected:
	eng::core::SubscriptionId m_camera_signal_id;
	eng::core::SubscriptionId m_bullet_spawn_signal_id;

	void respawnLevel(const std::string name)
	{
		removeChild(m_bullets);
		m_bullets = addChild<eng::core::Node>("bullets");

		removeChild(m_level);
		m_level = addChild<Level>("level", name);
		m_level->setPosition({100, 0});
	}
};

#endif //GAME_SCENE_CLASS_HEADER