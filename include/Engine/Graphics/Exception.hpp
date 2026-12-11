#ifndef GRAPHICS_EXCEPTION_CLASS_HEADER
#define GRAPHICS_EXCEPTION_CLASS_HEADER

#include <Engine/Export.hpp>

#include <stdexcept>
#include <string>

namespace eng::gfx
{
	class ENGINE_EXPORT Error : public std::runtime_error {
		public: using std::runtime_error::runtime_error;
	};

	class ENGINE_EXPORT ShaderError : virtual public Error {
        public: using Error::Error;
    };

	class ENGINE_EXPORT RenderSceneError : virtual public Error {
        public: using Error::Error;
    };
}

#endif //GRAPHICS_EXCEPTION_CLASS_HEADER