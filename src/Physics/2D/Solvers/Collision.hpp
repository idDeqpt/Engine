#ifndef COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER
#define COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <algorithm>
#include <cmath>

namespace eng::phy::solvers::collision
{

inline CollisionData collide(CircleCollider2D& first, CircleCollider2D& second)
{
	CollisionData result;

	float radius1 = first.getRadius();
	float radius2 = second.getRadius();

	mth::Vec2 center1 = first.getAABB().getCenter();
	mth::Vec2 center2 = second.getAABB().getCenter();

	mth::Vec2 delta = center2 - center1;
	float distance_squared = delta.x*delta.x + delta.y*delta.y;
	float radius_sum = radius1 + radius2;

	if (distance_squared > (radius_sum*radius_sum))
	{
		result.has_collision = false;
		return result;
	}

	result.has_collision = true;
	result.colliders[0] = &first;
	result.colliders[1] = &second;

	float distance = std::sqrt(distance_squared);

	if (distance < 0.0001)
	{
		result.normal = mth::Vec2(1, 0);
		result.penetration_depth = radius_sum;
		result.contact_point = center1;
		return result;
	}

	result.normal = delta/distance;
	result.penetration_depth = radius_sum - distance;
	result.contact_point = center1 + result.normal*(radius1 - result.penetration_depth*0.5);

	return result;
}

inline CollisionData collide(RectangleCollider2D& first, CircleCollider2D& second)
{
	CollisionData result;

	float rect_angle = first.getGlobalRotation();
	float cos_r = std::cos(rect_angle);
	float sin_r = std::sin(rect_angle);
	mth::Vec2 rect_origin = first.getOrigin();
	mth::Vec2 rect_rotated_origin(
		rect_origin.x*cos_r - rect_origin.y*sin_r,
		rect_origin.x*sin_r + rect_origin.y*cos_r
	);
	mth::Vec2 rect_center = first.getGlobalPosition() + rect_rotated_origin;

	float circle_radius = second.getRadius();
	float circle_angle  = second.getGlobalRotation();
	float cos_c = std::cos(circle_angle);
	float sin_c = std::sin(circle_angle);
	mth::Vec2 circle_local_center = second.getOrigin();
	mth::Vec2 circle_rotated_center(
		circle_local_center.x*cos_c - circle_local_center.y*sin_c,
		circle_local_center.x*sin_c + circle_local_center.y*cos_c
	);
	mth::Vec2 circle_center = second.getGlobalPosition() + circle_rotated_center;

	mth::Vec2 delta = circle_center - rect_center;
	mth::Vec2 local_delta(
		 delta.x*cos_r + delta.y*sin_r,
		-delta.x*sin_r + delta.y*cos_r
	);

	mth::Vec2 half_size = first.getSize()*0.5;
	mth::Vec2 closest_local(
		std::max(-half_size.x, std::min(half_size.x, local_delta.x)),
		std::max(-half_size.y, std::min(half_size.y, local_delta.y))
	);

	mth::Vec2 closest_world(
		closest_local.x*cos_r - closest_local.y*sin_r,
		closest_local.x*sin_r + closest_local.y*cos_r
	);
	closest_world = closest_world + rect_center;

	mth::Vec2 diff = circle_center - closest_world;
	float distance_squared = diff.x*diff.x + diff.y*diff.y;
	if (distance_squared > circle_radius*circle_radius)
	{
		result.has_collision = false;
		return result;
	}

	result.has_collision = true;
	result.colliders[0] = &first;
	result.colliders[1] = &second;

	float distance = std::sqrt(distance_squared);
	if (distance < 0.0001)
	{
		float left_dist   = std::abs(half_size.x + local_delta.x);
		float right_dist  = std::abs(half_size.x - local_delta.x);
		float top_dist    = std::abs(half_size.y + local_delta.y);
		float bottom_dist = std::abs(half_size.y - local_delta.y);
		float min_dist = std::min({left_dist, right_dist, top_dist, bottom_dist});

		mth::Vec2 local_normal;
		if (min_dist == left_dist)
			local_normal = mth::Vec2(-1, 0);
		else if (min_dist == right_dist)
			local_normal = mth::Vec2(1, 0);
		else if (min_dist == top_dist)
			local_normal = mth::Vec2(0, -1);
		else
			local_normal = mth::Vec2(0, 1);

		result.normal.x = local_normal.x*cos_r - local_normal.y*sin_r;
		result.normal.y = local_normal.x*sin_r + local_normal.y*cos_r;
		result.penetration_depth = circle_radius + min_dist;
		result.contact_point = closest_world;

		return result;
	}

	result.normal = diff/distance;
	result.penetration_depth = circle_radius - distance;
	result.contact_point = closest_world;

	return result;
}

inline CollisionData collide(CircleCollider2D& first, RectangleCollider2D& second)
{
	auto data = collide(second, first);
	data.swap();
	return data;
}

inline CollisionData collide(RectangleCollider2D& first, RectangleCollider2D& second) {return {};}

} //namespace eng::phy::solvers::collision

#endif //COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER