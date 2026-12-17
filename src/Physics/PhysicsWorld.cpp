#include <Engine/Physics/PhysicsWorld.hpp>

#include <Engine/Core/DoubleDispatchRegistry.hpp>
#include <Engine/Physics/2D/SimpleCollisionDetectors2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <unordered_set>
#include <algorithm>
#include <utility>
#include <vector>
#include <memory>

#include "2D/Solvers/Velocity.hpp"
#include "2D/Solvers/Position.hpp"
#include "2D/Solvers/Collision.hpp"


namespace eng::phy
{

namespace
{

struct PairHash
{
	unsigned int operator()(const eng::phy::PhysicsWorld::Pair2D& p) const
	{
		auto h1 = std::hash<eng::phy::PhysicsBody2D*>{}(p.first);
		auto h2 = std::hash<eng::phy::PhysicsBody2D*>{}(p.second);

		if (p.first < p.second)
			return h1 ^ (h2 << 1);
		else
			return h2 ^ (h1 << 1);
	}
};

struct PairEqual
{
	bool operator()(const eng::phy::PhysicsWorld::Pair2D& lhs, const eng::phy::PhysicsWorld::Pair2D& rhs) const
	{
		return (((lhs.first == rhs.first)  && (lhs.second == rhs.second)) ||
				((lhs.first == rhs.second) && (lhs.second == rhs.first)));
	}
};

class PairsCollector
{
public:
	using Pair2D = eng::phy::PhysicsWorld::Pair2D;
	using iterator       = std::vector<Pair2D>::iterator;
	using const_iterator = std::vector<Pair2D>::const_iterator;

	iterator       begin()        { return m_pairs.begin();  }
	iterator       end()          { return m_pairs.end();    }
	const_iterator begin()  const { return m_pairs.begin();  }
	const_iterator end()    const { return m_pairs.end();    }

	iterator erase(iterator it)
	{
		m_set.erase(*it);
		return m_pairs.erase(it);
	}

	void reserve(std::size_t n) { m_pairs.reserve(n); m_set.reserve(n); }

	void add(const Pair2D& pair)
	{
		if (m_set.insert(pair).second)
			m_pairs.push_back(pair);
	}

