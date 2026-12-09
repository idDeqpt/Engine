#ifndef PLUGIN_HOST_CLASS_HEADER
#define PLUGIN_HOST_CLASS_HEADER

#include <Engine/Export.hpp>

namespace eng::core
{
	class Context;

	class Node;

	struct ENGINE_EXPORT PluginHost
	{
		Context* context;
		Node*    root;
	};
} //namespace eng::core

#endif //PLUGIN_HOST_CLASS_HEADER