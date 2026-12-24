#ifndef COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER
#define COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>

#include <algorithm>
#include <limits>
#include <cmath>
#include <array>

namespace eng::phy::solvers::collision
{

namespace detail
{

struct OBB2D
{
	mth::Vec2 center;
	mth::Vec2 half_size;
	mth::Vec2 axis_x;
	mth::Vec2 axis_y;
};

struct ClipVertex
{
	mth::Vec2 v;
};

inline OBB2D makeOBB(RectangleCollider2D& rect)
{
	float angle = rect.getGlobalRotation();
	float cos_a = std::cos(angle);
	float sin_a = std::sin(angle);

	mth::Vec2 axis_x(cos_a, sin_a);
	mth::Vec2 axis_y(-sin_a, cos_a);

	mth::Vec2 origin = rect.getOrigin();
	mth::Vec2 rotated_origin = axis_x*origin.x + axis_y*origin.y;

	return OBB2D{
		rect.getGlobalPosition() + rotated_origin,
		rect.getSize()*0.5,
		axis_x,
		axis_y
	};
}

inline void findIncidentEdge(std::array<ClipVertex, 2>& out, const OBB2D& inc, mth::Vec2 ref_normal)
{
	mth::Vec2 local_n(
		dot(ref_normal, inc.axis_x),
		dot(ref_normal, inc.axis_y)
	);

	mth::Vec2 v1;
	mth::Vec2 v2;

	if (std::abs(local_n.x) > std::abs(local_n.y))
	{
		if (local_n.x > 0)
		{
			v1 = mth::Vec2(inc.half_size.x, -inc.half_size.y);
			v2 = mth::Vec2(inc.half_size.x,  inc.half_size.y);
		}
		else
		{
			v1 = mth::Vec2(-inc.half_size.x,  inc.half_size.y);
			v2 = mth::Vec2(-inc.half_size.x, -inc.half_size.y);
		}
	}
	else
	{
		if (local_n.y > 0)
		{
			v1 = mth::Vec2( inc.half_size.x, inc.half_size.y);
			v2 = mth::Vec2(-inc.half_size.x, inc.half_size.y);
		}
		else
		{
			v1 = mth::Vec2(-inc.half_size.x, -inc.half_size.y);
			v2 = mth::Vec2( inc.half_size.x, -inc.half_size.y);
		}
	}

	out[0].v = inc.center + inc.axis_x*v1.x + inc.axis_y*v1.y;
	out[1].v = inc.center + inc.axis_x*v2.x + inc.axis_y*v2.y;
}

inline int clipSegmentToLine(std::array<ClipVertex, 2>& v_out, const std::array<ClipVertex, 2>& v_in, mth::Vec2 normal, float offset)
{
	int count = 0;
	float dist0 = dot(normal, v_in[0].v) - offset;
	float dist1 = dot(normal, v_in[1].v) - offset;

	if (dist0 <= 0) v_out[count++] = v_in[0];
	if (dist1 <= 0) v_out[count++] = v_in[1];

	if (dist0*dist1 < 0)
	{
		float t = dist0/(dist0 - dist1);
		v_out[count++].v = v_in[0].v + (v_in[1].v - v_in[0].v)*t;
	}

	return count;
}

} //namespace detail


inline CollisionData collide_CircleCollider2D_CircleCollider2D(Collider2D& f, Collider2D& s)
{
	auto& first  = *(static_cast<CircleCollider2D*>(&f));
	auto& second = *(static_cast<CircleCollider2D*>(&s));
	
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
		result.contacts_count = 0;
		return result;
	}

	result.contacts_count = 1;
	result.colliders[0] = &first;
	result.colliders[1] = &second;

	float distance = std::sqrt(distance_squared);

	if (distance < 0.0001)
	{
		result.normal = mth::Vec2(1, 0);
		result.penetration_depth = radius_sum;
		result.contacts[0].point = center1;
		result.contacts[0].penetration = result.penetration_depth;
		return result;
	}

	result.normal = delta/distance;
	result.penetration_depth = radius_sum - distance;
	result.contacts[0].point = center1 + result.normal*(radius1 - result.penetration_depth*0.5);
	result.contacts[0].penetration = result.penetration_depth;

	return result;
}

inline CollisionData collide_RectangleCollider2D_CircleCollider2D(Collider2D& f, Collider2D& s)
{
	auto& first  = *(static_cast<RectangleCollider2D*>(&f));
	auto& second = *(static_cast<CircleCollider2D*>(&s));
	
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
		result.contacts_count = 0;
		return result;
	}

	result.contacts_count = 1;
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
		result.contacts[0].point = closest_world;
		result.contacts[0].penetration = result.penetration_depth;

		return result;
	}

	result.normal = diff/distance;
	result.penetration_depth = circle_radius - distance;
	result.contacts[0].point = closest_world;
	result.contacts[0].penetration = result.penetration_depth;

	return result;
}

