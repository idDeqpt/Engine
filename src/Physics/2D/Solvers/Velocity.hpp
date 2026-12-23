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

inline void warmStart_RigidBody2D_RigidBody2D(CollisionData& data)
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

inline void warmStart_RigidBody2D_StaticBody2D(CollisionData& data)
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

inline void warmStart_StaticBody2D_RigidBody2D(CollisionData& data)
{
	data.swap();
	warmStart_RigidBody2D_StaticBody2D(data);
	data.swap();
}

inline void warmStart_AreaBody2D_AreaBody2D(CollisionData&) {}
inline void warmStart_AreaBody2D_RigidBody2D(CollisionData&) {}
inline void warmStart_AreaBody2D_StaticBody2D(CollisionData&) {}
inline void warmStart_RigidBody2D_AreaBody2D(CollisionData&) {}
inline void warmStart_StaticBody2D_AreaBody2D(CollisionData&) {}
inline void warmStart_StaticBody2D_StaticBody2D(CollisionData&) {}


inline void resolveCollision_RigidBody2D_RigidBody2D(CollisionData& data, double delta, bool reverse_order)
{
	if (data.contacts_count == 0)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<RigidBody2D*>(data.bodies[1]));

	float inv_mass_a = first.getMassInv();
	float inv_mass_b = second.getMassInv();
	float inv_mass_sum = inv_mass_a + inv_mass_b;
	if (inv_mass_sum == 0) return;

	float inv_inertia_a = first.getInertiaInv();
	float inv_inertia_b = second.getInertiaInv();

	float mu = std::sqrt(first.getFriction()*second.getFriction());
	float rest_a = first.getRestitution();
	float rest_b = second.getRestitution();
	float base_restitution = (rest_a < rest_b) ? rest_a : rest_b;

	const float SLOP = 0.05;
	const float BAUMGARTE = 0.15;
	const float MAX_BIAS = 20;

	for (unsigned int idx = 0; idx < data.contacts_count; idx++)
	{
		unsigned int i = reverse_order ? (data.contacts_count - 1 - idx) : idx;
		CollisionData::ContactPoint& cp = data.contacts[i];

		mth::Vec2 r_a = cp.point - first.getGlobalPosition();
		mth::Vec2 r_b = cp.point - second.getGlobalPosition();

		{
			mth::Vec2 vel_a = first.getLinearVelocity()  + mth::cross(first.getAngularVelocity(),  r_a);
			mth::Vec2 vel_b = second.getLinearVelocity() + mth::cross(second.getAngularVelocity(), r_b);
			mth::Vec2 rel_vel = vel_a - vel_b;

			float vel_along_normal = dot(rel_vel, data.normal);

			float bias = 0;
			if (cp.penetration > SLOP)
			{
				bias = (BAUMGARTE/static_cast<float>(delta))*(cp.penetration - SLOP);
				if (bias > MAX_BIAS) bias = MAX_BIAS;
			}

			float r_a_cross_n = mth::cross(r_a, data.normal);
			float r_b_cross_n = mth::cross(r_b, data.normal);
			float denom_n = inv_mass_a + inv_mass_b
			              + r_a_cross_n*r_a_cross_n*inv_inertia_a
			              + r_b_cross_n*r_b_cross_n*inv_inertia_b;

			if (denom_n > 0)
			{
				if ((cp.normal_impulse == 0) && (vel_along_normal > 5))
					cp.bounce_velocity = base_restitution*vel_along_normal;

				float d_j = -(vel_along_normal + cp.bounce_velocity + bias)/denom_n;

				float new_j = std::min(cp.normal_impulse + d_j, 0.0f);
				d_j = new_j - cp.normal_impulse;
				cp.normal_impulse = new_j;

				mth::Vec2 impulse_n = data.normal*d_j;
				if (inv_mass_a > 0) first.applyImpulseAtPoint(impulse_n, cp.point);
				if (inv_mass_b > 0) second.applyImpulseAtPoint(-impulse_n, cp.point);
			}
		}

		{
			mth::Vec2 vel_a = first.getLinearVelocity()  + mth::cross(first.getAngularVelocity(),  r_a);
			mth::Vec2 vel_b = second.getLinearVelocity() + mth::cross(second.getAngularVelocity(), r_b);
			mth::Vec2 rel_vel = vel_a - vel_b;

			mth::Vec2 tangent(-data.normal.y, data.normal.x);

			float r_a_cross_t = mth::cross(r_a, tangent);
			float r_b_cross_t = mth::cross(r_b, tangent);
			float denom_t = inv_mass_sum
			              + r_a_cross_t*r_a_cross_t*inv_inertia_a
			              + r_b_cross_t*r_b_cross_t*inv_inertia_b;

			if (denom_t > 0)
			{
				float d_jt = -dot(rel_vel, tangent)/denom_t;

				float max_friction = std::abs(cp.normal_impulse)*mu;
				float new_jt = std::clamp(cp.tangent_impulse + d_jt, -max_friction, max_friction);
				d_jt = new_jt - cp.tangent_impulse;
				cp.tangent_impulse = new_jt;

				mth::Vec2 friction_impulse = tangent*d_jt;
				if (inv_mass_a > 0) first.applyImpulseAtPoint(friction_impulse, cp.point);
				if (inv_mass_b > 0) second.applyImpulseAtPoint(-friction_impulse, cp.point);
			}
		}
	}
}

