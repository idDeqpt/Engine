#ifndef STATIC_BODY_2D_CLASS_HEADER
#define STATIC_BODY_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>

namespace eng::phy
{
	class ENGINE_EXPORT StaticBody2D : public PhysicsBody2D {
		public: StaticBody2D(): PhysicsBody2D(std::in_place_type<StaticBody2D>) {}
	};
}

#endif //STATIC_BODY_2D_CLASS_HEADER