#ifndef AREA_BODY_2D_CLASS_HEADER
#define AREA_BODY_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>

namespace eng::phy
{
	class ENGINE_EXPORT AreaBody2D : public PhysicsBody2D {
		public: AreaBody2D(): PhysicsBody2D(std::in_place_type<AreaBody2D>) {}
	};
}

#endif //AREA_BODY_2D_CLASS_HEADER