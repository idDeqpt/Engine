#ifndef SPRITE_2D_CLASS_HEADER
#define SPRITE_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/2D/CanvasItem.hpp>

namespace eng::gfx
{
	class Texture;

	class ENGINE_EXPORT Sprite2D : public CanvasItem
	{
	public:
		enum class Type
		{
			RECTANGLE,
			CIRCLE,
			CUSTOM,
		};

		Sprite2D();

		void setTexture(Texture* new_texture) override;
	};
}

#endif //SPRITE_2D_CLASS_HEADER