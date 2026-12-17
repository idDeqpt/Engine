#ifndef COLLISION_DETECTOR_2D_CLASS_HEADER
#define COLLISION_DETECTOR_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/DoubleDispatchRegistry.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

#include <vector>

namespace eng::phy
{
	class Collider2D;
	class PhysicsBody2D;

	class ENGINE_EXPORT CollisionDetector2D
	{
	public:
		using ResolveSignature = CollisionData(Collider2D&, Collider2D&);
		using CollisionRegistry = core::DoubleDispatchRegistry<Collider2D, ResolveSignature>;

		CollisionDetector2D(const CollisionRegistry& registry): m_col_registry(registry) {}
		virtual ~CollisionDetector2D() = default;

		virtual void rebuildTree(std::vector<PhysicsBody2D*>& bodies) = 0;
		virtual void updateTree() = 0;

		virtual void updateBroadphase() = 0;
		virtual void updateNarrowphase() = 0;

		const std::vector<CollisionData>& getCollisions() const {return m_collisions_buffer;}
		std::vector<CollisionData>&       getCollisions()       {return m_collisions_buffer;}

	protected:
		std::vector<CollisionData> m_collisions_buffer;
		const CollisionRegistry& m_col_registry;
	};
}

#endif //COLLISION_DETECTOR_2D_CLASS_HEADER