#ifndef CIRCLE_COLLIDER_2D_CLASS_HEADER
#define CIRCLE_COLLIDER_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/RectangleCollider2D.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>

namespace eng::phy
{
	class ENGINE_EXPORT CircleCollider2D : public Collider2D
	{
	public:
		CircleCollider2D(): Collider2D(std::in_place_type<CircleCollider2D>) {}

		void setRadius(float radius);
		float getRadius() const {return m_radius;}

		float computeInertia(float mass) const override {return 0.5*mass*m_radius*m_radius;}

	protected:
		float m_radius = 1;

		void updateAABB() override;
	};
}

#endif //CIRCLE_COLLIDER_2D_CLASS_HEADER