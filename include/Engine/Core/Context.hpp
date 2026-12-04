#ifndef CONTEXT_CLASS_HEADER
#define CONTEXT_CLASS_HEADER

#include <typeindex>
#include <stdexcept>
#include <utility>
#include <memory>
#include <vector>
#include <string>


namespace eng::core
{
	class Context
	{
	public:
		Context() = default;
		Context(const Context&) = delete;
		Context& operator=(const Context&) = delete;
		Context(Context&&) = default;
		Context& operator=(Context&&) = default;

		void attachTo(Context& parent) {m_parent = &parent; shutdown();}
		void detach() {m_parent = nullptr;}

		template<typename T, typename... Args>
		std::shared_ptr<T> create(Args&&... args);

		template<typename T>
		std::shared_ptr<T> replace(std::shared_ptr<T> new_service);

		template<typename T>
		T& get() const;

		void shutdown()
		{
			for (auto it = m_local_storage.rbegin(); it != m_local_storage.rend(); it++)
    			it->ptr.reset();
			m_local_storage.clear();
		}

	private:
		struct ServiceEntry
		{
			std::type_index type_id;
			std::shared_ptr<void> ptr;
		};

		Context* m_parent = nullptr;
		std::vector<ServiceEntry> m_local_storage;

		int findServiceLocal(std::type_index type) const
		{
			for (unsigned int i = 0; i < m_local_storage.size(); i++)
				if (m_local_storage[i].type_id == type)
					return i;
			return -1;
		}

		Context* findServiceOwner(std::type_index type)
		{
			for (Context* c = this; c; c = c->m_parent)
				if (c->findServiceLocal(type) >= 0)
					return c;
			return nullptr;
		}
	};

	template<typename T, typename... Args>
	std::shared_ptr<T> Context::create(Args&&... args)
	{
		if (findServiceOwner(typeid(T)))
			throw std::runtime_error(std::string("Service already exists: ") + typeid(T).name());
		
		auto ptr = std::make_shared<T>(std::forward<Args>(args)...);
		m_local_storage.push_back({std::type_index(typeid(T)), ptr});
		return ptr;
	}

	template<typename T>
	std::shared_ptr<T> Context::replace(std::shared_ptr<T> new_service)
	{
		std::shared_ptr<T> old;

		for (Context* c = this; c; c = c->m_parent)
			if (int i = c->findServiceLocal(typeid(T)); i >= 0)
			{
				old = std::static_pointer_cast<T>(c->m_local_storage[i].ptr);
				break;
			}
		
		if (int i = findServiceLocal(typeid(T)); i >= 0)
			m_local_storage[i].ptr = std::move(new_service);
		else
			m_local_storage.push_back({std::type_index(typeid(T)), std::move(new_service)});

		return old;
	}

	template<typename T>
	T& Context::get() const
	{
		for (const Context* c = this; c; c = c->m_parent)
			if (int i = c->findServiceLocal(typeid(T)); i >= 0)
			{
				auto& ptr = c->m_local_storage[i].ptr;
				if (!ptr)
					throw std::runtime_error(std::string("Service expired: ") + typeid(T).name());
				return *std::static_pointer_cast<T>(ptr);
			}
		throw std::runtime_error(std::string("Service not found: ") + typeid(T).name());
	}

} //namespace eng::core

#endif //CONTEXT_CLASS_HEADER