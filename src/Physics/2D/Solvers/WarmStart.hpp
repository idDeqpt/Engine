#ifndef WARM_START_COLLISION_SOLVER_FUNCTIONS_HEADER
#define WARM_START_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

#include <algorithm>
#include <cmath>

namespace eng::phy::solvers::warm_start
{

inline void resolve_RigidBody2D_RigidBody2D(CollisionData& data)
{
	if (data.contacts_count == 0) return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<RigidBody2D*>(data.bodies[1]));

	float inv_mass_a = first.getMassInv();
	float inv_mass_b = second.getMassInv();
	if (inv_mass_a + inv_mass_b == 0) return;

	mth::Vec2 tangent(-data.normal.y, data.normal.x);

	for (unsigned int i = 0; i < data.contacts_count; i++)
	{
		const CollisionData::ContactPoint& cp = data.contacts[i];
		if ((cp.normal_impulse == 0) && (cp.tangent_impulse == 0)) continue;

		mth::Vec2 total_impulse = data.normal*cp.normal_impulse + tangent*cp.tangent_impulse;
		if (inv_mass_a > 0) first.applyImpulseAtPoint(total_impulse, cp.point);
		if (inv_mass_b > 0) second.applyImpulseAtPoint(-total_impulse, cp.point);
	}
}

inline void resolve_RigidBody2D_StaticBody2D(CollisionData& data)
{
	if (data.contacts_count == 0) return;

	auto& first = *(static_cast<RigidBody2D*>(data.bodies[0]));
	if (first.getMassInv() == 0) return;

	mth::Vec2 tangent(-data.normal.y, data.normal.x);

	for (unsigned int i = 0; i < data.contacts_count; i++)
	{
		const CollisionData::ContactPoint& cp = data.contacts[i];
		if ((cp.normal_impulse == 0) && (cp.tangent_impulse == 0)) continue;

		mth::Vec2 total_impulse = data.normal*cp.normal_impulse + tangent*cp.tangent_impulse;
		first.applyImpulseAtPoint(total_impulse, cp.point);
	}
}

inline void resolve_StaticBody2D_RigidBody2D(CollisionData& data)
{
	data.swap();
	resolve_RigidBody2D_StaticBody2D(data);
	data.swap();
}

inline void resolve_AreaBody2D_AreaBody2D(CollisionData& data) {}
inline void resolve_AreaBody2D_RigidBody2D(CollisionData& data) {}
inline void resolve_AreaBody2D_StaticBody2D(CollisionData& data) {}
inline void resolve_RigidBody2D_AreaBody2D(CollisionData& data) {}
inline void resolve_StaticBody2D_AreaBody2D(CollisionData& data) {}
inline void resolve_StaticBody2D_StaticBody2D(CollisionData& data) {}

} //namespace eng::phy::solvers::warm_start

#endif //WARM_START_COLLISION_SOLVER_FUNCTIONS_HEADER