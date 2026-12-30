#ifndef CAMERA_CLASS_HEADER
#define CAMERA_CLASS_HEADER

#include <Engine/RenderWindow.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Math/Vec.hpp>

class Camera : public eng::gfx::Camera2D
{
public:
	void onUpdate(const eng::core::Delta& delta) override
	{
		return;
		
		const auto& IS = m_context.get<eng::RenderWindow>().getInputState();

		eng::mth::Vec2 vel;
		constexpr float speed = 500;

		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::UP))
			vel.y -= speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::DOWN))
			vel.y += speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::LEFT))
			vel.x -= speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::RIGHT))
			vel.x += speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::Q))
			scale(1.1);
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::E))
			scale(0.9);

		if (vel.x || vel.y)
			move(eng::mth::norm(vel, speed)*getScale().x*delta.frame);
	}
};

#endif //CAMERA_CLASS_HEADER