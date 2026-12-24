#ifndef SOLVERS_SIGNATURES_USING_HEADER
#define SOLVERS_SIGNATURES_USING_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>

namespace eng::phy::solvers
{

namespace collision  {using Signature = CollisionData(Collider2D&, Collider2D&);}
namespace position   {using Signature = void(CollisionData&, double);}
namespace velocity   {using Signature = void(CollisionData&, double, bool);}
namespace warm_start {using Signature = void(CollisionData&);}

} //namespace eng::phy::solvers

#endif //SOLVERS_SIGNATURES_USING_HEADER