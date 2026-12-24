#ifndef POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER
#define POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

namespace eng::phy::solvers::position
{

inline void resolve_RigidBody2D_RigidBody2D(CollisionData& data, double iter_ratio, double allowed_penetartion)
{
	if (data.contacts_count == 0)
		return;
	
	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<RigidBody2D*>(data.bodies[1]));

	float inv_mass_sum = first.getMassInv() + second.getMassInv();
	if (inv_mass_sum == 0) return;

	if (data.penetration_depth > allowed_penetartion)
	{
		float penetration = data.penetration_depth - allowed_penetartion;
		mth::Vec2 correction = data.normal*(penetration*iter_ratio/inv_mass_sum);
		
		if (first.getMassInv() > 0)
			first.move(-correction*first.getMassInv());
		if (second.getMassInv() > 0)
			second.move(correction*second.getMassInv());
	}
}

inline void resolve_RigidBody2D_StaticBody2D(CollisionData& data, double iter_ratio, double allowed_penetartion)
{
	if (data.contacts_count == 0)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<StaticBody2D*>(data.bodies[1]));
	
	if (first.getMassInv() == 0) return;

	if (data.penetration_depth > allowed_penetartion)
	{
		float penetration = data.penetration_depth - allowed_penetartion;
		mth::Vec2 correction = data.normal*(penetration*iter_ratio/first.getMassInv());
		
		if (first.getMassInv() > 0)
			first.move(-correction*first.getMassInv());
	}
}

inline void resolve_StaticBody2D_RigidBody2D(CollisionData& data, double iter_ratio, double allowed_penetartion)
{
	data.swap();
	resolve_RigidBody2D_StaticBody2D(data, iter_ratio, allowed_penetartion);
	data.swap();
}

inline void resolve_AreaBody2D_AreaBody2D(CollisionData&, double, double) {}
inline void resolve_AreaBody2D_RigidBody2D(CollisionData&, double, double) {}
inline void resolve_AreaBody2D_StaticBody2D(CollisionData&, double, double) {}
inline void resolve_RigidBody2D_AreaBody2D(CollisionData&, double, double) {}
inline void resolve_StaticBody2D_AreaBody2D(CollisionData&, double, double) {}
inline void resolve_StaticBody2D_StaticBody2D(CollisionData&, double, double) {}

} //namespace eng::phy::solvers::position

#endif //POSITION_COLLISION_SOLVER_FUNCTIONS_HEADER