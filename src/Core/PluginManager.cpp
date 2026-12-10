#include <Engine/Core/PluginManager.hpp>

#include <Engine/Core/Plugin.hpp>
#include <Engine/Core/PluginHost.hpp>
#include <Engine/Core/PluginLoader.hpp>

#include <vector>
#include <memory>


namespace eng::core
{

void PluginManager::unloadAll()
{
	m_plugin_loaders.clear();
}


void PluginManager::setup(const PluginHost& host)
{
	for (auto& plugin_loader : m_plugin_loaders)
		plugin_loader->get()->onSetup(host);
}

} //namespace eng::core