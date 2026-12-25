#ifndef GRAPHICS_OPEN_GL_3_3_API_CLASS_HEADER
#define GRAPHICS_OPEN_GL_3_3_API_CLASS_HEADER

#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/ArrayBuffer.hpp>
#include <Engine/Graphics/GL/FrameBuffer.hpp>
#include <Engine/Graphics/GL/Shader.hpp>
#include <Engine/Graphics/GL/TextureImpl.hpp>
#include <Engine/Graphics/GL/Capability.hpp>

namespace eng::gfx::gl::OpenGL33
{
	class Shader;

	class Api : public gl::Api
	{
	public:
		static bool isAvailable();
		Type getType() override;

		#ifdef USE_OPENGL_3_3

		void setNativeGLContext(core::NativeGLContext* gl_context) override;
		void setSwapInterval(int interval) override;
		void display() override;

		void setCapability(const Capability& capability) override;

		void useDepthMask(bool flag) override;
		void setDepthFunction(const DepthFunction& function) override;
		void setBlendFunction(const BlendFactor& source, const BlendFactor& destination) override;

		void setScissor(int x, int y, unsigned int width, unsigned int height) override;
		void setViewport(int x, int y, unsigned int width, unsigned int height) override;

		void setActiveTexture(unsigned int texture_i) override;

		std::unique_ptr<gl::ShaderCompiler> createShaderCompiler() override;
		std::unique_ptr<gl::ArrayBuffer>    createArrayBuffer()    override;
		std::unique_ptr<gl::FrameBuffer>    createFrameBuffer()    override;
		std::unique_ptr<gl::Shader>         createShader()         override;
		
		std::unique_ptr<gl::TextureImpl> createTextureImpl() override;

	protected:
		static struct Cache
		{
			Capability capability = Capability(true);
			unsigned int shader_id = 0;
			
			Cache() = default;
		} s_cache;

		core::NativeGLContext* m_gl_context = nullptr;

		friend OpenGL33::Shader;

		bool initialize_impl(ProcAddressLoader loader) override;
		void finalize_impl() override {}

		#endif
	};
}

#endif //GRAPHICS_OPEN_GL_3_3_API_CLASS_HEADER