#ifndef BVH_CLASS_HEADER
#define BVH_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Math/Vec.hpp>

#include <vector>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT BVH
	{
	public:
		struct Pair
		{
			PhysicsBody2D* first;
			PhysicsBody2D* second;
		};

		BVH() = default;
		~BVH();

		void clear();

		int insertBody(PhysicsBody2D* body);
		void removeBody(int node_id);
		bool updateBody(int node_id, const Collider2D::AABB& tight_aabb, mth::Vec2 displacement);

		void updateAABBCollisions();
		const std::vector<Pair>& getLastAABBCollisions() const;

	protected:
		struct Node
		{
			int parent    = -1;
			int left      = -1;
			int right     = -1;
			int next_free = -1;
			int height    = 0;

			Collider2D::AABB aabb;
			PhysicsBody2D* body = nullptr;

			bool isLeaf() const {return left == -1;}
		};

		int m_root      = -1;
		int m_free_list = -1;

		std::vector<Node> m_nodes_pool;
		std::vector<Pair> m_last_collisions;

		int allocateNode();
		void freeNode(int node_id);

		void insertLeaf(int leaf_id);
		void removeLeaf(int leaf_id);
		int balance(int index);

		Collider2D::AABB makeFatAABB(const Collider2D::AABB& tight, mth::Vec2 displacement) const;

		void checkSelfCollisionsRecursive(int node_id);
		void checkCollisionsRecursive(int left_id, int right_id);
	};
}

#endif //BVH_CLASS_HEADER