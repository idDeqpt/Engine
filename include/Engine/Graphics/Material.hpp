#ifndef MATERIAL_CLASS_HEADER
#define MATERIAL_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/Texture.hpp>

namespace eng::gfx
{
	struct ENGINE_EXPORT Material
	{
		Texture* albedo;
		Texture* normal;
		Texture* metallic;
		Texture* roughness;
		Texture* height;
		Texture* ao;
		Texture* emission;

		Material();
		Material(Texture* albedo, Texture* normal, Texture* metallic, Texture* roughness, Texture* height, Texture* ao, Texture* emission);
	};
}

#endif //MATERIAL_CLASS_HEADER