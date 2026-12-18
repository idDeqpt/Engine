#ifndef VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER
#define VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/AreaBody2D.hpp>
#include <Engine/Physics/2D/RigidBody2D.hpp>
#include <Engine/Physics/2D/StaticBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

#include <algorithm>
#include <cmath>

namespace eng::phy::solvers::velocity
{

inline void resolveCollision_RigidBody2D_RigidBody2D(CollisionData& data, double delta)
{
	if (!data.has_collision)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<RigidBody2D*>(data.bodies[1]));

	float inv_mass_a = first.getMassInv();
	float inv_mass_b = second.getMassInv();
	float inv_mass_sum = inv_mass_a + inv_mass_b;

	if (inv_mass_sum == 0) return;

	mth::Vec2 r_a = data.contact_point - first.getGlobalPosition();
	mth::Vec2 r_b = data.contact_point - second.getGlobalPosition();

	mth::Vec2 vel_a = first.getLinearVelocity()  + mth::cross(first.getAngularVelocity(),  r_a);
	mth::Vec2 vel_b = second.getLinearVelocity() + mth::cross(second.getAngularVelocity(), r_b);

	mth::Vec2 relative_velocity = vel_a - vel_b;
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

	float r_a_cross_n = mth::cross(r_a, data.normal);
	float r_b_cross_n = mth::cross(r_b, data.normal);
	float denom = inv_mass_a + inv_mass_b
				+ r_a_cross_n*r_a_cross_n*first.getInertiaInv()
				+ r_b_cross_n*r_b_cross_n*second.getInertiaInv();
	if (denom == 0) return;

	float j = -((1 + restitution)*velocity_along_normal + bias)/denom;
	mth::Vec2 impulse_n = data.normal*j;

	if (inv_mass_a > 0)
		first.applyImpulseAtPoint(impulse_n, data.contact_point);
	if (inv_mass_b > 0)
		second.applyImpulseAtPoint(-impulse_n, data.contact_point);

	vel_a = first.getLinearVelocity()  + mth::cross(first.getAngularVelocity(),  r_a);
	vel_b = second.getLinearVelocity() + mth::cross(second.getAngularVelocity(), r_b);
	relative_velocity = vel_a - vel_b;

	mth::Vec2 tangent = relative_velocity - data.normal*dot(relative_velocity, data.normal);
	float tangent_len_sq = dot(tangent, tangent);
	if (tangent_len_sq > 1e-8f)
	{
		tangent = tangent/std::sqrt(tangent_len_sq);

		float r_a_cross_t = mth::cross(r_a, tangent);
		float r_b_cross_t = mth::cross(r_b, tangent);
		float denom_t = inv_mass_a + inv_mass_b
					  + r_a_cross_t*r_a_cross_t*first.getInertiaInv()
					  + r_b_cross_t*r_b_cross_t*second.getInertiaInv();

		if (denom_t > 0)
		{
			float jt = -dot(relative_velocity, tangent)/denom_t;
			float mu = std::sqrt(first.getFriction()*second.getFriction());
			float max_friction = std::abs(j)*mu;
			jt = std::clamp(jt, -max_friction, max_friction);

			mth::Vec2 friction_impulse = tangent*jt;
			if (inv_mass_a > 0)
				first.applyImpulseAtPoint(friction_impulse, data.contact_point);
			if (inv_mass_b > 0)
				second.applyImpulseAtPoint(-friction_impulse, data.contact_point);
		}
	}
}

inline void resolveCollision_RigidBody2D_StaticBody2D(CollisionData& data, double delta)
{
	if (!data.has_collision)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<StaticBody2D*>(data.bodies[1]));

	float inv_mass_a = first.getMassInv();
	if (inv_mass_a == 0) return;

	mth::Vec2 r_a = data.contact_point - first.getGlobalPosition();

	mth::Vec2 relative_velocity = first.getLinearVelocity() + mth::cross(first.getAngularVelocity(), r_a);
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

	float r_a_cross_n = mth::cross(r_a, data.normal);
	float denom = inv_mass_a + r_a_cross_n*r_a_cross_n*first.getInertiaInv();
	if (denom == 0) return;

	float j = -((1 + restitution)*velocity_along_normal + bias)/denom;
	mth::Vec2 impulse_n = data.normal*j;

	if (inv_mass_a > 0)
		first.applyImpulseAtPoint(impulse_n, data.contact_point);

	relative_velocity = first.getLinearVelocity() + mth::cross(first.getAngularVelocity(), r_a);

	mth::Vec2 tangent = relative_velocity - data.normal*dot(relative_velocity, data.normal);
	float tangent_len_sq = dot(tangent, tangent);
	if (tangent_len_sq > 1e-8f)
	{
		tangent = tangent/std::sqrt(tangent_len_sq);

		float r_a_cross_t = mth::cross(r_a, tangent);
		float denom_t = inv_mass_a + r_a_cross_t*r_a_cross_t*first.getInertiaInv();

		if (denom_t > 0)
		{
			float jt = -dot(relative_velocity, tangent)/denom_t;
			float max_friction = std::abs(j)*first.getFriction();
			jt = std::clamp(jt, -max_friction, max_friction);

			mth::Vec2 friction_impulse = tangent*jt;
			if (inv_mass_a > 0)
				first.applyImpulseAtPoint(friction_impulse, data.contact_point);
		}
	}
}

inline void resolveCollision_StaticBody2D_RigidBody2D(CollisionData& data, double delta)
{
	data.swap();
	resolveCollision_RigidBody2D_StaticBody2D(data, delta);
}

inline void resolveCollision_AreaBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_AreaBody2D_RigidBody2D(CollisionData&, double) {}
inline void resolveCollision_AreaBody2D_StaticBody2D(CollisionData&, double) {}
inline void resolveCollision_RigidBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_StaticBody2D_AreaBody2D(CollisionData&, double) {}
inline void resolveCollision_StaticBody2D_StaticBody2D(CollisionData&, double) {}

} //namespace eng::phy::solvers::velocity

#endif //VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER