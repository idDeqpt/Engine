#ifndef PLUGIN_MANAGER_CLASS_HEADER
#define PLUGIN_MANAGER_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/PluginLoader.hpp>
#include <Engine/Core/PluginHost.hpp>
#include <Engine/Core/Logger.hpp>

#include <type_traits>
#include <utility>
#include <vector>
#include <memory>

namespace eng::core
{
	class ENGINE_EXPORT PluginManager
	{
	public:
		PluginManager() = default;

		template <class T, typename... Args>
		void loadPlugin(Args&&... args);

		void unloadAll();

		void setup(const PluginHost& host);

	protected:
		std::vector<std::unique_ptr<PluginLoader>> m_plugin_loaders;
	};

	template <class T, typename... Args>
	void PluginManager::loadPlugin(Args&&... args)
	{
		static_assert(std::is_base_of_v<PluginLoader, T>, "T must be derived from PluginLoader");

		auto loader = std::make_unique<T>();
		if (loader->load(std::forward<Args>(args)...))
			m_plugin_loaders.push_back(std::move(loader));
		else
			Logger::error("Not loaded plugin");
	}
}

#endif //PLUGIN_MANAGER_CLASS_HEADER