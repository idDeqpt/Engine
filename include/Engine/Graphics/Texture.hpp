#ifndef TEXTURE_CLASS_HEADER
#define TEXTURE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/GL/TextureHandle.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>
#include <Engine/Core/Resource.hpp>
#include <Engine/Math/Vec.hpp>

#include <initializer_list>
#include <string>
#include <vector>

namespace eng::gfx
{
	class TexturePool;

	class ENGINE_EXPORT Texture : public core::Resource
	{
	public:
		enum Error
		{
			NO_ERROR = 0,
			FILE_NOT_FOUND,
		};

		Texture();
		~Texture();

		void create(gl::PixelFormat pixel_format);
		void remove();

		bool setSmooth(bool flag);
		void setFlip(bool flip_x, bool flip_y);
		void generateMipmaps();

		bool loadFromFile(std::initializer_list<std::string> paths) override;
		bool loadFromFile(const std::string& path);

		bool loadFromBuffer(void* image_data, unsigned int width, unsigned int height);
		bool loadSubTexture(void* subimage_data, mth::Vec2 position, unsigned int width, unsigned int height);

		bool resize(mth::Vec2 new_size);

		bool isTransparent() const;
		bool getFlipX() const;
		bool getFlipY() const;
		mth::Vec2 getSize() const;
		gl::PixelFormat getPixelFormat() const;
		gl::TextureHandle getTextureHandle() const;

		void bind() const;

		int getLastError() override;

	protected:
		gl::TextureHandle m_texture_handle;
		gl::TexturePool& m_texture_pool;
	};
}

#endif //TEXTURE_CLASS_HEADER