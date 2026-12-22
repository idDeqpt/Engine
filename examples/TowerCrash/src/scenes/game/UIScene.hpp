#ifndef UI_SCENE_CLASS_HEADER
#define UI_SCENE_CLASS_HEADER

#include <scenes/SceneLayer.hpp>

#include <Engine/Core/ConfigManager.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/2D/Text2D.hpp>
#include <Engine/Graphics/Font.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Math/Vec.hpp>

class UIScene : public SceneLayer
{
protected:
	eng::gfx::Camera2D* m_camera2d = nullptr;
	eng::gfx::Text2D* m_frametime_text = nullptr;
	eng::gfx::Text2D* m_level_text = nullptr;

public:
	void onBuild() override
	{
		m_camera2d = addChild<eng::gfx::Camera2D>("camera");
		m_frametime_text = addChild<eng::gfx::Text2D>("text_frametime");
		m_level_text = addChild<eng::gfx::Text2D>("level");
	}

	void onSetup() override
	{
		SceneLayer::onSetup();

		eng::mth::Vec2 v_size = m_context.get<eng::core::ConfigManager>().get<eng::mth::Vec2>("window_viewport_size");
		m_camera2d->setRect(0, v_size.x, 0, v_size.y);
		m_context.get<eng::gfx::RenderCanvas>().setActiveCamera(*m_camera2d);

		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_frametime_text);
		m_frametime_text->setFont(*m_font);
		m_frametime_text->setCharacterSize(24);
		m_frametime_text->setPosition(eng::mth::Vec2(10, 0));

		m_context.get<eng::gfx::RenderCanvas>().addObject(*m_level_text);
		m_level_text->setFont(*m_font);
		m_level_text->setCharacterSize(16);
		m_level_text->setPosition(eng::mth::Vec2(10, 30));

		m_camera_signal_id = m_context.get<eng::core::SignalBus>().subscribe("on_change_config_window_viewport_size",
			[this](eng::mth::Vec2 size){
				m_camera2d->setRect(0, size.x, 0, size.y);
		});

		m_level_loaded_signal_id = m_context.get<eng::core::SignalBus>().subscribe("level_loaded",
			[this](std::string name){
				m_level_text->setString("Level: " + name);
		});
	}

	void onDestroy() override
	{
		SceneLayer::onDestroy();
		m_context.get<eng::core::SignalBus>().unsubscribe(m_camera_signal_id);
		m_context.get<eng::core::SignalBus>().unsubscribe(m_level_loaded_signal_id);
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_frametime_text);
		m_context.get<eng::gfx::RenderCanvas>().removeObject(*m_level_text);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		auto t_ft = static_cast<eng::gfx::Text2D*>(getChildByName("text_frametime"));
		if (t_ft) t_ft->setString(std::to_string(delta.cpu));

		SceneLayer::onUpdate(delta);
	}

	void setFont(eng::gfx::Font& font)
	{
		m_font = &font;
	}

protected:
	eng::gfx::Font* m_font = nullptr;
	eng::core::SubscriptionId m_camera_signal_id;
	eng::core::SubscriptionId m_level_loaded_signal_id;
};

#endif //UI_SCENE_CLASS_HEADER