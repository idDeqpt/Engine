#ifndef DOUBLE_DISPATCH_REGISTRY_CLASS_HEADER
#define DOUBLE_DISPATCH_REGISTRY_CLASS_HEADER

#include <Engine/Core/TypeIdRegistry.hpp>
#include <algorithm>
#include <utility>
#include <vector>
#include <tuple>

namespace eng::core
{
	template<typename BaseClass, typename Func>
	class DoubleDispatchRegistry;

	template<typename BaseClass, typename Ret, typename... Args>
	class DoubleDispatchRegistry<BaseClass, Ret(Args...)>
	{
	public:
		using ErasedFn = Ret(*)(Args...);

		template<typename TypeA, typename TypeB, auto FuncPtr>
		void registerHandler()
		{
			static_assert(std::is_base_of_v<BaseClass, TypeA>);
			static_assert(std::is_base_of_v<BaseClass, TypeB>);

			const std::size_t idA = TypeIdRegistry<BaseClass>::template getId<TypeA>();
			const std::size_t idB = TypeIdRegistry<BaseClass>::template getId<TypeB>();

			ensureCapacity(std::max(idA, idB) + 1);

			if constexpr (std::is_convertible_v<decltype(FuncPtr), ErasedFn>)
				m_matrix[idA][idB] = FuncPtr;
			else
				m_matrix[idA][idB] = [](Args... args) -> Ret {
					return invokeTyped<TypeA, TypeB, FuncPtr>(std::forward<Args>(args)...);
				};
		}

		Ret dispatch(const BaseClass& a, const BaseClass& b, Args... args) const
		{
			const std::size_t idA = a.getTypeId();
			const std::size_t idB = b.getTypeId();

			if (idA < m_matrix.size() && idB < m_matrix[idA].size())
				if (const ErasedFn fn = m_matrix[idA][idB])
					return fn(std::forward<Args>(args)...);

			if constexpr (!std::is_void_v<Ret>)
				return Ret{};
		}

	private:
		template<typename TypeA, typename TypeB, auto FuncPtr, typename... CallArgs>
		static Ret invokeTyped(CallArgs&&... args)
		{
			static_assert(sizeof...(CallArgs) >= 2, "Handler requires at least 2 arguments to cast");
			return invokeImpl<TypeA, TypeB, FuncPtr>(
				std::forward_as_tuple(std::forward<CallArgs>(args)...),
				std::make_index_sequence<sizeof...(CallArgs) - 2>{}
			);
		}

		template<typename TypeA, typename TypeB, auto FuncPtr, typename Tuple, std::size_t... Is>
		static Ret invokeImpl(Tuple&& tup, std::index_sequence<Is...>)
		{
			constexpr std::size_t N = std::tuple_size_v<std::decay_t<Tuple>>;
			auto& bodyA = static_cast<TypeA&>(std::get<N - 2>(tup));
			auto& bodyB = static_cast<TypeB&>(std::get<N - 1>(tup));

			return FuncPtr(std::get<Is>(std::forward<Tuple>(tup))..., bodyA, bodyB);
		}

		void ensureCapacity(std::size_t newSize)
		{
			if (m_matrix.size() < newSize)
				m_matrix.resize(newSize);

			for (auto& row : m_matrix)
				if (row.size() < newSize)
					row.resize(newSize, nullptr);
		}

		std::vector<std::vector<ErasedFn>> m_matrix;
	};
}

#endif //DOUBLE_DISPATCH_REGISTRY_CLASS_HEADER