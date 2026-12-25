#include "Api.hpp"

namespace eng::gfx::gl::OpenGL33
{

bool Api::isAvailable()
{
	#ifdef USE_OPENGL_3_3
	return true;
	#endif
	return false;
}

gl::Api::Type Api::getType()
{
	return gl::Api::Type::OPENGL_3_3;
}

} //namespace eng::gfx::gl::OpenGL33


#ifdef USE_OPENGL_3_3

#include <memory>

#define GLAD_GL_IMPLEMENTATION
#include <glad/ogl33.h>

#include "ShaderCompiler.hpp"
#include "ArrayBuffer.hpp"
#include "FrameBuffer.hpp"
#include "Shader.hpp"
#include "TextureImpl.hpp"

namespace eng::gfx::gl::OpenGL33
{
	
namespace
{

GLenum depthFunctionToGlDepthFunction(const eng::gfx::gl::DepthFunction& func)
{
	switch (func)
	{
		case eng::gfx::gl::DepthFunction::NEVER:
			return GL_NEVER;
		case eng::gfx::gl::DepthFunction::LESS:
			return GL_LESS;
		case eng::gfx::gl::DepthFunction::EQUAL:
			return GL_EQUAL;
		case eng::gfx::gl::DepthFunction::LEQUAL:
			return GL_LEQUAL;
		case eng::gfx::gl::DepthFunction::GREATER:
			return GL_GREATER;
		case eng::gfx::gl::DepthFunction::NOTEQUAL:
			return GL_NOTEQUAL;
		case eng::gfx::gl::DepthFunction::GEQUAL:
			return GL_GEQUAL;
		case eng::gfx::gl::DepthFunction::ALWAYS:
			return GL_ALWAYS;
	}
	return GL_INVALID_ENUM;
}

GLenum blendFactorToGlBlendFactor(const eng::gfx::gl::BlendFactor& factor)
{
	switch (factor)
	{
		case eng::gfx::gl::BlendFactor::ZERO:
			return GL_ZERO;
		case eng::gfx::gl::BlendFactor::ONE:
			return GL_ONE;
		case eng::gfx::gl::BlendFactor::SRC_COLOR:
			return GL_SRC_COLOR;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_SRC_COLOR:
			return GL_ONE_MINUS_SRC_COLOR;
		case eng::gfx::gl::BlendFactor::DST_COLOR:
			return GL_DST_COLOR;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_DST_COLOR:
			return GL_ONE_MINUS_DST_COLOR;
		case eng::gfx::gl::BlendFactor::SRC_ALPHA:
			return GL_SRC_ALPHA;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_SRC_ALPHA:
			return GL_ONE_MINUS_SRC_ALPHA;
		case eng::gfx::gl::BlendFactor::DST_ALPHA:
			return GL_DST_ALPHA;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_DST_ALPHA:
			return GL_ONE_MINUS_DST_ALPHA;
		case eng::gfx::gl::BlendFactor::CONSTANT_COLOR:
			return GL_CONSTANT_COLOR;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_CONSTANT_COLOR:
			return GL_ONE_MINUS_CONSTANT_COLOR;
		case eng::gfx::gl::BlendFactor::CONSTANT_ALPHA:
			return GL_CONSTANT_ALPHA;
		case eng::gfx::gl::BlendFactor::ONE_MINUS_CONSTANT_ALPHA:
			return GL_ONE_MINUS_CONSTANT_ALPHA;
		case eng::gfx::gl::BlendFactor::SRC_ALPHA_SATURATE:
			return GL_SRC_ALPHA_SATURATE;
	}
	return GL_INVALID_ENUM;
}

bool loadGL(gl::Api::ProcAddressLoader loader)
{
	bool all_loaded = true;

	#define LOAD(name)\
		do {\
			::glad_##name = reinterpret_cast<decltype(::glad_##name)>(loader(#name));\
			if (!::glad_##name)\
				all_loaded = false;\
		} while (0)

	LOAD(glActiveTexture);
	LOAD(glAttachShader);
	LOAD(glBindBuffer);
	LOAD(glBindFramebuffer);
	LOAD(glBindRenderbuffer);
	LOAD(glBindTexture);
	LOAD(glBindVertexArray);
	LOAD(glBlendFunc);
	LOAD(glBlitFramebuffer);
	LOAD(glBufferData);
	LOAD(glClear);
	LOAD(glClearColor);
	LOAD(glCompileShader);
	LOAD(glCreateProgram);
	LOAD(glCreateShader);
	LOAD(glDeleteBuffers);
	LOAD(glDeleteFramebuffers);
	LOAD(glDeleteProgram);
	LOAD(glDeleteRenderbuffers);
	LOAD(glDeleteShader);
	LOAD(glDeleteTextures);
	LOAD(glDeleteVertexArrays);
	LOAD(glDepthFunc);
	LOAD(glDepthMask);
	LOAD(glDisable);
	LOAD(glDrawArrays);
	LOAD(glDrawArraysInstanced);
	LOAD(glDrawBuffers);
	LOAD(glDrawElements);
	LOAD(glDrawElementsInstanced);
	LOAD(glEnable);
	LOAD(glEnableVertexAttribArray);
	LOAD(glFramebufferRenderbuffer);
	LOAD(glFramebufferTexture2D);
	LOAD(glGenBuffers);
	LOAD(glGenerateMipmap);
	LOAD(glGenFramebuffers);
	LOAD(glGenTextures);
	LOAD(glGenRenderbuffers);
	LOAD(glGenVertexArrays);
	LOAD(glGetIntegerv);
	LOAD(glGetProgramInfoLog);
	LOAD(glGetProgramiv);
	LOAD(glGetShaderInfoLog);
	LOAD(glGetShaderiv);
	LOAD(glGetUniformLocation);
	LOAD(glLinkProgram);
	LOAD(glPixelStorei);
	LOAD(glRenderbufferStorage);
	LOAD(glScissor);
	LOAD(glShaderSource);
	LOAD(glTexImage2D);
	LOAD(glTexParameteri);
	LOAD(glTexSubImage2D);
	LOAD(glUniform1f);
	LOAD(glUniform1i);
	LOAD(glUniform1ui);
	LOAD(glUniform3fv);
	LOAD(glUniform4fv);
	LOAD(glUniformMatrix3fv);
	LOAD(glUniformMatrix4fv);
	LOAD(glUseProgram);
	LOAD(glVertexAttribDivisor);
	LOAD(glVertexAttribPointer);
	LOAD(glViewport);

	#undef LOAD

	return all_loaded;
}

} //namespace


Api::Cache Api::s_cache;

bool Api::initialize_impl(gl::Api::ProcAddressLoader loader)
{
	if (!loadGL(loader))
		return false;

	Capability init_cap(false);
	setCapability(init_cap);

	return true;
}


void Api::setNativeGLContext(core::NativeGLContext* gl_context)
{
	m_gl_context = gl_context;
}

void Api::setSwapInterval(int interval)
{
	if (m_gl_context) m_gl_context->setSwapInterval(interval);
}

void Api::display()
{
	if (m_gl_context) m_gl_context->swapBuffers();
}


void Api::setCapability(const Capability& capability)
{
	#define APPLY_IF_CHANGED(c, v, m)\
	if (v != Capability::Mode::ANY)\
		if (c != v)\
		{\
			if (v == Capability::Mode::ENABLED)\
				glEnable(m);\
			else if (v == Capability::Mode::DISABLED)\
				glDisable(m);\
			c = v;\
		}
	
	APPLY_IF_CHANGED(s_cache.capability.depth_test,   capability.depth_test,                 GL_DEPTH_TEST);
	APPLY_IF_CHANGED(s_cache.capability.blend,        capability.blend,                      GL_BLEND);
	APPLY_IF_CHANGED(s_cache.capability.scissor_test, capability.scissor_test,               GL_SCISSOR_TEST);
	APPLY_IF_CHANGED(s_cache.capability.cull_face,    capability.cull_face,                  GL_CULL_FACE);
	APPLY_IF_CHANGED(s_cache.capability.polygon_offset_fill, capability.polygon_offset_fill, GL_POLYGON_OFFSET_FILL);
	APPLY_IF_CHANGED(s_cache.capability.stencil_test, capability.stencil_test,               GL_STENCIL_TEST);
	APPLY_IF_CHANGED(s_cache.capability.dither,       capability.dither,                     GL_DITHER);
	APPLY_IF_CHANGED(s_cache.capability.multisample,  capability.multisample,                GL_MULTISAMPLE);

	#undef APPLY_IF_CHANGED
}


void Api::useDepthMask(bool flag)
{
	glDepthMask(flag);
}

void Api::setDepthFunction(const DepthFunction& function)
{
	glDepthFunc(depthFunctionToGlDepthFunction(function));
}

void Api::setBlendFunction(const BlendFactor& source, const BlendFactor& destination)
{
	glBlendFunc(blendFactorToGlBlendFactor(source), blendFactorToGlBlendFactor(destination));
}


void Api::setScissor(int x, int y, unsigned int width, unsigned int height)
{
	glScissor(x, y, width, height);
}

void Api::setViewport(int x, int y, unsigned int width, unsigned int height)
{
	glViewport(x, y, width, height);
}


void Api::setActiveTexture(unsigned int texture_i)
{
	glActiveTexture(GL_TEXTURE0 + texture_i);
}


std::unique_ptr<gl::ShaderCompiler> Api::createShaderCompiler() 
{
	return std::make_unique<OpenGL33::ShaderCompiler>();
}

std::unique_ptr<gl::ArrayBuffer> Api::createArrayBuffer()
{
	return std::make_unique<OpenGL33::ArrayBuffer>();
}

std::unique_ptr<gl::FrameBuffer> Api::createFrameBuffer()
{
	return std::make_unique<OpenGL33::FrameBuffer>();
}

std::unique_ptr<gl::Shader> Api::createShader()
{
	return std::make_unique<OpenGL33::Shader>();
}


std::unique_ptr<gl::TextureImpl> Api::createTextureImpl()
{
	return std::make_unique<OpenGL33::TextureImpl>();
}


} //namespace eng::gfx::gl::OpenGL33

#endif //USE_OPENGL_3_3