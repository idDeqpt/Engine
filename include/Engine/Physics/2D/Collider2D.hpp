#ifndef COLLIDER_2D_CLASS_HEADER
#define COLLIDER_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/Node2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Math/Vec.hpp>

#include <atomic>
#include <mutex>

namespace eng::phy
{
	class CircleCollider2D;
	class RectangleCollider2D;

	class ENGINE_EXPORT Collider2D : public core::Node2D
	{
	public:
		class AABB
		{
		public:
			AABB() = default;
			AABB(mth::Vec2 min, mth::Vec2 max);
			
			void expand(const AABB& other);

			void set(mth::Vec2 new_min, mth::Vec2 new_max);

			mth::Vec2 getMin() const;
			mth::Vec2 getMax() const;
			mth::Vec2 getCenter() const;

			bool checkCollision(const AABB& other) const;

		protected:
			mth::Vec2 m_min, m_max;
			mth::Vec2 m_center;
		};

		Collider2D() : core::Node2D() {}
		virtual ~Collider2D() = default;
		
		std::mutex& getMutex() {return m_aabb_mutex;}

		virtual AABB getAABB() = 0;
		void invalidateAABB() {m_aabb_need_update = true;}

		virtual CollisionData collideWith(Collider2D& other) = 0;
		virtual CollisionData collideWithCircle(CircleCollider2D& other) = 0;
		virtual CollisionData collideWithRectangle(RectangleCollider2D& other) = 0;

	protected:
		std::atomic<bool> m_aabb_need_update = true;
		AABB m_cached_aabb;
		std::mutex m_aabb_mutex;

		virtual void updateAABB() = 0;

		void computeTransform() override;
	};

	inline bool Collider2D::AABB::checkCollision(const AABB& other) const
	{
		if (m_max.x < other.m_min.x || other.m_max.x < m_min.x)
			return false;
		
		if (m_max.y < other.m_min.y || other.m_max.y < m_min.y)
			return false;
		
		return true;
	}
}

#endif //COLLIDER_2D_CLASS_HEADER