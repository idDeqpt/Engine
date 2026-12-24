#include <Engine/Physics/PhysicsWorld.hpp>

#include <Engine/Core/DoubleDispatchRegistry.hpp>
#include <Engine/Physics/2D/Solvers/Signatures.hpp>
#include <Engine/Physics/2D/SimpleCollisionDetectors2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <unordered_map>
#include <algorithm>
#include <utility>
#include <vector>
#include <memory>

#include "2D/Solvers/Collision.hpp"
#include "2D/Solvers/Position.hpp"
#include "2D/Solvers/Velocity.hpp"
#include "2D/Solvers/WarmStart.hpp"


namespace eng::phy
{

namespace
{

float getTotalNormalImpulse(const CollisionData& cd)
{
	float sum = 0;
	for (unsigned int i = 0; i < cd.contacts_count; i++)
		sum += std::abs(cd.contacts[i].normal_impulse);
	return sum;
}

class CollisionsCollector
{
public:
	using iterator       = std::vector<CollisionData>::iterator;
	using const_iterator = std::vector<CollisionData>::const_iterator;

	iterator       begin()       {return m_collisions.begin();}
	iterator       end()         {return m_collisions.end();  }
	const_iterator begin() const {return m_collisions.begin();}
	const_iterator end()   const {return m_collisions.end();  }

	iterator erase(iterator it)
	{
		m_index_map.erase(*it);
		iterator next = m_collisions.erase(it);
		for (std::size_t i = next - m_collisions.begin(); i < m_collisions.size(); i++)
			m_index_map[m_collisions[i]] = i;
		return next;
	}

	void reserve(std::size_t n) {m_collisions.reserve(n); m_index_map.reserve(n);}

	void add(const CollisionData& cd)
	{
		auto [it, inserted] = m_index_map.emplace(cd, m_collisions.size());
		if (inserted)
			m_collisions.push_back(cd);
	}

	void addOrUpdate(const CollisionData& cd)
	{
		auto it = m_index_map.find(cd);
		if (it == m_index_map.end())
		{
			m_index_map.emplace(cd, m_collisions.size());
			m_collisions.push_back(cd);
		}
		else if (getTotalNormalImpulse(cd) > getTotalNormalImpulse(m_collisions[it->second]))
		{
			m_collisions[it->second] = cd;
		}
	}

	bool has(const CollisionData& cd) const
	{
		return m_index_map.find(cd) != m_index_map.end();
	}

	const CollisionData* find(const CollisionData& cd) const
	{
		auto it = m_index_map.find(cd);
		if (it == m_index_map.end()) return nullptr;
		return &m_collisions[it->second];
	}

private:
	struct Hash
	{
		std::size_t operator()(const eng::phy::CollisionData& cd) const
		{
			auto h1 = std::hash<eng::phy::PhysicsBody2D*>{}(cd.bodies[0]);
			auto h2 = std::hash<eng::phy::PhysicsBody2D*>{}(cd.bodies[1]);

			if (cd.bodies[0] < cd.bodies[1])
				return h1 ^ (h2 << 1);
			else
				return h2 ^ (h1 << 1);
		}
	};

	struct Equal
	{
		bool operator()(const eng::phy::CollisionData& lhs, const eng::phy::CollisionData& rhs) const
		{
			return (((lhs.bodies[0] == rhs.bodies[0]) && (lhs.bodies[1] == rhs.bodies[1])) ||
					((lhs.bodies[0] == rhs.bodies[1]) && (lhs.bodies[1] == rhs.bodies[0])));
		}
	};

