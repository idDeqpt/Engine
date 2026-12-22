#ifndef POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER
#define POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

namespace eng::phy::solvers::position
{

inline void resolveCollision_RigidBody2D_RigidBody2D(CollisionData& data, double iter_ratio)
{
	if (data.contacts_count == 0)
		return;
	
	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<RigidBody2D*>(data.bodies[1]));

	float inv_mass_sum = first.getMassInv() + second.getMassInv();
	if (inv_mass_sum == 0) return;

	const float ALLOWED_PENETRATION = 0.001;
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

inline void resolveCollision_RigidBody2D_StaticBody2D(CollisionData& data, double iter_ratio)
{
	if (data.contacts_count == 0)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<StaticBody2D*>(data.bodies[1]));
	
	if (first.getMassInv() == 0) return;

	const float ALLOWED_PENETRATION = 0.001;
	if (data.penetration_depth > ALLOWED_PENETRATION)
	{
		float penetration = data.penetration_depth - ALLOWED_PENETRATION;
		mth::Vec2 correction = data.normal*(penetration*iter_ratio/first.getMassInv());
		
		if (first.getMassInv() > 0)
			first.move(-correction*first.getMassInv());
	}
}

inline void resolveCollision_StaticBody2D_RigidBody2D(CollisionData& data, double iter_ratio)
{
	data.swap();
	resolveCollision_RigidBody2D_StaticBody2D(data, iter_ratio);
}

inline void resolveCollision_AreaBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_AreaBody2D_RigidBody2D(CollisionData&, double) {}
inline void resolveCollision_AreaBody2D_StaticBody2D(CollisionData&, double) {}
inline void resolveCollision_RigidBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_StaticBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_StaticBody2D_StaticBody2D(CollisionData&, double) {}

} //namespace eng::phy::solvers::position

#endif //POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER