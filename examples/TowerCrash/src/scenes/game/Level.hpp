#ifndef LEVEL_CLASS_HEADER
#define LEVEL_CLASS_HEADER

#include <scenes/game/LevelParser.hpp>

#include <Engine/Core/Node2D.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>
#include <Engine/Physics/PhysicsWorld.hpp>
#include <Engine/Graphics/2D/Shape2D.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/Color.hpp>
#include <Engine/Math/Vec.hpp>

#include <unordered_map>
#include <type_traits>

class Level : public eng::core::Node2D
{
protected:
	std::vector<eng::phy::PhysicsBody2D*> m_bodies;
	std::vector<eng::gfx::Shape2D*> m_shapes;

public:
	Level(const std::string& name): m_name(name) {}

	void onSetup() override
	{
		build();
	}

	void onDestroy() override
	{
		for (auto body : m_bodies)
			m_context.get<eng::phy::PhysicsWorld>().removeBody(*body);
		for (auto shape : m_shapes)
			m_context.get<eng::gfx::RenderCanvas>().removeObject(*shape);
	}

	void onFixedUpdate(double delta) override
	{
		for (auto body : m_bodies)
			if (auto b = dynamic_cast<eng::phy::RigidBody2D*>(body); b)
				b->applyForce(eng::mth::Vec2(0, 200)*b->getMass());
	}

protected:
	std::string m_name;

	struct Material
	{
		char body_type;
		float density;
		float friction;
		float restitution;
		eng::gfx::Color color;
	};

	void build()
	{
		LevelParser lp;
		if (lp.parse("resources/" + m_name + ".lvl"))
			for (const auto& obj : lp.getObjects())
				spawnBody(obj);
	}

	void spawnBody(const Parse::ObjectData& obj)
	{
		static const std::unordered_map<char, Material> materials = {
			{'g', {'s', 0,     0.8,  0.2, eng::gfx::Color(85,  130, 75)}},
			{'w', {'r', 0.01,  0.7,  0.2, eng::gfx::Color(185, 125, 65)}},
			{'s', {'r', 0.03,  0.85, 0.1, eng::gfx::Color(135, 140, 150)}},
			{'i', {'r', 0.005, 0.1,  0.4, eng::gfx::Color(150, 220, 245)}},
			{'t', {'r', 0.015, 0.6,  0.5, eng::gfx::Color(225, 75,  75)}}
		};

		auto it = materials.find(obj.material);
		if (it == materials.end())
		{
			eng::core::Logger::error(eng::core::String("unknown material: ") << std::string(1, obj.material));
			return;
		}
		const Material& material = it->second;

		eng::phy::PhysicsBody2D* body = nullptr;
		if (material.body_type == 's')
		{
			auto sb = addChild<eng::phy::StaticBody2D>("body");
			sb->setRestitution(material.restitution);
			body = sb;
		}
		else if (material.body_type == 'r')
			body = addChild<eng::phy::RigidBody2D>("body");

		if (!body) return;

		eng::gfx::Shape2D* shape = nullptr;
		std::visit([&](const auto& shape_data)
		{
			using T = std::decay_t<decltype(shape_data)>;
			if constexpr (std::is_same_v<T, Parse::RectData>)
			{
				auto col = body->setCollider<eng::phy::RectangleCollider2D>();
				col->setSize(eng::mth::Vec2(shape_data.width, shape_data.height));

				shape = body->addChild<eng::gfx::Shape2D>("shape", eng::gfx::Shape2D::Type::RECTANGLE);
				shape->setSize(eng::mth::Vec2(shape_data.width, shape_data.height));
			}
			else if constexpr (std::is_same_v<T, Parse::CircleData>)
			{
				auto col = body->setCollider<eng::phy::CircleCollider2D>();
				col->setRadius(shape_data.radius);

				shape = body->addChild<eng::gfx::Shape2D>("shape", eng::gfx::Shape2D::Type::CIRCLE);
				shape->setSize(eng::mth::Vec2(shape_data.radius*2));
			}
		}, obj.shape);

		if (!shape) return;
		shape->setColor(material.color);

		if (material.body_type == 'r')
		{
			auto rb = static_cast<eng::phy::RigidBody2D*>(body);
			rb->setMass(obj.area()*material.density);
			rb->setFriction(material.friction);
			rb->setRestitution(material.restitution);
		}

		body->setPosition({obj.x, obj.y});
		body->setRotation(obj.angle*(3.14159265/180));

		m_context.get<eng::phy::PhysicsWorld>().addBody(*body);
		m_context.get<eng::gfx::RenderCanvas>().addObject(*shape);
		m_bodies.push_back(body);
		m_shapes.push_back(shape);
	}
};

#endif //LEVEL_CLASS_HEADER