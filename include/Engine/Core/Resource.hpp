#ifndef RESOURCE_CLASS_HEADER
#define RESOURCE_CLASS_HEADER

#include <Engine/Export.hpp>

#include <initializer_list>
#include <string>

namespace eng::core
{
	class ENGINE_EXPORT Resource
	{
	public:
		virtual ~Resource() = default;

		virtual bool loadFromFile(std::initializer_list<std::string> paths) {return false;}

		virtual int getLastError() {return 0;}

	protected:
		int m_last_error;
	};
}

#endif //RESOURCE_CLASS_HEADER