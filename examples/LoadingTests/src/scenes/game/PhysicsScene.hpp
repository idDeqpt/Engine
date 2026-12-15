#ifndef PHYSICS_SCENE_CLASS_HEADER
#define PHYSICS_SCENE_CLASS_HEADER

#include <scenes/SceneLayer.hpp>

#include <Engine/Physics/PhysicsWorld.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/Camera2D.hpp>
#include <Engine/Graphics/Color.hpp>

#include <Engine/Core/ConfigManager.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Math/Vec.hpp>

#include <vector>

class PhysicsScene : public SceneLayer
{
protected:
	struct BallEntity
	{
		eng::phy::RigidBody2D* body = nullptr;
		eng::gfx::Shape2D*     shape = nullptr;
	};

	struct WallEntity
	{
		eng::phy::StaticBody2D* body = nullptr;
		eng::gfx::Shape2D*      shape = nullptr;
	};

	eng::gfx::Camera2D* m_camera2d = nullptr;
	std::vector<BallEntity> m_balls;
	std::vector<WallEntity> m_walls;
	eng::core::SubscriptionId m_camera_signal_id;

	void createWall(eng::mth::Vec2 pos, eng::mth::Vec2 size)
	{
		auto* wall = addChild<eng::phy::StaticBody2D>("wall");
		wall->setPosition(pos);
		wall->setRestitution(0.3);

		auto* collider = wall->setCollider<eng::phy::RectangleCollider2D>();
		collider->setSize(size);

		auto* shape = wall->addChild<eng::gfx::Shape2D>("wall_shape");
		shape->setType(eng::gfx::Shape2D::Type::RECTANGLE);
		shape->setSize(size);
		shape->setColor(eng::gfx::Color(180, 180, 190));

		m_walls.push_back({wall, shape});
	}

public:
	void onBuild() override
	{
		m_camera2d = addChild<eng::gfx::Camera2D>("camera");

		const float tank_half_width = 750;
		const float tank_bottom_y   = 430;
		const float wall_thickness  = 40;
		const float wall_height     = 900;

		createWall({0, tank_bottom_y}, {tank_half_width*2 + wall_thickness, wall_thickness});
		createWall({-tank_half_width, tank_bottom_y - wall_height*0.5f}, {wall_thickness, wall_height});
		createWall({ tank_half_width, tank_bottom_y - wall_height*0.5f}, {wall_thickness, wall_height});

		const int left   = -650;
		const int right  =  650;
		const int top    = -450;
		const int bottom =  200;
		const unsigned int count = 80;
		const float radius = 10;

		m_balls.reserve(count*count);
		for (unsigned int i = 0; i < count; i++)
		{
			for (unsigned int j = 0; j < count; j++)
			{
				eng::mth::Vec2 pos(
					left + (right - left + j%2)*(static_cast<float>(i)/count),
					top  + (bottom - top)*(static_cast<float>(j)/count)
				);

				auto* body = addChild<eng::phy::RigidBody2D>("ball");
				body->setPosition(pos);
				body->setMass(0.1);
				body->setRestitution(0.5);

				auto* collider = body->setCollider<eng::phy::CircleCollider2D>();
				collider->setRadius(radius);

				auto* shape = body->addChild<eng::gfx::Shape2D>("ball_shape");
				shape->setType(eng::gfx::Shape2D::Type::CIRCLE);
				shape->setAccuracy(16);
				shape->setSize({radius*2, radius*2});
				shape->setColor(eng::gfx::Color(
					static_cast<unsigned char>(100 + (i*155)/count),
					static_cast<unsigned char>(120 + (j*135)/count),
					220
				));

				m_balls.push_back({body, shape});
			}
		}
	}

	void onSetup() override
	{
		SceneLayer::onSetup();

		eng::mth::Vec2 v_size = m_context.get<eng::core::ConfigManager>().get<eng::mth::Vec2>("window_viewport_size");
		eng::mth::Vec2 c_size(1000*(v_size.x/v_size.y), 1000);
		m_camera2d->setSize(c_size);
		m_context.get<eng::gfx::RenderCanvas>().setActiveCamera(*m_camera2d);

		m_camera_signal_id = m_context.get<eng::core::SignalBus>().subscribe("on_change_config_window_viewport_size",
			[this](eng::mth::Vec2 size){
				m_camera2d->setSize(eng::mth::Vec2(1000*(size.x/size.y), 1000));
		});

		auto& physics = m_context.get<eng::phy::PhysicsWorld>();
		auto& canvas  = m_context.get<eng::gfx::RenderCanvas>();

		for (auto& wall : m_walls)
		{
			physics.addBody(*wall.body);
			canvas.addObject(*wall.shape);
		}

		for (auto& ball : m_balls)
		{
			physics.addBody(*ball.body);
			canvas.addObject(*ball.shape);
		}
	}

	void onUpdate(const eng::core::Delta& delta) override
	{
		const eng::mth::Vec2 gravity(0, 980);
		for (auto& ball : m_balls)
			ball.body->applyForce(gravity*ball.body->getMass());

		SceneLayer::onUpdate(delta);
	}

	void onDestroy() override
	{
		auto& physics = m_context.get<eng::phy::PhysicsWorld>();
		auto& canvas  = m_context.get<eng::gfx::RenderCanvas>();

		for (auto& ball : m_balls)
		{
			physics.removeBody(*ball.body);
			canvas.removeObject(*ball.shape);
		}

		for (auto& wall : m_walls)
		{
			physics.removeBody(*wall.body);
			canvas.removeObject(*wall.shape);
		}

		m_context.get<eng::core::SignalBus>().unsubscribe(m_camera_signal_id);
		SceneLayer::onDestroy();
	}
};

#endif //PHYSICS_SCENE_CLASS_HEADER
