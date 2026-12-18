#ifndef COLLIDER_2D_CLASS_HEADER
#define COLLIDER_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/Node2D.hpp>
#include <Engine/Core/TypeIdRegistry.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Math/Vec.hpp>

namespace eng::phy
{
	class CircleCollider2D;
	class RectangleCollider2D;

	class ENGINE_EXPORT Collider2D : public core::Node2D, public core::TypedObjectTemplate<Collider2D>
	{
	public:
		class AABB
		{
		public:
			AABB() = default;
			AABB(mth::Vec2 min, mth::Vec2 max);
			
			void set(mth::Vec2 new_min, mth::Vec2 new_max);
			void expand(const AABB& other);

			mth::Vec2 getMin() const {return m_min;}
			mth::Vec2 getMax() const {return m_max;}
			mth::Vec2 getCenter() const {return m_center;}
			float getPerimeter() const
			{
				float wx = m_max.x - m_min.x;
				float wy = m_max.y - m_min.y;
				return 2*(wx + wy);
			}

			bool contains(const AABB& other) const
			{
				return (m_min.x <= other.m_min.x) && (m_min.y <= other.m_min.y) &&
				       (m_max.x >= other.m_max.x) && (m_max.y >= other.m_max.y);
			}

			bool checkCollision(const AABB& other) const
			{
				if (m_max.x < other.m_min.x || other.m_max.x < m_min.x)
					return false;
				
				if (m_max.y < other.m_min.y || other.m_max.y < m_min.y)
					return false;
				
				return true;
			}

		protected:
			mth::Vec2 m_min, m_max;
			mth::Vec2 m_center;
		};

		template<typename Derived>
		explicit Collider2D(std::in_place_type_t<Derived> tag) noexcept:
			core::TypedObjectTemplate<Collider2D>(tag)
		{}
		virtual ~Collider2D() = default;

		const AABB& getAABB()
		{
			if (m_aabb_need_update)
			{
				updateAABB();
				m_aabb_need_update = false;
			}
			return m_cached_aabb;
		}
		void invalidateAABB() {m_aabb_need_update = true;}

		virtual float computeInertia(float mass) const = 0;

	protected:
		bool m_aabb_need_update = true;
		AABB m_cached_aabb;

		virtual void updateAABB() = 0;

		void computeTransform() override;
	};
}

#endif //COLLIDER_2D_CLASS_HEADER