#include <Engine/Graphics/Material.hpp>

#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>

#include <memory>

namespace eng::gfx
{

namespace
{
	struct DefaultMaterial
	{
	public:
		unsigned int materials_count = 0;
		std::unique_ptr<Texture> albedo;
		std::unique_ptr<Texture> normal;
		std::unique_ptr<Texture> metallic;
		std::unique_ptr<Texture> roughness;
		std::unique_ptr<Texture> height;
		std::unique_ptr<Texture> ao;
		std::unique_ptr<Texture> emission;

		void init()
		{
			if (materials_count++ > 0) return;

			auto createTex = [](std::unique_ptr<Texture>& tex, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
			{
				unsigned char data[] = {r, g, b, a};
				tex = std::make_unique<Texture>();
				tex->create(gl::PixelFormat::RGBA);
				tex->loadFromBuffer(data, 1, 1);
			};

			createTex(albedo,    255, 255, 255, 255);
			createTex(normal,    128, 128, 255, 255);
			createTex(metallic,  0,   0,   0,   255);
			createTex(roughness, 128, 128, 128, 255);
			createTex(height,    0,   0,   0,   255);
			createTex(ao,        255, 255, 255, 255);
			createTex(emission,  0,   0,   0,   255);
		}

		void release()
		{
			if (--materials_count > 0) return;

			albedo.reset();
			normal.reset();
			metallic.reset();
			roughness.reset();
			height.reset();
			ao.reset();
			emission.reset();
		}
	} default_material;
} //namespace

Material::Material()
{
	default_material.init();
}

Material::~Material()
{
	default_material.release();
}

Material::Material(const Material& other):
	albedo(other.albedo), normal(other.normal), metallic(other.metallic),
	roughness(other.roughness), height(other.height), ao(other.ao), emission(other.emission)
{
	default_material.init();
}

Material& Material::operator=(const Material& other)
{
	if (this != &other)
	{
		albedo    = other.albedo;
		normal    = other.normal;
		metallic  = other.metallic;
		roughness = other.roughness;
		height    = other.height;
		ao        = other.ao;
		emission  = other.emission;
	}
	return *this;
}


void Material::bind(Shader& shader)
{
	shader.use();

	auto* api = gl::Api::getInstance();

	unsigned int i = 0;
	#define BIND_TEXTURE(name, str)\
	{\
		api->setActiveTexture(i);\
		if (name) name->bind();\
		else default_material.name->bind();\
		shader.setUniform(str, static_cast<int>(i++));\
	}

	BIND_TEXTURE(albedo,    "uAlbedoTex");
	BIND_TEXTURE(normal,    "uNormalTex");
	BIND_TEXTURE(metallic,  "uMetallicTex");
	BIND_TEXTURE(roughness, "uRoughnessTex");
	BIND_TEXTURE(height,    "uHeightTex");
	BIND_TEXTURE(ao,        "uAoTex");
	BIND_TEXTURE(emission,  "uEmissionTex");

	#undef BIND_TEXTURE
}

} //namespace eng::gfx