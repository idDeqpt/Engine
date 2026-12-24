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

} //namespace eng