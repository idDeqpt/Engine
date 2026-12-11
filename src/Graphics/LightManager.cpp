#include <Engine/Graphics/LightManager.hpp>

#include <Engine/Math/Vec.hpp>


namespace eng::gfx
{

void LightManager::enableDirectionalLight(DirectionalLight light)
{
	m_directional_light = light;
}

void LightManager::disableDirectionalLight()
{
	m_directional_light = {{0, 0, 0}, {0, 0, 0}};
}

LightManager::DirectionalLight LightManager::getDirectionalLight()
{
	return m_directional_light;
}

} //namespace eng::gfx