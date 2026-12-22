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

		void applyTorque(float torque);
		void applyAngularImpulse(float impulse);
		void applyImpulseAtPoint(mth::Vec2 impulse, mth::Vec2 world_point);

		
		void setMass(float mass);
		void setInertia(float inertia);
		void setFriction(float f) {m_friction = f;}
		void setDamping(float d)        {m_damping = d;}
		void setAngularDamping(float d) {m_angular_damping = d;}

		float getMass()    const {return m_mass;}
		float getMassInv() const {return m_mass_inv;}
		float getInertia()    const {return m_inertia;}
		float getInertiaInv() const {return m_inertia_inv;}
		float getFriction()   const {return m_friction;}

		mth::Vec2 getLinearVelocity() const {return m_linear_velocity;}
		float getAngularVelocity()    const {return m_angular_velocity;}

		void integrateVel(double delta) override;
		void integratePos(double delta) override;

		void clearForces() override;

	protected:
		float m_mass = 1;
		float m_mass_inv = 1;
		float m_damping = 0.99;
		float m_inertia = 1;
		float m_inertia_inv = 1;
		float m_angular_damping = 0.99;
		float m_friction = 0.4;
		mth::Vec2 m_linear_velocity;
		mth::Vec2 m_accumulated_force;
		float m_angular_velocity = 0;
		float m_accumulated_torque = 0;

		void onColliderChanged() override
		{
			updateInertia();
		}

		void updateInertia()
		{
			if (m_collider)
				setInertia(m_collider->computeInertia(m_mass));
		}
	};
}

#endif //RIGID_BODY_2D_CLASS_HEADER