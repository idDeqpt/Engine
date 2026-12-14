#include "TextureImpl.hpp"

#include <Engine/Graphics/GL/TextureImpl.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>

#include <glad/ogl33.h>
#include <cstring>


namespace eng::gfx::gl::OpenGL33
{
	
namespace
{

static constexpr GLenum OPENGL_TEXTURE_FORMATS[][3] = { //{internal_format, format, type}
	{GL_RED,   GL_RED,   GL_UNSIGNED_BYTE},
	{GL_BLUE,  GL_BLUE,  GL_UNSIGNED_BYTE},
	{GL_GREEN, GL_GREEN, GL_UNSIGNED_BYTE},
	{GL_ALPHA, GL_ALPHA, GL_UNSIGNED_BYTE},

	{GL_RGB,    GL_RGB, GL_UNSIGNED_BYTE},
	{GL_SRGB,   GL_RGB, GL_UNSIGNED_BYTE},
	{GL_RGB32F, GL_RGB, GL_FLOAT},

	{GL_RGBA,       GL_RGBA, GL_UNSIGNED_BYTE},
	{GL_SRGB_ALPHA, GL_RGBA, GL_UNSIGNED_BYTE},
	{GL_RGBA32F,    GL_RGBA, GL_FLOAT},
};
static constexpr unsigned int OPENGL_TEXTURE_TYPE_SIZES[] = {
	sizeof(unsigned char),
	sizeof(unsigned char),
	sizeof(unsigned char),
	sizeof(unsigned char),
	
	sizeof(unsigned char),
	sizeof(unsigned char),
	sizeof(float),
	
	sizeof(unsigned char),
	sizeof(unsigned char),
	sizeof(float)
};


unsigned int ChannelEnumToChannelCount(eng::gfx::gl::PixelFormat channel)
{
	switch(channel)
	{
	case eng::gfx::gl::PixelFormat::RED:
	case eng::gfx::gl::PixelFormat::BLUE:
	case eng::gfx::gl::PixelFormat::GREEN:
	case eng::gfx::gl::PixelFormat::ALPHA:
		return 1; break;

	case eng::gfx::gl::PixelFormat::RGB:
	case eng::gfx::gl::PixelFormat::RGB32F:
		return 3; break;

	case eng::gfx::gl::PixelFormat::RGBA:
	case eng::gfx::gl::PixelFormat::RGBA32F:
		return 4; break;

	default: return 0; break;
	}
}

} //namespace


TextureImpl::TextureImpl():
	m_handle(0),
	gl::TextureImpl()
{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
}

TextureImpl::~TextureImpl()
{
	remove();
}


void TextureImpl::create(gl::PixelFormat pixel_format)
{
	remove();

	glGenTextures(1, &m_handle);

	glBindTexture(GL_TEXTURE_2D, m_handle);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_2D, 0);

	m_width  = 0;
	m_height = 0;
	m_format = pixel_format;
	m_has_mipmaps = false;

	setSmooth(false);
}

void TextureImpl::remove()
{
	if (m_handle)
	{
		glDeleteTextures(1, &m_handle);
		m_handle = 0;
	}
}


void TextureImpl::updateFilter()
{
	if (!m_handle) return;

	glBindTexture(GL_TEXTURE_2D, m_handle);
	if (m_is_smooth)
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_has_mipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	else
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_has_mipmaps ? GL_NEAREST_MIPMAP_NEAREST : GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}
	glBindTexture(GL_TEXTURE_2D, 0);

}

bool TextureImpl::setSmooth(bool flag)
{
	if (!m_handle) return false;
	m_is_smooth = flag;
	updateFilter();
	return true;
}

void TextureImpl::setFlip(bool flip_x, bool flip_y)
{
	m_flip_x = flip_x;
	m_flip_y = flip_y;
}

void TextureImpl::generateMipmaps()
{
	if (!m_handle || m_width == 0 || m_height == 0) return;

	glBindTexture(GL_TEXTURE_2D, m_handle);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);

	m_has_mipmaps = true;
	updateFilter();
}


