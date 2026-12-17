#ifndef COLLISION_DETECTOR_2D_CLASS_HEADER
#define COLLISION_DETECTOR_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

#include <vector>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT CollisionDetector2D
	{
	public:
		virtual ~CollisionDetector2D() = default;
		virtual void rebuildTree(std::vector<PhysicsBody2D*>& bodies) = 0;
		virtual void updateTree() = 0;

		virtual void updateBroadphase() = 0;
		virtual void updateNarrowphase() = 0;

		const std::vector<CollisionData>& getCollisions() const {return m_collisions_buffer;}
		std::vector<CollisionData>&       getCollisions()       {return m_collisions_buffer;}

	protected:
		std::vector<CollisionData> m_collisions_buffer;
	};
}

#endif //COLLISION_DETECTOR_2D_CLASS_HEADER