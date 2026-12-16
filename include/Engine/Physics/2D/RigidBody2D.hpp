#ifndef RIGID_BODY_2D_CLASS_HEADER
#define RIGID_BODY_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Math/Vec.hpp>

namespace eng::phy
{
	class StaticBody2D;
	
	class ENGINE_EXPORT RigidBody2D : public PhysicsBody2D
	{
	public:
		RigidBody2D();

		void applyImpulse(mth::Vec2 impulse);
		void applyForce(mth::Vec2 force);

		void setMass(float mass);

		float getMass();
		float getMassInv();

		mth::Vec2 getLinearVelocity();

		void integrateVel(double delta) override;
		void integratePos(double delta) override;

		void clearForces() override;

		void resolveCollisionVelWith(const CollisionData& data, double delta, PhysicsBody2D& other) override;
		void resolveCollisionVelWithRigid(const CollisionData& data, double delta, RigidBody2D& other) override;
		void resolveCollisionVelWithStatic(const CollisionData& data, double delta, StaticBody2D& other) override;

		void resolveCollisionPosWith(const CollisionData& data, float iter_ratio, PhysicsBody2D& other) override;
		void resolveCollisionPosWithRigid(const CollisionData& data, float iter_ratio, RigidBody2D& other) override;
		void resolveCollisionPosWithStatic(const CollisionData& data, float iter_ratio, StaticBody2D& other) override;

	protected:
		float m_mass, m_mass_inv;
		float m_damping;
		mth::Vec2 m_linear_velocity;
		mth::Vec2 m_accumulated_force;
	};
}

#endif //RIGID_BODY_2D_CLASS_HEADER