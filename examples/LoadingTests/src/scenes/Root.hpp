#ifndef ROOT_CLASS_HEADER
#define ROOT_CLASS_HEADER

#include <scenes/game/UIScene.hpp>
#include <scenes/game/GraphicsScene.hpp>
#include <scenes/game/PhysicsScene.hpp>
#include <scenes/SceneLayer.hpp>

#include <Engine/RenderWindow.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Core/Node.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/Font.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Math/Vec.hpp>

#include <string>

class Root : public eng::core::Node
{
protected:
	eng::gfx::Camera2D* m_camera2d = nullptr;
	UIScene* m_ui_scene = nullptr;
	SceneLayer* m_game_scene = nullptr;

public:
	void onBuild() override
	{
		m_camera2d   = addChild<eng::gfx::Camera2D>("main_camera");
		m_ui_scene   = addChild<UIScene>("ui_scene");
	}

	void onSetup() override
	{
		eng::gfx::Font* font = m_context.get<eng::core::ResourceManager>().load<eng::gfx::Font>({"resources/GameFont.ttf"}).second;

		eng::mth::Vec2 v_size = m_context.get<eng::core::ConfigManager>().get<eng::mth::Vec2>("window_viewport_size");
		m_camera2d->setSize(v_size);
		m_context.get<eng::gfx::RenderCanvas>().setActiveCamera(*m_camera2d);

		m_ui_scene->setLayer(100);
		m_ui_scene->setFont(*font);
		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_ui_scene);

		m_viewport_signal_id = m_context.get<eng::core::SignalBus>().subscribe("on_change_config_window_viewport_size",
			[this](eng::mth::Vec2 size) {
				m_camera2d->setSize(size);
		});
	}

	void onDestroy() override
	{
		m_context.get<eng::core::SignalBus>().unsubscribe(m_viewport_signal_id);
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_ui_scene);
		if (m_game_scene) m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_game_scene);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		const auto& IS = m_context.get<eng::RenderWindow>().getInputState();

		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::S))
		{
			if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::G))
			{
				if (m_game_scene) m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_game_scene);
				removeChild(m_game_scene);
				m_game_scene = addChild<GraphicsScene>("graphics_scene");
				m_game_scene->setLayer(10);
				m_context.get<eng::gfx::RenderCanvas>().addObject(*m_game_scene);
			}
			else if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::S))
			{
				if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::F))
				{
					if (m_game_scene) m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_game_scene);
					removeChild(m_game_scene);
					m_game_scene = addChild<PhysicsScene>("physics_scene");
					m_game_scene->setLayer(10);
					m_context.get<eng::gfx::RenderCanvas>().addObject(*m_game_scene);
				}
			}
			else if (IS.getKeyboard().isJustPressed(eng::sys::Keyboard::Key::C))
			{
				if (m_game_scene) m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_game_scene);
				removeChild(m_game_scene);
				m_game_scene = nullptr;
			}
		}
	}

protected:
	eng::core::SubscriptionId m_viewport_signal_id;
};

#endif //ROOT_CLASS_HEADER