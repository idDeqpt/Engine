#ifndef RECTANGLE_COLLIDER_2D_CLASS_HEADER
#define RECTANGLE_COLLIDER_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/CircleCollider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Math/Vec.hpp>

#include <vector>

namespace eng::phy
{
	class ENGINE_EXPORT RectangleCollider2D : public Collider2D
	{
	public:
		RectangleCollider2D(): Collider2D(std::in_place_type<RectangleCollider2D>) {}

		void setSize(mth::Vec2 size);
		mth::Vec2 getSize()const {return m_size;}

		float computeInertia(float mass) const override {return mass*(m_size.x*m_size.x + m_size.y*m_size.y)/12.0;}

	protected:
		mth::Vec2 m_size = 1;

		void updateAABB() override;
	};
}

#endif //RECTANGLE_COLLIDER_2D_CLASS_HEADER