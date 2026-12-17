#include <Engine/Physics/2D/CircleCollider2D.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Core/Logger.hpp>

#include <cmath>


namespace eng::phy
{

void CircleCollider2D::setRadius(float radius)
{
	m_radius = radius;
	m_aabb_need_update = true;
}


Collider2D::AABB CircleCollider2D::getAABB()
{
	updateAABB();
	return m_cached_aabb;
}


void CircleCollider2D::updateAABB()
{
	if (m_aabb_need_update)
	{
		mth::Vec2 global_center;
		const mth::Vec2& pos = getPosition();

		if (m_nearest_2d && (pos.x == 0) && (pos.y == 0))
			global_center = m_nearest_2d->getGlobalPosition();
		else
		{
			mth::Vec2 local_center = getOrigin();
			global_center = getGlobalPosition();
			if ((local_center.x != 0) || (local_center.y != 0))
			{
				float rot = getGlobalRotation();
				float cos = std::cos(rot);
				float sin = std::sin(rot);
				global_center.x += local_center.x*cos - local_center.y*sin;
				global_center.y += local_center.x*sin + local_center.y*cos;
			}
		}

		m_cached_aabb = AABB(global_center - m_radius, global_center + m_radius);
		m_aabb_need_update = false;
	}
}

} //namespace eng::phy