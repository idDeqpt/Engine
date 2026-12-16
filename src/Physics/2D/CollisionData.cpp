#include <Engine/Physics/2D/CollisionData.hpp>

#include <utility>


namespace eng::phy
{

void CollisionData::swap()
{
	normal = -normal;
	std::swap(colliders[0], colliders[1]);
	std::swap(bodies[0], bodies[1]);
}

CollisionData CollisionData::swapped() const
{
	CollisionData copy(*this);
	copy.normal = -normal;
	copy.colliders[0] = colliders[1];
	copy.colliders[1] = colliders[0];
	copy.bodies[0] = bodies[1];
	copy.bodies[1] = bodies[0];

	return copy;
}

} //namespace eng