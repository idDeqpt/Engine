#ifndef DRAWABLE_CLASS_HEADER
#define DRAWABLE_CLASS_HEADER

#include <Engine/Export.hpp>

namespace eng::gfx
{
	class RenderTarget;
	class RenderStates;

	class ENGINE_EXPORT Drawable
	{
	public:
		Drawable() {m_visible = true;}
		virtual ~Drawable() = default;

		void setVisible(bool flag) {m_visible = flag;}
		bool isVisible() {return m_visible;}

		virtual void draw(RenderTarget* target, const RenderStates& states) = 0;

	protected:
		bool m_visible;
	};
}

#endif //DRAWABLE_CLASS_HEADER