inline void resolveCollision_RigidBody2D_StaticBody2D(CollisionData& data, double delta, bool reverse_order)
{
	if (data.contacts_count == 0)
		return;

	auto& first  = *(static_cast<RigidBody2D*>(data.bodies[0]));
	auto& second = *(static_cast<StaticBody2D*>(data.bodies[1]));

	float inv_mass_a = first.getMassInv();
	if (inv_mass_a == 0) return;

	float inv_inertia_a = first.getInertiaInv();

	float mu = std::sqrt(first.getFriction()*second.getFriction());
	float rest_a = first.getRestitution();
	float rest_b = second.getRestitution();
	float base_restitution = (rest_a < rest_b) ? rest_a : rest_b;

	const float SLOP = 0.05;
	const float BAUMGARTE = 0.15;
	const float MAX_BIAS = 20;

	for (unsigned int idx = 0; idx < data.contacts_count; idx++)
	{
		unsigned int i = reverse_order ? (data.contacts_count - 1 - idx) : idx;
		CollisionData::ContactPoint& cp = data.contacts[i];

		mth::Vec2 r_a = cp.point - first.getGlobalPosition();

		{
			mth::Vec2 vel_a = first.getLinearVelocity() + mth::cross(first.getAngularVelocity(), r_a);

			float vel_along_normal = dot(vel_a, data.normal);

			float bias = 0;
			if (cp.penetration > SLOP)
			{
				bias = (BAUMGARTE/static_cast<float>(delta))*(cp.penetration - SLOP);
				if (bias > MAX_BIAS) bias = MAX_BIAS;
			}

			float r_a_cross_n = mth::cross(r_a, data.normal);
			float denom_n = inv_mass_a + r_a_cross_n*r_a_cross_n*inv_inertia_a;

			if (denom_n > 0)
			{
				if ((cp.normal_impulse == 0) && (vel_along_normal > 5))
					cp.bounce_velocity = base_restitution*vel_along_normal;

				float d_j = -(vel_along_normal + cp.bounce_velocity + bias)/denom_n;

				float new_j = std::min(cp.normal_impulse + d_j, 0.0f);
				d_j = new_j - cp.normal_impulse;
				cp.normal_impulse = new_j;

				mth::Vec2 impulse_n = data.normal*d_j;
				if (inv_mass_a > 0) first.applyImpulseAtPoint(impulse_n, cp.point);
			}
		}

		{
			mth::Vec2 vel_a = first.getLinearVelocity() + mth::cross(first.getAngularVelocity(), r_a);

			mth::Vec2 tangent(-data.normal.y, data.normal.x);

			float r_a_cross_t = mth::cross(r_a, tangent);
			float denom_t = inv_mass_a + r_a_cross_t*r_a_cross_t*inv_inertia_a;

			if (denom_t > 0)
			{
				float d_jt = -dot(vel_a, tangent)/denom_t;

				float max_friction = std::abs(cp.normal_impulse)*mu;
				float new_jt = std::clamp(cp.tangent_impulse + d_jt, -max_friction, max_friction);
				d_jt = new_jt - cp.tangent_impulse;
				cp.tangent_impulse = new_jt;

				mth::Vec2 friction_impulse = tangent*d_jt;
				if (inv_mass_a > 0) first.applyImpulseAtPoint(friction_impulse, cp.point);
			}
		}
	}
}

inline void resolveCollision_StaticBody2D_RigidBody2D(CollisionData& data, double delta, bool reverse_order)
{
	data.swap();
	resolveCollision_RigidBody2D_StaticBody2D(data, delta, reverse_order);
	data.swap();
}

inline void resolveCollision_AreaBody2D_AreaBody2D(CollisionData&, double, bool) {}
inline void resolveCollision_AreaBody2D_RigidBody2D(CollisionData&, double, bool) {}
inline void resolveCollision_AreaBody2D_StaticBody2D(CollisionData&, double, bool) {}
inline void resolveCollision_RigidBody2D_AreaBody2D(CollisionData&, double, bool) {}
inline void resolveCollision_StaticBody2D_AreaBody2D(CollisionData&, double, bool) {}
inline void resolveCollision_StaticBody2D_StaticBody2D(CollisionData&, double, bool) {}

} //namespace eng::phy::solvers::velocity

#endif //VELOCITY_COLLISION_SOLVER_FUNCTIONS_HEADER