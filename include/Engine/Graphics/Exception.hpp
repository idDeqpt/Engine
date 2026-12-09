#ifndef GRAPHICS_EXCEPTION_CLASS_HEADER
#define GRAPHICS_EXCEPTION_CLASS_HEADER

#include <stdexcept>
#include <string>

namespace eng::gfx
{
	class Error : public std::runtime_error {
		public: using std::runtime_error::runtime_error;
	};

	class ShaderError : virtual public Error {
        public: using Error::Error;
    };
}

#endif //GRAPHICS_EXCEPTION_CLASS_HEADER