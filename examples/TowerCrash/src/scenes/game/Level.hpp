#ifndef LEVEL_CLASS_HEADER
#define LEVEL_CLASS_HEADER

#include <scenes/game/LevelParser.hpp>
#include <scenes/game/Block.hpp>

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
	std::vector<eng::phy::PhysicsBody2D*> m_static_blocks;
	std::vector<eng::gfx::Shape2D*> m_static_shapes;

public:
	Level(const std::string& name): m_name(name) {}

	void onReady() override
	{
		buildLevel();
	}

	void onDestroy() override
	{
		for (auto body : m_static_blocks)
			m_context.get<eng::phy::PhysicsWorld>().removeBody(*body);
		for (auto shape : m_static_shapes)
			m_context.get<eng::gfx::RenderCanvas>().removeObject(*shape);
	}

protected:
	std::string m_name;

	struct Material
	{
		char body_type;
		float density;
		float friction;
		float restitution;
		float hp_per_area;
		eng::gfx::Color color;
	};

	void buildLevel()
	{
		LevelParser lp;
		if (lp.parse("resources/levels/" + m_name + ".lvl"))
			for (const auto& obj : lp.getObjects())
				spawnBody(obj);
	}

	void spawnBody(const Parse::ObjectData& obj)
	{
		static const std::unordered_map<char, Material> materials = {
			{'g', {'s', 0,     0.8,  0.2, 0,    eng::gfx::Color(85,  130, 75)}},
			{'w', {'r', 0.01,  0.7,  0.2, 0.25, eng::gfx::Color(185, 125, 65)}},
			{'s', {'r', 0.03,  0.85, 0.1, 0.8,  eng::gfx::Color(125, 150, 150)}},
			{'i', {'r', 0.005, 0.05, 0.4, 0.05, eng::gfx::Color(150, 220, 245)}},
			{'t', {'r', 0.015, 0.6,  0.5, 0.01, eng::gfx::Color(225, 75,  75)}}
		};

		auto it = materials.find(obj.material);
		if (it == materials.end())
		{
			eng::core::Logger::error(eng::core::String("unknown material: ") << std::string(1, obj.material));
			return;
		}

		const Material& material = it->second;

		eng::phy::PhysicsBody2D* body = nullptr;
		eng::gfx::Shape2D* shape = nullptr;

		if (material.body_type == 's')
		{
			auto sb = addChild<eng::phy::StaticBody2D>("body");
			sb->setRestitution(material.restitution);
			body = sb;
			shape = sb->addChild<eng::gfx::Shape2D>("shape");
		}
		else if (material.body_type == 'r')
		{
			float area = obj.area();
			float hp = area*material.hp_per_area;
			bool is_target = (obj.material == 't');

			auto block = addChild<Block>("block", hp, material.color, is_target);
			body = block;
			shape = block->getShape();
		}

		if (!body) return;

		std::visit([&](const auto& shape_data)
		{
			using T = std::decay_t<decltype(shape_data)>;
			if constexpr (std::is_same_v<T, Parse::RectData>)
			{
				auto col = body->setCollider<eng::phy::RectangleCollider2D>();
				col->setSize(eng::mth::Vec2(shape_data.width, shape_data.height));

				shape->setType(eng::gfx::Shape2D::Type::RECTANGLE);
				shape->setSize(eng::mth::Vec2(shape_data.width, shape_data.height));
			}
			else if constexpr (std::is_same_v<T, Parse::CircleData>)
			{
				auto col = body->setCollider<eng::phy::CircleCollider2D>();
				col->setRadius(shape_data.radius);

				shape->setType(eng::gfx::Shape2D::Type::CIRCLE);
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

		if (material.body_type == 's')
		{
			m_context.get<eng::phy::PhysicsWorld>().addBody(*body);
			m_context.get<eng::gfx::RenderCanvas>().addObject(*shape);
			m_static_blocks.push_back(body);
			m_static_shapes.push_back(shape);
		}
	}
};

#endif //LEVEL_CLASS_HEADER