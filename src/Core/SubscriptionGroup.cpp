#include <Engine/Core/SubscriptionGroup.hpp>

#include <algorithm>
#include <vector>


namespace eng::core
{

void SubscriptionGroup::unsubscribe(SignalBus& bus, SubscriptionId id)
{
	bus.unsubscribe(id);
	m_subscriptions.erase(
		std::remove_if(m_subscriptions.begin(), m_subscriptions.end(),
			[&bus, id](const auto& entry) {return entry.first == &bus && entry.second == id;}),
		m_subscriptions.end()
	);
}

void SubscriptionGroup::unsubscribeAll()
{
	for (auto it = m_subscriptions.rbegin(); it != m_subscriptions.rend(); it++)
		it->first->unsubscribe(it->second);
	m_subscriptions.clear();
}

} //namespace eng::core