#ifndef CAMERA_2D_CLASS_HEADER
#define CAMERA_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Core/Node2D.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Math/Mat.hpp>

namespace eng::gfx
{
	class ENGINE_EXPORT Camera2D : public core::Node2D
	{
	public:
		Camera2D();

		void setSize(mth::Vec2 new_size);
		void setRect(const float& left, const float& right, const float& bottom, const float& top);
		void setPerspective(mth::Vec2 perspective);

		mth::Mat3 getProjectionMatrix();
		mth::Mat3 getViewMatrix();
		mth::Mat3 getProjViewMatrix();

		mth::Vec2 convertTargetPoint(mth::Vec2 point, const RenderTarget& rt);

	protected:
		mth::Vec2 m_perspective;
		mth::Mat3 m_projection;
	};
}

#endif //CAMERA_2D_CLASS_HEADER