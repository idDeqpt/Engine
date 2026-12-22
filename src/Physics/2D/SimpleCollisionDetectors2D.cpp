#include <Engine/Physics/2D/SimpleCollisionDetectors2D.hpp>

#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Physics/2D/BVH.hpp>

#include <thread>
#include <vector>


namespace eng::phy
{

void BVHCollisionDetector2D::rebuildTree(std::vector<PhysicsBody2D*>& bodies)
{
	for (auto& [body, entry] : m_entries)
		entry.seen = false;

	for (PhysicsBody2D* body : bodies)
	{
		mth::Vec2 current_pos = body->getGlobalPosition();
		auto it = m_entries.find(body);

		if (it == m_entries.end())
		{
			int id = m_bvh.insertBody(body);
			m_entries.emplace(body, BodyEntry{id, current_pos, true});
		}
		else
		{
			BodyEntry& entry = it->second;
			entry.seen = true;

			mth::Vec2 displacement = current_pos - entry.last_pos;
			entry.last_pos = current_pos;

			m_bvh.updateBody(entry.node_id, body->getAABB(), displacement);
		}
	}

	for (auto it = m_entries.begin(); it != m_entries.end(); )
	{
		if (!it->second.seen)
		{
			m_bvh.removeBody(it->second.node_id);
			it = m_entries.erase(it);
		}
		else
			it++;
	}
}

void BVHCollisionDetector2D::updateTree()
{
	for (auto& [body, entry] : m_entries)
	{
		mth::Vec2 current_pos = body->getGlobalPosition();
		mth::Vec2 displacement = current_pos - entry.last_pos;
		entry.last_pos = current_pos;

		m_bvh.updateBody(entry.node_id, body->getAABB(), displacement);
	}
}


void BVHCollisionDetector2D::updateBroadphase()
{
	m_bvh.updateAABBCollisions();
}

void BVHCollisionDetector2D::updateNarrowphase()
{
	m_collisions_buffer.clear();
	const auto& pairs = m_bvh.getLastAABBCollisions();
	
	for (unsigned int i = 0; i < pairs.size(); i++)
	{
		CollisionData data = m_col_registry.dispatch(*pairs[i].first->getCollider(), *pairs[i].second->getCollider(), *pairs[i].first->getCollider(), *pairs[i].second->getCollider());
		if (data.contacts_count)
		{
			data.bodies[0] = pairs[i].first;
			data.bodies[1] = pairs[i].second;
			m_collisions_buffer.push_back(data);
		}
	}
}


MultiThreadCollisionDetector2D::MultiThreadCollisionDetector2D(const CollisionRegistry& registry, unsigned int threads_count):
	CollisionDetector2D(registry)
{
	m_threads.resize(threads_count);
}


void MultiThreadCollisionDetector2D::rebuildTree(std::vector<PhysicsBody2D*>& bodies)
{
	m_bodies = bodies;
}


void MultiThreadCollisionDetector2D::updateNarrowphase()
{
	if (m_bodies.size() != m_last_bodies_count)
	{
		m_last_bodies_count = m_bodies.size();
		updateThreadsIndexes(m_last_bodies_count);
	}
	
	m_collisions_buffer.clear();
	m_collisions_buffer.reserve(m_bodies.size());
	
	if (m_bodies.size() <= 1) return;

	m_aabbs_cache.clear();
	for (unsigned int i = 0; i < m_bodies.size(); i++)
		m_aabbs_cache.push_back(m_bodies[i]->getAABB());
	
	m_thread_results_cache.resize(m_threads.size());
	for (unsigned int i = 0; i < m_thread_results_cache.size(); i++)
		m_thread_results_cache[i].clear();
	
	auto process_range = [&](unsigned int thread_id, unsigned int start_pair, unsigned int end_pair)
	{
		for (unsigned int i = start_pair; i < end_pair; i++)
			for (unsigned int j = i + 1; j < m_bodies.size(); j++)
				if (m_aabbs_cache[i].checkCollision(m_aabbs_cache[j]))
				{
					CollisionData data = m_col_registry.dispatch(*m_bodies[i]->getCollider(), *m_bodies[j]->getCollider(), *m_bodies[i]->getCollider(), *m_bodies[j]->getCollider());
					if (data.contacts_count)
					{
						data.bodies[0] = m_bodies[i];
						data.bodies[1] = m_bodies[j];
						m_thread_results_cache[thread_id].push_back(data);
					}
				}
	};
	
	for (unsigned int i = 0; i < m_threads.size(); i++)
		m_threads[i] = std::thread(process_range, i, m_threads_last_indexes[i], m_threads_last_indexes[i + 1]);
	
	for (unsigned int i = 0; i < m_threads.size(); i++)
		if (m_threads[i].joinable())
			m_threads[i].join();
	
	for (unsigned int i = 0; i < m_thread_results_cache.size(); i++)
		m_collisions_buffer.insert(
			m_collisions_buffer.end(),
			m_thread_results_cache[i].begin(),
			m_thread_results_cache[i].end()
		);
}

void MultiThreadCollisionDetector2D::updateThreadsIndexes(unsigned int bodies_count)
{
	m_threads_last_indexes.resize(m_threads.size() + 1);
	m_threads_last_indexes[0] = 0;

	unsigned int pairs_per_thread = bodies_count/m_threads.size();
	unsigned int remainder = bodies_count%m_threads.size();
	unsigned int current_start = 0;
	
	for (unsigned int i = 0; i < m_threads.size(); i++)
	{
		unsigned int pairs_for_this_thread = pairs_per_thread + (i < remainder ? 1 : 0);
		unsigned int current_end = current_start + pairs_for_this_thread;
		m_threads_last_indexes[i + 1] = current_end;
		current_start = current_end;
	}
}

} //namespace eng::phy