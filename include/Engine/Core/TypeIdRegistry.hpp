#ifndef TYPE_ID_REGISTRY_CLASS_HEADER
#define TYPE_ID_REGISTRY_CLASS_HEADER

#include <type_traits>
#include <utility>

namespace eng::core
{
	template<typename BaseClass>
	class TypeIdRegistry
	{
	public:
		template<typename Derived>
		static unsigned int getId() noexcept
		{
			static_assert(std::is_base_of_v<BaseClass, Derived>, "Derived must inherit from BaseClass");
			static const unsigned int id = s_counter++;
			return id;
		}

		static unsigned int count() noexcept {return s_counter;}

	private:
		static inline unsigned int s_counter = 0;
	};

	template<typename BaseClass>
	class TypedObjectTemplate
	{
	public:
		template<typename Derived>
		explicit TypedObjectTemplate(std::in_place_type_t<Derived>) noexcept:
			m_type_id(TypeIdRegistry<BaseClass>::template getId<Derived>())
		{}

		unsigned int getTypeId() const noexcept {return m_type_id;}

	private:
		unsigned int m_type_id;
	};
}

#endif //TYPE_ID_REGISTRY_CLASS_HEADER