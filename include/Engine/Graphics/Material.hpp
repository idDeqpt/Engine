#ifndef MATERIAL_CLASS_HEADER
#define MATERIAL_CLASS_HEADER

#include <Engine/Export.hpp>

namespace eng::gfx
{
	class Shader;
	class Texture;

	struct ENGINE_EXPORT Material
	{
		Texture* albedo    = nullptr;
		Texture* normal    = nullptr;
		Texture* metallic  = nullptr;
		Texture* roughness = nullptr;
		Texture* height    = nullptr;
		Texture* ao        = nullptr;
		Texture* emission  = nullptr;

		Material();
		~Material();

		Material(const Material& other);
		Material& operator=(const Material& other);

		Material(Material&& other) noexcept = default;
		Material& operator=(Material&& other) noexcept = default;

		void bind(Shader& shader);
	};
}

#endif //MATERIAL_CLASS_HEADER