	std::vector<CollisionData> m_collisions;
	std::unordered_map<CollisionData, std::size_t, Hash, Equal> m_index_map;
};

void applyWarmStartFromCache(std::vector<CollisionData>& current_collisions, const CollisionsCollector& cache, float warm_factor)
{
	if (warm_factor <= 0)
		return;

	constexpr float MAX_MATCH_DIST_SQ = 4;

	for (auto& cd : current_collisions)
	{
		const CollisionData* cached = cache.find(cd);
		if (!cached) continue;

		float sign = ((cd.bodies[0] == cached->bodies[1]) && (cd.bodies[1] == cached->bodies[0])) ? -1 : 1;

		float normal_align = eng::mth::dot(cd.normal, cached->normal*sign);
		if (normal_align < 0.8) continue;

		for (unsigned int i = 0; i < cd.contacts_count; i++)
		{
			int best_j = -1;
			float best_dist_sq = MAX_MATCH_DIST_SQ;

			for (unsigned int j = 0; j < cached->contacts_count; j++)
			{
				eng::mth::Vec2 diff = cd.contacts[i].point - cached->contacts[j].point;
				float dist_sq = diff.x*diff.x + diff.y*diff.y;
				if (dist_sq < best_dist_sq)
				{
					best_dist_sq = dist_sq;
					best_j = static_cast<int>(j);
				}
			}

			if (best_j != -1)
			{
				cd.contacts[i].normal_impulse  = cached->contacts[best_j].normal_impulse*warm_factor;
				cd.contacts[i].tangent_impulse = cached->contacts[best_j].tangent_impulse*warm_factor*sign;
			}
		}
	}
}

} //namespace


PhysicsWorld::PhysicsWorld()
{
	#define REGISTER_BODY_PAIR(a, b)\
		m_pos_registry.registerHandler<a, b, static_cast<solvers::position::Signature*>(solvers::position::resolve_##a##_##b)>();\
		m_vel_registry.registerHandler<a, b, static_cast<solvers::velocity::Signature*>(solvers::velocity::resolve_##a##_##b)>();\
		m_warm_registry.registerHandler<a, b, static_cast<solvers::warm_start::Signature*>(solvers::warm_start::resolve_##a##_##b)>()

		REGISTER_BODY_PAIR(AreaBody2D,   AreaBody2D);
		REGISTER_BODY_PAIR(AreaBody2D,   RigidBody2D);
		REGISTER_BODY_PAIR(AreaBody2D,   StaticBody2D);
		REGISTER_BODY_PAIR(RigidBody2D,  AreaBody2D);
		REGISTER_BODY_PAIR(RigidBody2D,  RigidBody2D);
		REGISTER_BODY_PAIR(RigidBody2D,  StaticBody2D);
		REGISTER_BODY_PAIR(StaticBody2D, AreaBody2D);
		REGISTER_BODY_PAIR(StaticBody2D, RigidBody2D);
		REGISTER_BODY_PAIR(StaticBody2D, StaticBody2D);
	#undef REGISTER_BODY_PAIR

	#define REGISTER_COLLISION_HANDLER(a, b)\
		m_col_registry.registerHandler<a, b, static_cast<solvers::collision::Signature*>(solvers::collision::collide_##a##_##b)>()

		REGISTER_COLLISION_HANDLER(CircleCollider2D,    CircleCollider2D);
		REGISTER_COLLISION_HANDLER(CircleCollider2D,    RectangleCollider2D);
		REGISTER_COLLISION_HANDLER(RectangleCollider2D, CircleCollider2D);
		REGISTER_COLLISION_HANDLER(RectangleCollider2D, RectangleCollider2D);
	#undef REGISTER_COLLISION_HANDLER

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

		for (auto it = m_previous_frame_collisions.begin(); it != m_previous_frame_collisions.end(); )
			if ((it->bodies[0] == &body) || (it->bodies[1] == &body))
				it = m_previous_frame_collisions.erase(it);
			else
				it++;
		
		for (auto it = m_substep_impulse_cache.begin(); it != m_substep_impulse_cache.end(); )
			if ((it->bodies[0] == &body) || (it->bodies[1] == &body))
				it = m_substep_impulse_cache.erase(it);
			else
				it++;
	}
}


void PhysicsWorld::step(double delta)
{
	m_in_step = true;
	double substep_delta = delta/m_presets.substeps_count;
	CollisionsCollector current_frame_collisions;

	CollisionsCollector prev_substep_cache;
	prev_substep_cache.reserve(m_substep_impulse_cache.size());
	for (const auto& cd : m_substep_impulse_cache)
		prev_substep_cache.add(cd);

	for (unsigned int s = 0; s < m_presets.substeps_count; s++)
	{
		if (s == 0)
			m_collision_detector->rebuildTree(m_bodies2d);
		else
			m_collision_detector->updateTree();

		m_collision_detector->updateBroadphase();
		m_collision_detector->updateNarrowphase();

		for (unsigned int i = 0; i < m_bodies2d.size(); i++)
			m_bodies2d[i]->integrateVel(substep_delta);

		{
			auto& collisions = m_collision_detector->getCollisions();
			if (!collisions.empty())
			{
				applyWarmStartFromCache(collisions, prev_substep_cache, m_presets.warm_starting_factor);
				for (unsigned int i = 0; i < collisions.size(); i++)
					m_warm_registry.dispatch(*collisions[i].bodies[0], *collisions[i].bodies[1], collisions[i]);

				for (unsigned int v = 0; v < m_presets.velocity_iterations; v++)
				{
					bool reverse_order = (v % 2) == 1;
					for (unsigned int i = 0; i < collisions.size(); i++)
						m_vel_registry.dispatch(
							*collisions[i].bodies[0], *collisions[i].bodies[1],
							collisions[i], substep_delta, m_presets.allowed_penetartion, reverse_order
						);
				}

				prev_substep_cache = CollisionsCollector();
				prev_substep_cache.reserve(collisions.size());
				for (unsigned int i = 0; i < collisions.size(); i++)
					prev_substep_cache.add(collisions[i]);

				current_frame_collisions.reserve(collisions.size());
				for (unsigned int i = 0; i < collisions.size(); i++)
					current_frame_collisions.addOrUpdate(collisions[i]);
			}
			else
				prev_substep_cache = CollisionsCollector();
		}

		for (unsigned int i = 0; i < m_bodies2d.size(); i++)
			m_bodies2d[i]->integratePos(substep_delta);

		for (unsigned int p = 0; p < m_presets.position_iterations; p++)
		{
			m_collision_detector->updateNarrowphase();
			auto& collisions = m_collision_detector->getCollisions();
			if (collisions.empty()) break;

			for (unsigned int i = 0; i < collisions.size(); i++)
				m_pos_registry.dispatch(
					*collisions[i].bodies[0], *collisions[i].bodies[1],
					collisions[i], m_presets.position_correction_factor, m_presets.allowed_penetartion
				);
		}
	}

	m_substep_impulse_cache.assign(prev_substep_cache.begin(), prev_substep_cache.end());

	for (unsigned int i = 0; i < m_bodies2d.size(); i++)
		m_bodies2d[i]->clearForces();

	CollisionsCollector prev_set;
	prev_set.reserve(m_previous_frame_collisions.size());
	for (const auto& cd : m_previous_frame_collisions)
		prev_set.add(cd);

	for (const auto& cd : prev_set)
	{
		if (cd.bodies[0]->isDestroyed() || cd.bodies[1]->isDestroyed()) continue;
		if (!current_frame_collisions.has(cd))
		{
			cd.bodies[0]->onCollisionExit(*cd.bodies[1]);
			cd.bodies[1]->onCollisionExit(*cd.bodies[0]);
		}
	}

	for (auto& cd : current_frame_collisions)
	{
		if (cd.bodies[0]->isDestroyed() || cd.bodies[1]->isDestroyed()) continue;
		if (prev_set.has(cd))
		{
			cd.bodies[0]->onCollisionStay(cd);
			cd.swap();
			cd.bodies[0]->onCollisionStay(cd);
		}
		else 
		{
			cd.bodies[0]->onCollisionEnter(cd);
			cd.swap();
			cd.bodies[0]->onCollisionEnter(cd);
		}
	}

	m_in_step = false;
	for (auto b : m_pending_add) addBody(*b);
	for (auto b : m_pending_remove)
	{
		for (auto it = current_frame_collisions.begin(); it != current_frame_collisions.end(); )
			if (it->bodies[0]->isDestroyed() || it->bodies[1]->isDestroyed() || (it->bodies[0] == b) || (it->bodies[1] == b))
				it = current_frame_collisions.erase(it);
			else
				it++;
		removeBody(*b);
	}
	m_pending_add.clear();
	m_pending_remove.clear();

	m_previous_frame_collisions.assign(current_frame_collisions.begin(), current_frame_collisions.end());
}

} //namespace eng::phy