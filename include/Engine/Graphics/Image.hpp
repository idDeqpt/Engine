#ifndef IMAGE_CLASS_HEADER
#define IMAGE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>
#include <Engine/Core/Resource.hpp>

#include <initializer_list>
#include <string>

namespace eng::gfx
{
	class ENGINE_EXPORT Image : public core::Resource
	{
	public:
		enum Error
		{
			NO_ERROR = 0,
			FILE_NOT_FOUND,
		};

		Image() = default;
		~Image();

		bool loadFromFile(std::initializer_list<std::string> paths) override;
		bool loadFromFile(const std::string& path);

		unsigned int getWidth() const;
		unsigned int getHeight() const;
		gl::PixelFormat getPixelFormat() const;
		const unsigned char* getPixels() const;

		int getLastError() override;

	protected:
		unsigned int m_width  = 0;
		unsigned int m_height = 0;
		gl::PixelFormat m_format = gl::PixelFormat::RED;
		unsigned char* m_pixels = nullptr;
	};
}

#endif //IMAGE_CLASS_HEADER