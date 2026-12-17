#ifndef RIGID_BODY_2D_CLASS_HEADER
#define RIGID_BODY_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Math/Vec.hpp>

namespace eng::phy
{
	class ENGINE_EXPORT RigidBody2D : public PhysicsBody2D
	{
	public:
		RigidBody2D(): PhysicsBody2D(std::in_place_type<RigidBody2D>) {}

		void applyImpulse(mth::Vec2 impulse);
		void applyForce(mth::Vec2 force);

		void setMass(float mass);

		float getMass()    const {return m_mass;}
		float getMassInv() const {return m_mass_inv;}
		mth::Vec2 getLinearVelocity() const {return m_linear_velocity;}

		void integrateVel(double delta) override;
		void integratePos(double delta) override;

		void clearForces() override;

	protected:
		float m_mass = 1;
		float m_mass_inv = 1;
		float m_damping = 0.99;
		mth::Vec2 m_linear_velocity;
		mth::Vec2 m_accumulated_force;
	};
}

#endif //RIGID_BODY_2D_CLASS_HEADER