bool TextureImpl::loadFromBuffer(const void* image_data, unsigned int width, unsigned int height)
{
	if ((image_data == nullptr) || !m_handle)
		return false;

	const int format_index = int(m_format);
	const GLenum internal_format = OPENGL_TEXTURE_FORMATS[format_index][0];
	const GLenum pixel_format    = OPENGL_TEXTURE_FORMATS[format_index][1];
	const GLenum pixel_type      = OPENGL_TEXTURE_FORMATS[format_index][2];

	glBindTexture(GL_TEXTURE_2D, m_handle);
	glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, pixel_format, pixel_type, image_data);
	glBindTexture(GL_TEXTURE_2D, 0);

	m_width  = width;
	m_height = height;
	return true;
}

bool TextureImpl::loadSubTexture(const void* subimage_data, int x, int y, unsigned int width, unsigned int height)
{
	if (!m_handle ||
		(subimage_data == nullptr) ||
		(x < 0) ||
		(y < 0) ||
		((x + width) > m_width) ||
		((y + height) > m_height))
		return false;

	const int format_index = int(m_format);
	const GLenum pixel_format = OPENGL_TEXTURE_FORMATS[format_index][1];
	const GLenum pixel_type   = OPENGL_TEXTURE_FORMATS[format_index][2];

	glBindTexture(GL_TEXTURE_2D, m_handle);
	glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, width, height, pixel_format, pixel_type, subimage_data);
	glBindTexture(GL_TEXTURE_2D, 0);

	return true;
}


bool TextureImpl::resize(unsigned int width, unsigned int height)
{
	if (!m_handle || width == 0 || height == 0)
		return false;

	if (width == m_width && height == m_height)
		return true;

	const int format_index = int(m_format);
	const GLenum internal_format = OPENGL_TEXTURE_FORMATS[format_index][0];
	const GLenum pixel_format    = OPENGL_TEXTURE_FORMATS[format_index][1];
	const GLenum pixel_type      = OPENGL_TEXTURE_FORMATS[format_index][2];

	if (m_width == 0 || m_height == 0)
	{
		glBindTexture(GL_TEXTURE_2D, m_handle);
		glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, pixel_format, pixel_type, nullptr);
		glBindTexture(GL_TEXTURE_2D, 0);

		m_width  = width;
		m_height = height;
		return true;
	}

	GLuint temp_texture = 0;
	glGenTextures(1, &temp_texture);
	glBindTexture(GL_TEXTURE_2D, temp_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, internal_format, m_width, m_height, 0, pixel_format, pixel_type, nullptr);
	glBindTexture(GL_TEXTURE_2D, 0);

	GLint prev_read_fbo = 0, prev_draw_fbo = 0;
	glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &prev_read_fbo);
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &prev_draw_fbo);

	GLuint fbos[2] = { 0, 0 };
	glGenFramebuffers(2, fbos);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, fbos[0]);
	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_handle, 0);

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbos[1]);
	glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, temp_texture, 0);

	glBlitFramebuffer(
		0, 0, m_width, m_height,
		0, 0, m_width, m_height,
		GL_COLOR_BUFFER_BIT, GL_NEAREST
	);

	glBindTexture(GL_TEXTURE_2D, m_handle);
	glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, pixel_format, pixel_type, nullptr);
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, fbos[1]);
	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, temp_texture, 0);

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbos[0]);
	glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_handle, 0);

	if (width > m_width || height > m_height)
	{
		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}

	const unsigned int copy_width  = (width  < m_width)  ? width  : m_width;
	const unsigned int copy_height = (height < m_height) ? height : m_height;

	glBlitFramebuffer(
		0, 0, copy_width, copy_height,
		0, 0, copy_width, copy_height,
		GL_COLOR_BUFFER_BIT, GL_NEAREST
	);

	glDeleteFramebuffers(2, fbos);
	glDeleteTextures(1, &temp_texture);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, prev_read_fbo);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, prev_draw_fbo);

	m_width  = width;
	m_height = height;

	return true;
}


bool TextureImpl::isTransparent()
{
	return ChannelEnumToChannelCount(m_format) > 3;
}

bool TextureImpl::getFlipX()
{
	return m_flip_x;
}

bool TextureImpl::getFlipY()
{
	return m_flip_y;
}

unsigned int TextureImpl::getWidth()
{
	return m_width;
}

unsigned int TextureImpl::getHeight()
{
	return m_height;
}

gl::PixelFormat TextureImpl::getPixelFormat()
{
	return m_format;
}

unsigned int TextureImpl::getNativeHandle()
{
	return m_handle;
}


void TextureImpl::bind()
{
	glBindTexture(GL_TEXTURE_2D, m_handle);
}

} //namespace eng::gfx::gl::OpenGL33