#ifndef POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER
#define POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

namespace eng::phy::solvers::position
{

inline void resolveCollision(CollisionData& data, double iter_ratio, RigidBody2D& first, RigidBody2D& second)
{
	if ((!data.has_collision) ||
	    ((data.bodies[0] != &first) && (data.bodies[0] != &second)) ||
	    ((data.bodies[1] != &first) && (data.bodies[1] != &second)))
		return;

	float inv_mass_sum = first.getMassInv() + second.getMassInv();
	if (inv_mass_sum == 0) return;

	if (data.bodies[1] == &first)
		data.swap();

	const float ALLOWED_PENETRATION = 0.001f;
	if (data.penetration_depth > ALLOWED_PENETRATION)
	{
		float penetration = data.penetration_depth - ALLOWED_PENETRATION;
		mth::Vec2 correction = data.normal*(penetration*iter_ratio/inv_mass_sum);
		
		if (first.getMassInv() > 0)
			first.move(-correction*first.getMassInv());
		if (second.getMassInv() > 0)
			second.move(correction*second.getMassInv());
	}
}

inline void resolveCollision(CollisionData& data, double iter_ratio, RigidBody2D& first, StaticBody2D& second)
{
	if ((!data.has_collision) ||
	    ((data.bodies[0] != &first) && (data.bodies[0] != &second)) ||
	    ((data.bodies[1] != &first) && (data.bodies[1] != &second)))
		return;
	
	if (first.getMassInv() == 0) return;

	if (data.bodies[1] == &first)
		data.swap();

	const float ALLOWED_PENETRATION = 0.001f;
	if (data.penetration_depth > ALLOWED_PENETRATION)
	{
		float penetration = data.penetration_depth - ALLOWED_PENETRATION;
		mth::Vec2 correction = data.normal*(penetration*iter_ratio/first.getMassInv());
		
		if (first.getMassInv() > 0)
			first.move(-correction*first.getMassInv());
	}
}

inline void resolveCollision(CollisionData& data, double iter_ratio, StaticBody2D& first, RigidBody2D& second)
{
	resolveCollision(data, iter_ratio, second, first);
}

inline void resolveCollision(CollisionData&, double, StaticBody2D&, StaticBody2D&) {}
inline void resolveCollision(CollisionData&, double, AreaBody2D&,   AreaBody2D&)   {}

inline void resolveCollision(CollisionData&, double, AreaBody2D&,   StaticBody2D&) {}
inline void resolveCollision(CollisionData&, double, StaticBody2D&, AreaBody2D&)   {}

inline void resolveCollision(CollisionData&, double, AreaBody2D&,   RigidBody2D&)  {}
inline void resolveCollision(CollisionData&, double, RigidBody2D&,  AreaBody2D&)   {}

} //namespace eng::phy::solvers::position

#endif //POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER