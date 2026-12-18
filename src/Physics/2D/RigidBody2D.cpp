#include <Engine/Physics/2D/RigidBody2D.hpp>

#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Math/Vec.hpp>


namespace eng::phy
{

void RigidBody2D::applyImpulse(mth::Vec2 impulse)
{
	m_linear_velocity += impulse*m_mass_inv;
}

void RigidBody2D::applyForce(mth::Vec2 force)
{
	m_accumulated_force += force;
}


void RigidBody2D::applyTorque(float torque)
{
	m_accumulated_torque += torque;
}

void RigidBody2D::applyAngularImpulse(float impulse)
{
	m_angular_velocity += impulse*m_inertia_inv;
}

void RigidBody2D::applyImpulseAtPoint(mth::Vec2 impulse, mth::Vec2 world_point)
{
	m_linear_velocity += impulse*m_mass_inv;
	mth::Vec2 r = world_point - getGlobalPosition();
	m_angular_velocity += mth::cross(r, impulse)*m_inertia_inv;
}


void RigidBody2D::setMass(float mass)
{
	m_mass = mass;
	m_mass_inv = (mass > 0) ? 1.0/mass : 0;
	updateInertia();
}

void RigidBody2D::setInertia(float inertia)
{
	m_inertia = inertia;
	m_inertia_inv = (inertia > 0) ? 1/inertia : 0;
}


void RigidBody2D::integrateVel(double delta)
{
	if ((delta <= 0) || (m_mass == 0)) return;

	mth::Vec2 acceleration = m_accumulated_force*m_mass_inv;
	m_linear_velocity += acceleration*delta;
	m_linear_velocity  = m_linear_velocity/(1 + m_damping*delta);

	float angular_accel = m_accumulated_torque*m_inertia_inv;
	m_angular_velocity += angular_accel*delta;
	m_angular_velocity = m_angular_velocity/(1 + m_angular_damping*delta);
}

void RigidBody2D::integratePos(double delta)
{
	if ((delta <= 0) || (m_mass == 0)) return;

	move(m_linear_velocity*delta);
	rotate(m_angular_velocity*delta);
}


void RigidBody2D::clearForces()
{
	m_accumulated_force = mth::Vec2(0);
	m_accumulated_torque = 0;
}

} //namespace eng::phy
