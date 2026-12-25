#include <Engine/Engine.hpp>

#include <Engine/RenderWindow.hpp>

#include <Engine/Core/Context.hpp>
#include <Engine/Core/Node.hpp>
#include <Engine/Core/Timer.hpp>
#include <Engine/Core/Delta.hpp>
#include <Engine/Core/Logger.hpp>
#include <Engine/Core/SignalBus.hpp>
#include <Engine/Core/TimeManager.hpp>
#include <Engine/Core/ConfigManager.hpp>
#include <Engine/Core/PluginManager.hpp>
#include <Engine/Core/PluginLoaderInProcess.hpp>
#include <Engine/Core/ResourceManager.hpp>
#include <Engine/Core/DefaultAppPlugin.hpp>

#include <Engine/System/Api.hpp>
#include <Engine/System/EventManager.hpp>

#include <Engine/Graphics/GL/Api.hpp>
#include <Engine/Graphics/GL/PixelFormat.hpp>
#include <Engine/Graphics/GL/ShaderCompiler.hpp>
#include <Engine/Graphics/2D/RenderCanvas.hpp>
#include <Engine/Graphics/3D/Camera3D.hpp>
#include <Engine/Graphics/3D/RenderWorld.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Exception.hpp>
#include <Engine/Graphics/RenderScene.hpp>
#include <Engine/Graphics/LightManager.hpp>

#include <Engine/Physics/PhysicsWorld.hpp>

#include <Engine/Math/Vec.hpp>

#include <default-shaders/default2d-vert.hpp>
#include <default-shaders/default2d-frag.hpp>
#include <default-shaders/default3d-vert.hpp>
#include <default-shaders/default3d_deferred-frag.hpp>
#include <default-shaders/default3d_deferred_light-frag.hpp>

#include <string>


namespace eng
{

Engine::Engine(std::unique_ptr<core::Node> root)
{
	init();
	m_plugin_manager.loadPlugin<core::PluginLoaderInProcess>(std::make_unique<core::DefaultAppPlugin>(std::move(root)));
}

Engine::Engine()
{
	init();
}

Engine::~Engine()
{
	core::Logger::debug("Start finalization");

	m_plugin_manager.unloadAll();

	m_root_node.destroy();
	m_root_node.cleanupDestroyed();

	for (unsigned int i = 0; i < m_subscriptions.size(); i++)
		m_context.get<core::SignalBus>().unsubscribe(m_subscriptions[i]);
	m_context.shutdown();

	m_window.reset();
	gfx::gl::Api::getInstance()->finalize();
	sys::Api::getInstance()->finalize();

	core::Logger::debug("End finalization");
	core::Logger::debug("End app");
}


void Engine::setup()
{
	core::Logger::debug("Start setup");

	static gfx::Shader shader2d;
	static gfx::Shader shader3d_deferred;
	static gfx::Shader shader2d_deferred_light;
	{
		auto compiler_keep_alive = gfx::gl::Api::getInstance()->createShaderCompiler();
		try
		{
			shader2d.loadFromBuffer(core::shader::default2d_vert.data(), core::shader::default2d_frag.data());
			core::Logger::debug(core::String("Default shader 2D loaded successfully"));
		}
		catch (const gfx::ShaderError& e)
		{
			core::Logger::error(core::String("Default shader 2D loaded with error: ") << e.what());
		}
		try
		{
			shader3d_deferred.loadFromBuffer(core::shader::default3d_vert.data(), core::shader::default3d_deferred_frag.data());
			core::Logger::debug(core::String("Default shader 3D deferred loaded successfully"));
		}
		catch (const gfx::ShaderError& e)
		{
			core::Logger::error(core::String("Default shader 3D deferred loaded with error: ") << e.what());
		}
		try
		{
			shader2d_deferred_light.loadFromBuffer(core::shader::default2d_vert.data(), core::shader::default3d_deferred_light_frag.data());
			core::Logger::debug(core::String("Default shader 2D deferred light loaded successfully"));
		}
		catch (const gfx::ShaderError& e)
		{
			core::Logger::error(core::String("Default shader 2D deferred light loaded with error: ") << e.what());
		}
	}


	std::vector<eng::gfx::RenderScene::RenderPass> pipeline2d = {
		{
			&shader2d,
			{eng::gfx::gl::PixelFormat::RGBA},
			{},
			nullptr,
			{0, 0},
			m_context.get<core::ConfigManager>().get<mth::Vec2>("window_viewport_size")
		}
	};

	std::vector<eng::gfx::RenderScene::RenderPass> pipeline3d = {
		{
			&shader3d_deferred,
			{
				eng::gfx::gl::PixelFormat::RGBA32F, //position
				eng::gfx::gl::PixelFormat::RGBA32F, //normal
				eng::gfx::gl::PixelFormat::RGBA,    //albedo
				eng::gfx::gl::PixelFormat::RGBA,    //met rog hei ao
				eng::gfx::gl::PixelFormat::RGBA     //emission
			},
			{},
			nullptr,
			{0, 0},
			m_context.get<core::ConfigManager>().get<mth::Vec2>("window_viewport_size")
		},
		{
			&shader2d_deferred_light,
			{},
			{
				"uPosition",
				"uNormal",
				"uAlbedo"
			},
			[&](gfx::Shader* sh){
				gfx::Camera3D& active_view = m_context.get<gfx::RenderWorld>().getActiveCamera();
				mth::Vec3 view_loc_pos = active_view.getPosition();
				mth::Vec4 view_glob_pos = active_view.getGlobalTransform().getMatrix()*mth::Vec4(view_loc_pos.x, view_loc_pos.y, view_loc_pos.z, 1);
				sh->setUniform3fv("uLightParams.uViewPos", &view_glob_pos.x);

				gfx::LightManager::DirectionalLight light = m_context.get<gfx::LightManager>().getDirectionalLight();
				bool use_directional_light = light.direction.x || light.direction.y || light.direction.z;
				sh->setUniform("uLightParams.uUseDirectionalLight", static_cast<unsigned int>(use_directional_light));
				if (use_directional_light)
				{
					sh->setUniform("uLightParams.uDirectionalLight.direction", light.direction);
					sh->setUniform3fv("uLightParams.uDirectionalLight.color", &light.color.x);
				}
			},
			{0, 0},
			m_context.get<core::ConfigManager>().get<mth::Vec2>("window_viewport_size")
		}
	};

	m_context.get<gfx::RenderWorld>().setRenderPipeline(pipeline3d);
	m_context.get<gfx::RenderCanvas>().setRenderPipeline(pipeline2d);

	m_root_node.setName("root");
	m_root_node.setup(m_context);

	m_plugin_manager.setup(m_plugin_host);
	
	core::Logger::debug("End setup");
}

void Engine::mainLoop()
{
	sys::EventManager& Event_Manager = m_context.get<sys::EventManager>();
	gfx::RenderWorld&  Render_World  = m_context.get<gfx::RenderWorld>();
	gfx::RenderCanvas& Render_Canvas = m_context.get<gfx::RenderCanvas>();
	phy::PhysicsWorld& Physics_World = m_context.get<phy::PhysicsWorld>();
	core::TimeManager& Time_Manager  = m_context.get<core::TimeManager>();

	core::Delta delta;
	delta.max = 0.1;
	float real_frame_delta = 0;
	float full_frame_delta = 0;
	core::Timer timer;
	while(m_window->isOpen())
	{
		timer.restart();

		Event_Manager.pull();

		m_root_node.update(delta);

		{ //fixed steps
			m_fixed_step.accumulator += delta.frame;
			for (unsigned int s = m_fixed_step.max_steps; s-- && (m_fixed_step.accumulator >= m_fixed_step.delta); m_fixed_step.accumulator -= m_fixed_step.delta)
			{
				m_root_node.fixedUpdate(m_fixed_step.delta);
				Physics_World.step(m_fixed_step.delta);
			}
		}

		m_root_node.cleanupDestroyed();

		m_window->clear(gfx::Color(120));
		Render_World.render(*m_window);
		Render_Canvas.render(*m_window);

		gfx::gl::Api::getInstance()->display();

		delta.cpu = timer.getElapsedSeconds();
		const float target_frame_delta = 1.0/m_framerate;
		if (delta.cpu < target_frame_delta)
			Time_Manager.sleepSeconds(target_frame_delta - delta.cpu);
		delta.frame = timer.getElapsedSeconds();
		if (delta.frame > delta.max) delta.frame = delta.max;
	}
}


core::PluginManager& Engine::getPluginManager()
{
	return m_plugin_manager;
}


void Engine::init()
{
	core::Logger::debug("Start app");
	core::Logger::debug("Start initialization");
	
	m_framerate = 60;
	m_context.create<core::TimeManager>();

	gfx::gl::Api::createInstance();
	sys::Api::createInstance();

	sys::Api::getInstance()->initialize();
	m_window = std::make_shared<RenderWindow>(900, 600, "Engine", core::NativeGLContext::Config{3, 3, true, false});
	gfx::gl::Api::getInstance()->initialize(sys::Api::getInstance()->getProcAddressLoader());

	gfx::gl::Api::getInstance()->setNativeGLContext(m_window->getNativeGLContext());
	
	m_context.replace<RenderWindow>(m_window);
	m_context.create<core::SignalBus>();
	m_context.create<core::ConfigManager>(m_context.get<core::SignalBus>());
	m_context.create<sys::EventManager>(m_context.get<core::SignalBus>());
	m_context.create<core::ResourceManager>();
	m_context.create<gfx::LightManager>();
	m_context.create<gfx::RenderWorld>();
	m_context.create<gfx::RenderCanvas>();
	m_context.create<phy::PhysicsWorld>();
	m_context.get<sys::EventManager>().setActiveWindow(*(m_window->getImpl()));

	core::SignalBus& sbus = m_context.get<core::SignalBus>();

	m_subscriptions.push_back(sbus.subscribe("on_change_config_window_title",
		[this](std::string title){
			m_window->setTitle(title);
	}));

	m_subscriptions.push_back(sbus.subscribe("on_change_config_window_size",
		[this](mth::Vec2 size){
			m_window->resize(size);
	}));

	m_subscriptions.push_back(sbus.subscribe("on_change_config_window_viewport_size",
		[this](mth::Vec2 size){
			m_window->setViewportSize(size);
			m_window->updateViewport();
	}));

	m_subscriptions.push_back(sbus.subscribe("on_change_config_window_viewport_centering",
		[this](mth::Vec2 ratio){
			m_window->setViewportCentering(ratio);
			m_window->updateViewport();
	}));

	m_subscriptions.push_back(sbus.subscribe("on_change_config_window_viewport_scaling",
		[this](std::string mode){
			if (mode == "fixed")
				m_window->setViewportScaling(RenderWindow::ViewportScaling::FIXED);
			else if (mode == "stretch")
				m_window->setViewportScaling(RenderWindow::ViewportScaling::STRETCH);
			m_window->updateViewport();
	}));

	m_context.get<core::ConfigManager>().notifyAll();

	m_plugin_host = core::PluginHost{&m_context, &m_root_node};
	m_plugin_manager = core::PluginManager();

	core::Logger::debug("End initialization");
}

} //namespace eng