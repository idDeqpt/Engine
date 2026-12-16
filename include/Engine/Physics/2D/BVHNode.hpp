#ifndef BVH_NODE_CLASS_HEADER
#define BVH_NODE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT BVHNode
	{
	public:
		BVHNode();

		bool isLeaf() const;

		void expand(const Collider2D::AABB& aabb);

		void setLeftId(const int& left);
		void setRightId(const int& right);
		void setBody(PhysicsBody2D* body);
		void setAABB(const Collider2D::AABB& aabb);

		int getLeftId() const;
		int getRightId() const;
		PhysicsBody2D* getBody() const;
		const Collider2D::AABB& getAABB() const;

	protected:
		int m_left;
		int m_right;
		Collider2D::AABB m_aabb;
		PhysicsBody2D* m_body;
	};
}

#endif //BVH_NODE_CLASS_HEADER