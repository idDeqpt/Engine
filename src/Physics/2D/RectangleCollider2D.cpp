#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>


namespace eng::phy
{

void RectangleCollider2D::setSize(mth::Vec2 size)
{
	m_size = size;
	m_aabb_need_update = true;
}


void RectangleCollider2D::updateAABB()
{
	mth::Vec2 local_points[4] = {
		mth::Vec2(-m_size.x*0.5, -m_size.y*0.5),
		mth::Vec2( m_size.x*0.5, -m_size.y*0.5),
		mth::Vec2( m_size.x*0.5,  m_size.y*0.5),
		mth::Vec2(-m_size.x*0.5,  m_size.y*0.5)
	};
	
	mth::Vec2 global_points[4];
	for (int i = 0; i < 4; i++)
	{
		mth::Vec3 point(local_points[i].x, local_points[i].y, 1.0);
		mth::Vec3 transformed = getGlobalTransform().getMatrix()*point;
		global_points[i] = mth::Vec2(transformed.x, transformed.y);
	}
	
	mth::Vec2 min = global_points[0];
	mth::Vec2 max = global_points[0];
	
	for (int i = 1; i < 4; i++)
	{
		min.x = std::min(min.x, global_points[i].x);
		min.y = std::min(min.y, global_points[i].y);
		max.x = std::max(max.x, global_points[i].x);
		max.y = std::max(max.y, global_points[i].y);
	}
	
	m_cached_aabb = {min, max};
}

} //namespace eng::phy