	bool has(const Pair2D& pair) const
	{
		return m_set.find(pair) != m_set.end();
	}

private:
	std::vector<Pair2D> m_pairs;
	std::unordered_set<Pair2D, PairHash, PairEqual> m_set;
};

} //namespace


PhysicsWorld::PhysicsWorld()
{
	#define REGISTER_HANDLER(a, b)\
	m_vel_registry.registerHandler<a, b, static_cast<void(*)(CollisionData&, double, a&, b&)>(solvers::velocity::resolveCollision)>()

		REGISTER_HANDLER(AreaBody2D,   AreaBody2D);
		REGISTER_HANDLER(AreaBody2D,   RigidBody2D);
		REGISTER_HANDLER(AreaBody2D,   StaticBody2D);
		REGISTER_HANDLER(RigidBody2D,  AreaBody2D);
		REGISTER_HANDLER(RigidBody2D,  RigidBody2D);
		REGISTER_HANDLER(RigidBody2D,  StaticBody2D);
		REGISTER_HANDLER(StaticBody2D, AreaBody2D);
		REGISTER_HANDLER(StaticBody2D, RigidBody2D);
		REGISTER_HANDLER(StaticBody2D, StaticBody2D);
	#undef REGISTER_HANDLER

	#define REGISTER_HANDLER(a, b)\
	m_pos_registry.registerHandler<a, b, static_cast<void(*)(CollisionData&, double, a&, b&)>(solvers::position::resolveCollision)>()

		REGISTER_HANDLER(AreaBody2D,   AreaBody2D);
		REGISTER_HANDLER(AreaBody2D,   RigidBody2D);
		REGISTER_HANDLER(AreaBody2D,   StaticBody2D);
		REGISTER_HANDLER(RigidBody2D,  AreaBody2D);
		REGISTER_HANDLER(RigidBody2D,  RigidBody2D);
		REGISTER_HANDLER(RigidBody2D,  StaticBody2D);
		REGISTER_HANDLER(StaticBody2D, AreaBody2D);
		REGISTER_HANDLER(StaticBody2D, RigidBody2D);
		REGISTER_HANDLER(StaticBody2D, StaticBody2D);
	#undef REGISTER_HANDLER

	#define REGISTER_HANDLER(a, b)\
	m_col_registry.registerHandler<a, b, static_cast<CollisionData(*)(a&, b&)>(solvers::collision::collide)>()

		REGISTER_HANDLER(CircleCollider2D,    CircleCollider2D);
		REGISTER_HANDLER(CircleCollider2D,    RectangleCollider2D);
		REGISTER_HANDLER(RectangleCollider2D, CircleCollider2D);
		REGISTER_HANDLER(RectangleCollider2D, RectangleCollider2D);
	#undef REGISTER_HANDLER

	m_bodies2d.clear();
	setCollisionDetector<BVHCollisionDetector2D>();
	//setCollisionDetector<MultiThreadCollisionDetector2D>(std::thread::hardware_concurrency());
}


void PhysicsWorld::addBody(PhysicsBody2D& body)
{
	if (m_in_step)
		m_pending_add.push_back(&body);
	else
		if (std::find(m_bodies2d.begin(), m_bodies2d.end(), &body) == m_bodies2d.end())
			m_bodies2d.push_back(&body);
}

void PhysicsWorld::removeBody(PhysicsBody2D& body)
{
	if (m_in_step)
		m_pending_remove.push_back(&body);
	else
	{
		auto it = std::find(m_bodies2d.begin(), m_bodies2d.end(), &body);
		if (it != m_bodies2d.end())
			m_bodies2d.erase(it);

		for (auto it = m_previous_frame_bodies2d.begin(); it != m_previous_frame_bodies2d.end(); )
			if ((it->first == &body) || (it->second == &body))
				it = m_previous_frame_bodies2d.erase(it);
			else
				it++;
	}
}


void PhysicsWorld::update(double delta)
{
	m_accumulator += delta;
	unsigned int steps_count = 0;
	while ((steps_count < m_max_steps_per_frame) && (m_accumulator >= m_fixed_delta))
	{
		step(m_fixed_delta);
		m_accumulator -= m_fixed_delta;
		steps_count++;
	}
}


void PhysicsWorld::step(double delta)
{
	m_in_step = true;
	double substep_delta = delta/m_presets.substeps_count;
	PairsCollector current_frame_bodies;

	for (unsigned int s = 0; s < m_presets.substeps_count; s++)
	{
		for (unsigned int i = 0; i < m_bodies2d.size(); i++)
		{
			m_bodies2d[i]->integrateVel(substep_delta);
			m_bodies2d[i]->integratePos(substep_delta);
		}

		if (s == 0)
			m_collision_detector->rebuildTree(m_bodies2d);
		else
			m_collision_detector->updateTree();

		m_collision_detector->updateBroadphase();
		m_collision_detector->updateNarrowphase();

		{
			auto& collisions = m_collision_detector->getCollisions();

			if (s == (m_presets.substeps_count - 1))
			{
				current_frame_bodies.reserve(collisions.size());
				for (unsigned int i = 0; i < collisions.size(); i++)
					current_frame_bodies.add({collisions[i].bodies[0], collisions[i].bodies[1]});
			}

			if (collisions.empty()) continue;

			for (unsigned int v = 0; v < m_presets.velocity_iterations; v++)
				for (unsigned int i = 0; i < collisions.size(); i++)
					m_vel_registry.dispatch(*collisions[i].bodies[0], *collisions[i].bodies[1], collisions[i], substep_delta, *collisions[i].bodies[0], *collisions[i].bodies[1]);
		}

		for (unsigned int p = 0; p < m_presets.position_iterations; p++)
		{
			m_collision_detector->updateNarrowphase();
			auto& collisions = m_collision_detector->getCollisions();
			if (collisions.empty()) break;

			for (unsigned int i = 0; i < collisions.size(); i++)
				m_pos_registry.dispatch(*collisions[i].bodies[0], *collisions[i].bodies[1], collisions[i], m_presets.position_correction_factor, *collisions[i].bodies[0], *collisions[i].bodies[1]);
		}
	}

	for (unsigned int i = 0; i < m_bodies2d.size(); i++)
			m_bodies2d[i]->clearForces();

	PairsCollector prev_set;
	prev_set.reserve(m_previous_frame_bodies2d.size());
	for (const auto& p : m_previous_frame_bodies2d)
		prev_set.add(p);

	for (const auto& p : prev_set)
	{
		if (p.first->isDestroyed() || p.second->isDestroyed()) continue;
		if (!current_frame_bodies.has(p))
		{
			p.first->onCollisionExit(*p.second);
			p.second->onCollisionExit(*p.first);
		}
	}

	for (const auto& p : current_frame_bodies)
	{
		if (p.first->isDestroyed() || p.second->isDestroyed()) continue;
		if (prev_set.has(p))
		{
			p.first->onCollisionStay(*p.second);
			p.second->onCollisionStay(*p.first);
		}
		else 
		{
			p.first->onCollisionEnter(*p.second);
			p.second->onCollisionEnter(*p.first);
		}
	}

	m_in_step = false;
	for (auto b : m_pending_add) addBody(*b);
	for (auto b : m_pending_remove)
	{
		for (auto it = current_frame_bodies.begin(); it != current_frame_bodies.end(); )
			if (it->first->isDestroyed() || it->second->isDestroyed() || (it->first == b) || (it->second == b))
				it = current_frame_bodies.erase(it);
			else
				it++;
		removeBody(*b);
	}
	m_pending_add.clear();
	m_pending_remove.clear();

	m_previous_frame_bodies2d.assign(current_frame_bodies.begin(), current_frame_bodies.end());
}

} //namespace eng::phy