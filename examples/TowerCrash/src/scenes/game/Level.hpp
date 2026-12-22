#ifndef LEVEL_CLASS_HEADER
#define LEVEL_CLASS_HEADER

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
#include <fstream>
#include <sstream>
#include <memory>

class FileReader
{
public:
	FileReader() = default;

	bool open(const std::string& path)
	{
		m_file.open(path);
		return m_file.is_open();
	}

	bool readLine(std::string& out_line, char delim = '\n')
	{
		return static_cast<bool>(std::getline(m_file, out_line, delim));
	}

	void close()
	{
		m_file.close();
	}

protected:
	std::ifstream m_file;
};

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

	struct ShapeData
	{
		char type;

		virtual ~ShapeData() = default;
		virtual float area() = 0;
	};

	struct RectData : public ShapeData
	{
		float width;
		float height;

		float area() override {return width*height;}
	};

	struct CircleData : public ShapeData
	{
		float radius;

		float area() override {return 3.1415*radius*radius;}
	};

	struct ObjectData
	{
		char material;
		float x = 0;
		float y = 0;
		float angle = 0;
		std::unique_ptr<ShapeData> shape;
	};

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
		FileReader fr;
		if (fr.open("resources/" + m_name + ".lvl"))
		{
			std::string line;
			while (fr.readLine(line))
			{
				if (line.empty() || line[0] == '#') continue;

				std::istringstream iss(line);
				ObjectData obj;

				if (parseBody(iss, obj) && parseShape(iss, obj))
					spawnBody(obj);
				else
					eng::core::Logger::error(eng::core::String("read error"));

			}
		}
		else
			eng::core::Logger::error(eng::core::String("open error"));
	}

	void spawnBody(const ObjectData& obj)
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
			eng::core::Logger::error(eng::core::String("unknown material: ") << obj.material);
			return;
		}
		const Material& material = it->second;
		
		eng::phy::PhysicsBody2D* body = nullptr;
		if (material.body_type == 's')
		{
			auto sb = addChild<eng::phy::StaticBody2D>("body");
			body = static_cast<eng::phy::PhysicsBody2D*>(sb);
		}
		else if (material.body_type == 'r')
		{
			auto rb = addChild<eng::phy::RigidBody2D>("body");
			body = static_cast<eng::phy::PhysicsBody2D*>(rb);
		}

		eng::gfx::Shape2D* shape;
		if (obj.shape->type == 'r')
		{
			auto sh = static_cast<RectData*>(obj.shape.get());
			auto col = body->setCollider<eng::phy::RectangleCollider2D>();
			col->setSize(eng::mth::Vec2(sh->width, sh->height));
			shape = body->addChild<eng::gfx::Shape2D>("shape", eng::gfx::Shape2D::Type::RECTANGLE);
			shape->setSize(eng::mth::Vec2(sh->width, sh->height));
			shape->setColor(material.color);
		}
		else if (obj.shape->type == 'c')
		{
			auto sh = static_cast<CircleData*>(obj.shape.get());
			auto col = body->setCollider<eng::phy::CircleCollider2D>();
			col->setRadius(sh->radius);
			shape = body->addChild<eng::gfx::Shape2D>("shape", eng::gfx::Shape2D::Type::CIRCLE);
			shape->setSize(eng::mth::Vec2(sh->radius)*2);
			shape->setColor(material.color);
		}

		if (material.body_type == 'r')
		{
			auto rb = static_cast<eng::phy::RigidBody2D*>(body);
			rb->setMass(obj.shape->area()*material.density);
			rb->setFriction(material.friction);
			rb->setRestitution(material.restitution);
		}
		
		body->setPosition({obj.x, obj.y});
		body->setRotation(obj.angle*3.1415/180);

		m_context.get<eng::phy::PhysicsWorld>().addBody(*body);
		m_context.get<eng::gfx::RenderCanvas>().addObject(*shape);
		m_bodies.push_back(body);
		m_shapes.push_back(shape);
	}

	bool parseBody(std::istringstream& iss, ObjectData& data)
	{
		if (iss >> data.material >> data.x >> data.y >> data.angle)
			return true;
		eng::core::Logger::error(eng::core::String("read body error"));
		return false;
	}

	bool parseShape(std::istringstream& iss, ObjectData& data)
	{
		char type;
		if (iss >> type)
		{
			if (type == 'r')
			{
				data.shape = std::make_unique<RectData>();
				data.shape->type = type;
				auto sh = static_cast<RectData*>(data.shape.get());
				if (iss >> sh->width >> sh->height)
					return true;
				eng::core::Logger::error(eng::core::String("read rect error"));
				return false;
			}
			else if (type == 'c')
			{
				data.shape = std::make_unique<CircleData>();
				data.shape->type = type;
				auto sh = static_cast<CircleData*>(data.shape.get());
				if (iss >> sh->radius)
					return true;
				eng::core::Logger::error(eng::core::String("read circle error"));
				return false;
			}
		}
		eng::core::Logger::error(eng::core::String("read shape error"));
		return false;
	}
};

#endif //LEVEL_CLASS_HEADER