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


void RigidBody2D::setMass(float mass)
{
	m_mass = mass;
	m_mass_inv = (mass > 0) ? 1.0/mass : 0;
}


void RigidBody2D::integrateVel(double delta)
{
	if ((delta <= 0) || (m_mass == 0)) return;

	mth::Vec2 acceleration = m_accumulated_force/m_mass;
	
	m_linear_velocity += acceleration*delta;
	m_linear_velocity = m_linear_velocity/(1 + m_damping*delta);
}

void RigidBody2D::integratePos(double delta)
{
	if ((delta <= 0) || (m_mass == 0)) return;

	move(m_linear_velocity*delta);
}


void RigidBody2D::clearForces()
{
	m_accumulated_force = mth::Vec2(0);
}

} //namespace eng::phy
