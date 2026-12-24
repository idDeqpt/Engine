#ifndef SOLVERS_SIGNATURES_USING_HEADER
#define SOLVERS_SIGNATURES_USING_HEADER

#include <Engine/Math/Vec.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>

namespace eng::phy::solvers
{

namespace collision  {using Signature = CollisionData(Collider2D& first, Collider2D& second);}
namespace position   {using Signature = void(CollisionData& data, double iter_ratio, double allowed_penetartion);}
namespace velocity   {using Signature = void(CollisionData& data, double delta,      double allowed_penetartion, bool reverse_order);}
namespace warm_start {using Signature = void(CollisionData& data);}

} //namespace eng::phy::solvers

#endif //SOLVERS_SIGNATURES_USING_HEADER