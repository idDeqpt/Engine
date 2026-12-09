#ifndef TRANSFORM_3_CLASS_HEADER
#define TRANSFORM_3_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Math/Mat.hpp>
#include <Engine/Math/Vec.hpp>
#include <Engine/Math/Quaternion.hpp>

namespace eng::mth
{
	class ENGINE_EXPORT Transform3
	{
	public:
		Transform3();
		Transform3(const Mat4& mat);
		Transform3(const Transform3& transform);

		void translate(const Vec3& vec);
		void scale(const Vec3& vec);
		void rotate(const Vec3& vec, float angle); //radians
		void rotate(const Quaternion& quat);

		Mat4 getMatrix() const;

	protected:
		Mat4 m_matrix;
	};
}

#endif //TRANSFORM_3_CLASS_HEADER