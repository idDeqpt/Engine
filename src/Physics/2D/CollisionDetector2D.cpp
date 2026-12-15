#include <Engine/Physics/2D/CollisionDetector2D.hpp>

#include <Engine/Physics/2D/CollisionData.hpp>
#include <vector>


namespace eng
{

const std::vector<phy::CollisionData>& phy::CollisionDetector2D::getCollisions() const
{
	return m_collisions_buffer;
}

} //namespace eng