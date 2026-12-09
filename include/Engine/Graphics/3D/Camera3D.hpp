#ifndef CAMERA_3D_CLASS_HEADER
#define CAMERA_3D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/Node3D.hpp>
#include <Engine/Math/Mat.hpp>

namespace eng::gfx
{
	class ENGINE_EXPORT Camera3D : public core::Node3D
	{
	public:
		Camera3D();

		void setOrtho(float left, float right, float bottom, float top, float near, float far);
		void setPerspective(float fovy, float aspect_ratio, float near, float far);

		mth::Mat4 getProjectionMatrix();
		mth::Mat4 getViewMatrix();
		mth::Mat4 getProjViewMatrix();

	protected:
		mth::Mat4 m_projection;
	};
}

#endif //CAMERA_3D_CLASS_HEADER