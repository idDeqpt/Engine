#ifndef CAMERA_CLASS_HEADER
#define CAMERA_CLASS_HEADER

#include <Engine/RenderWindow.hpp>
#include <Engine/System/Window.hpp>
#include <Engine/System/InputState.hpp>
#include <Engine/Graphics/3D/Camera3D.hpp>
#include <Engine/Math/Quaternion.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Core/Context.hpp>
#include <Engine/Core/Delta.hpp>

class Camera : public eng::gfx::Camera3D
{
public:
	void onSetup() override
	{
		setPerspective(3.14*0.25, float(900)/600, 0.8, 100);
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		auto& window = m_context.get<eng::RenderWindow>();
		const auto& IS = window.getInputState();

		eng::mth::Vec3 vel;
		constexpr float speed = 10;
		
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::W))
			vel.z -= speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::S))
			vel.z += speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::A))
			vel.x -= speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::D))
			vel.x += speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::LEFT_CONTROL))
			vel.y -= speed;
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::SPACE))
			vel.y += speed;
		
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::L))
			window.setCursorMode(eng::sys::Window::CursorMode::DISABLE);
		if (IS.getKeyboard().isPressed(eng::sys::Keyboard::Key::K))
			window.setCursorMode(eng::sys::Window::CursorMode::NORMAL);

		if (IS.getMouse().moved())
			m_rot_angles = m_rot_angles + IS.getMouse().getDelta()*delta.frame;

		this->setRotation(eng::mth::Quaternion(eng::mth::Vec3(0, 1, 0), 0));
		this->rotate(eng::mth::Quaternion(eng::mth::Vec3(0, 1, 0), -m_rot_angles.x));
		this->rotate(eng::mth::Quaternion(eng::mth::Vec3(1, 0, 0), -m_rot_angles.y));

		if (vel.x || vel.y || vel.z)
			this->relativeMove(vel*delta.frame);
	}

protected:
	eng::mth::Vec2 m_rot_angles;
};

#endif //CAMERA_CLASS_HEADER