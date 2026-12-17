#ifndef VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER
#define VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

namespace eng::phy::solvers::velocity
{

inline void resolveCollision(CollisionData& data, double delta, RigidBody2D& first, RigidBody2D& second)
{
	if ((!data.has_collision) ||
	    ((data.bodies[0] != &first) && (data.bodies[0] != &second)) ||
	    ((data.bodies[1] != &first) && (data.bodies[1] != &second)))
		return;

	float inv_mass_a = first.getMassInv();
	float inv_mass_b = second.getMassInv();
	float inv_mass_sum = inv_mass_a + inv_mass_b;
	
	if (inv_mass_sum == 0) return;

	if (data.bodies[1] == &first)
		data.swap();

	mth::Vec2 relative_velocity = first.getLinearVelocity() - second.getLinearVelocity();
	float velocity_along_normal = dot(relative_velocity, data.normal);
	
	if (velocity_along_normal < 0) return;

	const float SLOP = 0.15;
	const float BAUMGARTE = 0.15;
	const float MAX_BIAS = 20;

	float bias = 0;
	if (data.penetration_depth > SLOP)
	{
		bias = (BAUMGARTE/static_cast<float>(delta))*(data.penetration_depth - SLOP);
		if (bias > MAX_BIAS) bias = MAX_BIAS;
	}

	if (velocity_along_normal < -bias) return;

	float restitution;
	if (velocity_along_normal < 5)
		restitution = 0;
	else
	{
		float rest_a = first.getRestitution();
		float rest_b = second.getRestitution();
		restitution = (rest_a < rest_b) ? rest_a : rest_b;
	}
	
	float impulse_magnitude = -((1 + restitution)*velocity_along_normal + bias);
	impulse_magnitude /= inv_mass_sum;

	mth::Vec2 impulse_v = data.normal*impulse_magnitude;
	
	if (inv_mass_a > 0)
		first.applyImpulse(impulse_v);
	if (inv_mass_b > 0)
		second.applyImpulse(-impulse_v);
}

inline void resolveCollision(CollisionData& data, double delta, RigidBody2D& first, StaticBody2D& second)
{
	if ((!data.has_collision) ||
	    ((data.bodies[0] != &first) && (data.bodies[0] != &second)) ||
	    ((data.bodies[1] != &first) && (data.bodies[1] != &second)))
		return;
	
	float inv_mass_a = first.getMassInv();
	if (inv_mass_a == 0) return;

	if (data.bodies[1] == &first)
		data.swap();

	mth::Vec2 relative_velocity = first.getLinearVelocity();
	float velocity_along_normal = dot(relative_velocity, data.normal);
	
	if (velocity_along_normal < 0) return;

	const float SLOP = 0.15;
	const float BAUMGARTE = 0.15;
	const float MAX_BIAS = 20;

	float bias = 0;
	if (data.penetration_depth > SLOP)
	{
		bias = (BAUMGARTE/static_cast<float>(delta))*(data.penetration_depth - SLOP);
		if (bias > MAX_BIAS) bias = MAX_BIAS;
	}

	if (velocity_along_normal < -bias) return;

	float restitution;
	if (velocity_along_normal < 15)
		restitution = 0;
	else
	{
		float rest_a = first.getRestitution();
		float rest_b = second.getRestitution();
		restitution = (rest_a < rest_b) ? rest_a : rest_b;
	}
	
	float impulse_magnitude = -((1 + restitution)*velocity_along_normal + bias);
	impulse_magnitude /= inv_mass_a;

	mth::Vec2 impulse_v = data.normal*impulse_magnitude;
	
	if (inv_mass_a > 0)
		first.applyImpulse(impulse_v);
}

inline void resolveCollision(CollisionData& data, double delta, StaticBody2D& first, RigidBody2D& second)
{
	resolveCollision(data, delta, second, first);
}

inline void resolveCollision(CollisionData&, double, StaticBody2D&, StaticBody2D&) {}
inline void resolveCollision(CollisionData&, double, AreaBody2D&,   AreaBody2D&)   {}

inline void resolveCollision(CollisionData&, double, AreaBody2D&,   StaticBody2D&) {}
inline void resolveCollision(CollisionData&, double, StaticBody2D&, AreaBody2D&)   {}

inline void resolveCollision(CollisionData&, double, AreaBody2D&,   RigidBody2D&)  {}
inline void resolveCollision(CollisionData&, double, RigidBody2D&,  AreaBody2D&)   {}

} //namespace eng::phy::solvers::velocity

#endif //VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER