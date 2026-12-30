#ifndef ENGINE_CLASS_HEADER
#define ENGINE_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/Context.hpp>
#include <Engine/Core/Node.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/Core/SubscriptionGroup.hpp>
#include <Engine/Core/PluginHost.hpp>
#include <Engine/Core/PluginManager.hpp>

#include <vector>
#include <memory>

namespace eng
{
	class RenderWindow;

	class ENGINE_EXPORT Engine
	{
	public:
		Engine();
		Engine(std::unique_ptr<core::Node> root);
		~Engine();

		void setup();
		void mainLoop();

		core::PluginManager& getPluginManager();

	protected:
		float m_framerate;
		core::Context m_context;
		core::Node m_root_node;
		core::PluginHost m_plugin_host;
		core::PluginManager m_plugin_manager;
		std::shared_ptr<RenderWindow> m_window;
		core::SubscriptionGroup m_signals;

		struct
		{
			double accumulator = 0;
			double delta = 1/50.0;
			unsigned int max_steps = 1;
		} m_fixed_step;

		void init();
	};
}

#endif //ENGINE_CLASS_HEADER