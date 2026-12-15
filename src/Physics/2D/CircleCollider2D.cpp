#include <Engine/Physics/2D/CircleCollider2D.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Core/Logger.hpp>

#include <cmath>


namespace eng
{

phy::CircleCollider2D::CircleCollider2D():
	m_radius(1),
	phy::Collider2D() {}


void phy::CircleCollider2D::setRadius(float radius)
{
	m_radius = radius;
	m_aabb_need_update = true;
}

float phy::CircleCollider2D::getRadius()
{
	return m_radius;
}


phy::Collider2D::AABB phy::CircleCollider2D::getAABB()
{
	updateAABB();
	return m_cached_aabb;
}


phy::CollisionData phy::CircleCollider2D::collideWith(Collider2D& other)
{
	std::unique_lock<std::mutex> lock1(m_aabb_mutex, std::defer_lock);
    std::unique_lock<std::mutex> lock2(other.getMutex(), std::defer_lock);
    std::lock(lock1, lock2);
    
	CollisionData data = other.collideWithCircle(*this);
	if (data.colliders[0] == this) 
		return data;
	return data.swapped();
}

phy::CollisionData phy::CircleCollider2D::collideWithCircle(CircleCollider2D& other)
{
	CollisionData result;

	float radius1 = getRadius();
	float radius2 = other.getRadius();
	
	mth::Vec2 center1 = getAABB().getCenter();
	mth::Vec2 center2 = other.getAABB().getCenter();

	mth::Vec2 delta = center2 - center1;
	float distance_squared = delta.x*delta.x + delta.y*delta.y;
	float radius_sum = radius1 + radius2;
	
	if (distance_squared > (radius_sum*radius_sum))
	{
		result.has_collision = false;
		return result;
	}
	
	result.has_collision = true;
	result.colliders[0] = this;
	result.colliders[1] = &other;
	
	float distance = std::sqrt(distance_squared);
	
	if (distance < 0.0001f)
	{
		result.normal = mth::Vec2(1.0f, 0.0f);
		result.penetration_depth = radius_sum;
		result.contact_point = center1;
		return result;
	}
	
	result.normal = delta / distance;
	result.penetration_depth = radius_sum - distance;
	
	result.contact_point = center1 + result.normal*radius_sum*0.5;
	
	return result;
}

phy::CollisionData phy::CircleCollider2D::collideWithRectangle(RectangleCollider2D& other)
{
	return other.collideWithCircle(*this);
}


void phy::CircleCollider2D::updateAABB()
{
	if (m_aabb_need_update.load())
	{
		std::lock_guard<std::mutex> lock(m_aabb_mutex);
		if (m_aabb_need_update.load())
		{
			mth::Vec2 local_center = getOrigin();
			mth::Vec2 global_center = getGlobalPosition();
			if ((local_center.x != 0) || (local_center.y != 0))
			{
				float cos = std::cos(getGlobalRotation());
				float sin = std::sin(getGlobalRotation());
				mth::Vec2 rotated_center = mth::Vec2(local_center.x*cos - local_center.y*sin, local_center.x*sin + local_center.y*cos);
				global_center += rotated_center;
			}
			m_cached_aabb = AABB(global_center - m_radius, global_center + m_radius);
			m_aabb_need_update = false;
		}
	}
}

} //namespace eng