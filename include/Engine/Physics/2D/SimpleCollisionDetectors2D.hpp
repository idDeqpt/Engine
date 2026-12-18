#ifndef SIMPLE_COLLISION_DETECTOR_2D_CLASSES_HEADER
#define SIMPLE_COLLISION_DETECTOR_2D_CLASSES_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CollisionDetector2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/BVH.hpp>

#include <unordered_map>
#include <thread>
#include <vector>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT BVHCollisionDetector2D : public CollisionDetector2D
	{
	public:
		BVHCollisionDetector2D(const CollisionRegistry& registry): CollisionDetector2D(registry) {}

		void rebuildTree(std::vector<PhysicsBody2D*>& bodies) override;
		void updateTree() override;

		void updateBroadphase() override;
		void updateNarrowphase() override;

	protected:
		struct BodyEntry
		{
			int node_id = -1;
			mth::Vec2 last_pos;
			bool seen = false;
		};

		BVH m_bvh;
		std::unordered_map<PhysicsBody2D*, BodyEntry> m_entries;
	};

	class MultiThreadCollisionDetector2D : public CollisionDetector2D
	{
	public:
		MultiThreadCollisionDetector2D(const CollisionRegistry& registry, unsigned int threads_count);

		void rebuildTree(std::vector<PhysicsBody2D*>& bodies) override;
		void updateTree() override {}

		void updateBroadphase() override {}
		void updateNarrowphase() override;

	protected:
		std::vector<PhysicsBody2D*> m_bodies;
		unsigned int m_last_bodies_count = 0;
		std::vector<std::thread>  m_threads;
		std::vector<unsigned int> m_threads_last_indexes;

		std::vector<Collider2D::AABB> m_aabbs_cache;
		std::vector<std::vector<CollisionData>> m_thread_results_cache;

		void updateThreadsIndexes(unsigned int bodies_count);
	};
}

#endif //SIMPLE_COLLISION_DETECTOR_2D_CLASSES_HEADER