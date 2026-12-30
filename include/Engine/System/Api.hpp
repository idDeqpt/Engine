#ifndef SYSTEM_API_CLASS_HEADER
#define SYSTEM_API_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/NativeGLContext.hpp>

#include <optional>
#include <memory>
#include <string>
#include <vector>

namespace eng
{
namespace core {class SignalBus;}
namespace sys
{
	class Window;
	class EventManager;

	class ENGINE_EXPORT Api
	{
	public:
		enum class Type
		{
			NULL_API,
			GLFW,
			AUTO
		};

		static Api* getInstance();
		static void createInstance(Type type = Type::AUTO);

		virtual ~Api() = default;

		bool initialize();
		void finalize();

		void pollEvents();

		std::shared_ptr<Window> createWindow(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config);

		virtual Type getType() const = 0;

		virtual void* (*getProcAddressLoader())(const char*) const = 0;

	protected:
		static std::unique_ptr<Api> s_instance;
		std::vector<std::weak_ptr<sys::Window>> m_windows;

		virtual bool initialize_impl() = 0;
		virtual void finalize_impl() = 0;

		virtual void pollEvents_impl() = 0;
		virtual std::shared_ptr<Window> createWindow_impl(int width, int height, const std::string& title, std::optional<core::NativeGLContext::Config> gl_config) = 0;

	private:
		static std::unique_ptr<Api> createImpl(Type type);
	};
}}

#endif //SYSTEM_API_CLASS_HEADER