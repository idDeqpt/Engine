#include <Engine/Core/PluginLoaderInProcess.hpp>

#include <Engine/Core/PluginLoader.hpp>
#include <memory>

namespace eng::core
{

PluginLoaderInProcess::~PluginLoaderInProcess()
{
	unload();
}


bool PluginLoaderInProcess::load(std::unique_ptr<Plugin> plugin)
{
    if (!plugin)
        return false;
	
	m_plugin = std::move(plugin);
	return true;
}

void PluginLoaderInProcess::unload()
{
	m_plugin.reset();
}


Plugin* PluginLoaderInProcess::get() const
{
	return m_plugin.get();
}

} //namespace eng::core