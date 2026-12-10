#ifndef PLUGIN_LOADER_LIBRARY_CLASS_HEADER
#define PLUGIN_LOADER_LIBRARY_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/System/DynamicLibrary.hpp>
#include <Engine/Core/PluginLoader.hpp>
#include <Engine/Core/Plugin.hpp>

#include <string>

namespace eng::sys
{
	class ENGINE_EXPORT PluginLoaderLibrary : public core::PluginLoader
	{
	public:
		PluginLoaderLibrary() = default;
		~PluginLoaderLibrary();

		bool load(const std::string& lib_path);
		bool load(const std::string& directory, const std::string& base_name);
		void unload() override;

		core::Plugin* get() const override;

	protected:
		using CreateFn  = core::Plugin* (*)();
		using DestroyFn = void (*)(core::Plugin*);

		DynamicLibrary m_library;
		core::Plugin* m_plugin = nullptr;
		DestroyFn m_destroy = nullptr;

		bool tryLoadAfterOpen();
	};
}

#endif //PLUGIN_LOADER_LIBRARY_CLASS_HEADER