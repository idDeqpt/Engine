#ifndef CORE_SUBSCRIPTION_GROUP_CLASS_HEADER
#define CORE_SUBSCRIPTION_GROUP_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/SignalBus.hpp>

#include <functional>
#include <utility>
#include <string>
#include <vector>

namespace eng::core
{
	class ENGINE_EXPORT SubscriptionGroup
	{
	public:
		SubscriptionGroup() = default;
		~SubscriptionGroup() {unsubscribeAll();}

		SubscriptionGroup(const SubscriptionGroup&) = delete;
		SubscriptionGroup& operator=(const SubscriptionGroup&) = delete;

		SubscriptionGroup(SubscriptionGroup&&) = default;
		SubscriptionGroup& operator=(SubscriptionGroup&&) = default;

		template <typename... Args>
		SubscriptionId subscribe(SignalBus& bus, const std::string& signal_name, std::function<void(Args...)> callback)
		{
			SubscriptionId id = bus.subscribe<Args...>(signal_name, std::move(callback));
			m_subscriptions.emplace_back(&bus, id);
			return id;
		}

		template <typename Func>
		SubscriptionId subscribe(SignalBus& bus, const std::string& signal_name, Func&& callback)
		{
			return subscribe(bus, signal_name, std::function{std::forward<Func>(callback)});
		}

		void unsubscribe(SignalBus& bus, SubscriptionId id);
		void unsubscribeAll();

	protected:
		std::vector<std::pair<SignalBus*, SubscriptionId>> m_subscriptions;
	};
}

#endif //CORE_SUBSCRIPTION_GROUP_CLASS_HEADER