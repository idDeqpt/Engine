#ifndef WINDOW_CLASS_HEADER
#define WINDOW_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>
#include <Engine/Math/Vec.hpp>

#include <optional>
#include <string>
#include <memory>

struct GLFWwindow;

namespace eng::sys
{
	class ENGINE_EXPORT Window
	{
	public:
		static void initialize();
		static void finalize();

		Window(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config = std::nullopt);

		void setTitle(const std::string& new_title);
		GLFWwindow* getHandler();
		bool isOpen() const;
		void close();

		virtual void resize(mth::Vec2 new_size);

		core::NativeGLContext* getNativeGLContext();

		static void* (*getProcAddressLoader())(const char*);

	protected:
		GLFWwindow* window_ptr = nullptr;
		mth::Vec2 m_size;
		std::unique_ptr<core::NativeGLContext> m_gl_context;
	};
}

#endif //WINDOW_CLASS_HEADER