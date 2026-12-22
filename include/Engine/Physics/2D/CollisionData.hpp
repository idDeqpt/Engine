#ifndef COLLISION_DATA_2D_CLASS_HEADER
#define COLLISION_DATA_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Math/Vec.hpp>

namespace eng::phy
{
	class Collider2D;
	class PhysicsBody2D;

	struct ENGINE_EXPORT CollisionData
	{
		struct ContactPoint
		{
			float penetration = 0;
			mth::Vec2 point;
			float normal_impulse  = 0;
			float tangent_impulse = 0;
			float bounce_velocity = 0;
		};

		unsigned int contacts_count = 0;
		ContactPoint contacts[2];

		float penetration_depth = 0;
		mth::Vec2 normal;

		Collider2D*    colliders[2] = {nullptr, nullptr};
		PhysicsBody2D* bodies[2]    = {nullptr, nullptr};

		CollisionData() = default;

		void swap();
		CollisionData swapped() const;
	};
}

#endif //COLLISION_DATA_2D_CLASS_HEADER