inline CollisionData collide_CircleCollider2D_RectangleCollider2D(Collider2D& f, Collider2D& s)
{
	auto data = collide_RectangleCollider2D_CircleCollider2D(s, f);
	data.swap();
	return data;
}

inline CollisionData collide_RectangleCollider2D_RectangleCollider2D(Collider2D& f, Collider2D& s)
{
	auto& first  = *(static_cast<RectangleCollider2D*>(&f));
	auto& second = *(static_cast<RectangleCollider2D*>(&s));

	CollisionData result;

	detail::OBB2D a = detail::makeOBB(first);
	detail::OBB2D b = detail::makeOBB(second);

	mth::Vec2 d = b.center - a.center;

	const mth::Vec2 axes[4] = {a.axis_x, a.axis_y, b.axis_x, b.axis_y};
	float min_overlap = std::numeric_limits<float>::max();
	int best_axis = -1;

	const float REL_TOL = 0.98;

	for (int i = 0; i < 4; i++)
	{
		mth::Vec2 axis = axes[i];
		float proj_a = a.half_size.x*std::abs(dot(axis, a.axis_x))
		             + a.half_size.y*std::abs(dot(axis, a.axis_y));
		float proj_b = b.half_size.x*std::abs(dot(axis, b.axis_x))
		             + b.half_size.y*std::abs(dot(axis, b.axis_y));
		float dist = std::abs(dot(d, axis));
		float overlap = proj_a + proj_b - dist;

		if (overlap < 0)
		{
			result.contacts_count = 0;
			return result;
		}

		bool better = (best_axis == -1)
		           || ((i < 2) ? (overlap < min_overlap) : (overlap < min_overlap*REL_TOL));
		if (better)
		{
			min_overlap = overlap;
			best_axis = i;
		}
	}

	mth::Vec2 normal = axes[best_axis];
	if (dot(d, normal) < 0)
		normal = -normal;

	const bool ref_is_a = (best_axis < 2);
	const detail::OBB2D& ref = ref_is_a ? a : b;
	const detail::OBB2D& inc = ref_is_a ? b : a;

	mth::Vec2 ref_normal = ref_is_a ? normal : -normal;
	mth::Vec2 side_normal;
	float ref_extent = 0;
	float side_extent = 0;

	if (best_axis == 0 || best_axis == 2)
	{
		side_normal = ref.axis_y;
		ref_extent  = ref.half_size.x;
		side_extent = ref.half_size.y;
	}
	else
	{
		side_normal = ref.axis_x;
		ref_extent  = ref.half_size.y;
		side_extent = ref.half_size.x;
	}

	std::array<detail::ClipVertex, 2> incident;
	detail::findIncidentEdge(incident, inc, -ref_normal);

	float side_center = dot(ref.center, side_normal);
	std::array<detail::ClipVertex, 2> clipped1;
	int count = detail::clipSegmentToLine(clipped1, incident, -side_normal, -side_center + side_extent);
	if (count < 2)
	{
		result.contacts_count = 0;
		return result;
	}

	std::array<detail::ClipVertex, 2> clipped2;
	count = detail::clipSegmentToLine(clipped2, clipped1, side_normal, side_center + side_extent);
	if (count < 2)
	{
		result.contacts_count = 0;
		return result;
	}

	float ref_face_offset = dot(ref.center, ref_normal) + ref_extent;

	result.colliders[0] = &first;
	result.colliders[1] = &second;
	result.normal = normal;
	result.penetration_depth = 0;
	result.contacts_count = 0;

	for (int i = 0; i < 2; i++)
	{
		float separation = dot(ref_normal, clipped2[i].v) - ref_face_offset;
		if (separation <= 0)
		{
			CollisionData::ContactPoint& cp = result.contacts[result.contacts_count++];
			cp.point = clipped2[i].v - ref_normal*(separation*0.5);
			cp.penetration = -separation;

			if (cp.penetration > result.penetration_depth)
				result.penetration_depth = cp.penetration;
		}
	}

	if (result.contacts_count == 0)
	{
		result.contacts_count = 0;
		return result;
	}

	return result;
}

} //namespace eng::phy::solvers::collision

#endif //COLLISION_COLLISION_SOLVER_FUNCTIONS_HEADER