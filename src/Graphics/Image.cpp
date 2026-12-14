#include <Engine/Graphics/Image.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>


namespace eng::gfx
{

Image::~Image()
{
	if (m_pixels) stbi_image_free(m_pixels);
}


bool Image::loadFromFile(std::initializer_list<std::string> paths)
{
	return loadFromFile(*paths.begin());
}

bool Image::loadFromFile(const std::string& path)
{
	if (m_pixels)
	{
		stbi_image_free(m_pixels);
		m_pixels = nullptr;
		m_width  = 0;
		m_height = 0;
	}

	int width, height, channels;
	m_pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
	if (!m_pixels)
	{
		m_last_error = Image::Error::FILE_NOT_FOUND;
		return false;
	}

	static constexpr gl::PixelFormat formats[] = {
		gl::PixelFormat::RED,
		gl::PixelFormat::RED,
		gl::PixelFormat::RED,
		gl::PixelFormat::RGB,
		gl::PixelFormat::RGBA
	};
	gl::PixelFormat format = formats[channels];

	m_width  = static_cast<unsigned int>(width);
	m_height = static_cast<unsigned int>(height);
	m_format = formats[channels];

	return true;
}


unsigned int Image::getWidth() const
{
	return m_width;
}

unsigned int Image::getHeight() const
{
	return m_height;
}

gl::PixelFormat Image::getPixelFormat() const
{
	return m_format;
}

const unsigned char* Image::getPixels() const
{
    return m_pixels;
}

int Image::getLastError()
{
    return m_last_error;
}

} //namespace eng::gfx