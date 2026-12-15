#include <Engine/Physics/PhysicsWorld.hpp>

#include <Engine/Physics/2D/SimpleCollisionDetectors2D.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>

#include <unordered_set>
#include <algorithm>
#include <utility>
#include <vector>
#include <memory>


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


PhysicsWorld::PhysicsWorld():
	m_accumulator(0),
	m_fixed_delta(1/50.0),
	m_max_steps_per_frame(1),
	m_in_step(false)
{
	m_bodies2d.clear();
	setCollisionDetector<BVHCollisionDetector2D>();
	//setCollisionDetector<MultiThreadCollisionDetector2D>(std::thread::hardware_concurrency());
}


void PhysicsWorld::setFixedDelta(float delta)
{
	m_fixed_delta = delta;
}

void PhysicsWorld::setMaxStepsPerFrame(unsigned int steps)
{
	m_max_steps_per_frame = steps;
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


void PhysicsWorld::update(float delta)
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


void PhysicsWorld::step(float delta)
{
	m_in_step = true;
	PairsCollector current_frame_bodies;

	for (unsigned int i = 0; i < m_bodies2d.size(); i++)
		m_bodies2d[i]->integrateVel(delta);

	m_collision_detector->rebuildTree(m_bodies2d);
	m_collision_detector->updateBroadphase();
	m_collision_detector->updateNarrowphase();

	const auto& first_collisions = m_collision_detector->getCollisions();
	current_frame_bodies.reserve(first_collisions.size());
	for (unsigned int i = 0; i < first_collisions.size(); i++)
		current_frame_bodies.add({first_collisions[i].bodies[0], first_collisions[i].bodies[1]});

	const unsigned int VELOCITY_ITERATIONS = 12;
	for (unsigned int v = 0; v < VELOCITY_ITERATIONS; v++)
		for (unsigned int j = 0; j < first_collisions.size(); j++)
			first_collisions[j].bodies[0]->resolveCollisionVelWith(first_collisions[j], *first_collisions[j].bodies[1]);

	for (unsigned int i = 0; i < m_bodies2d.size(); i++)
		m_bodies2d[i]->integratePos(delta);
	
	m_collision_detector->updateTree();
	m_collision_detector->updateBroadphase();

	const unsigned int POSITION_ITERATIONS = 16;
	const float POS_CORRECTION_FACTOR = 0.5;
	for (unsigned int p = 0; p < POSITION_ITERATIONS; p++)
	{
		m_collision_detector->updateNarrowphase();
		
		const auto& collisions = m_collision_detector->getCollisions();
		for (unsigned int i = 0; i < collisions.size(); i++)
			current_frame_bodies.add({collisions[i].bodies[0], collisions[i].bodies[1]});
		
		if (collisions.empty()) break;
		
		for (unsigned int i = 0; i < collisions.size(); i++)
			collisions[i].bodies[0]->resolveCollisionPosWith(collisions[i], POS_CORRECTION_FACTOR, *collisions[i].bodies[1]);
	}

	//triggers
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