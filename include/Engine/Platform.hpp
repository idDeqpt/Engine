#ifndef ENGINE_PLATFORM_MACROS_HEADER
#define ENGINE_PLATFORM_MACROS_HEADER

#if defined(_WIN32)
#  define ENGINE_PLATFORM_WINDOWS
#elif defined(__ANDROID__)
#  define ENGINE_PLATFORM_ANDROID
#elif defined(__linux__)
#  define ENGINE_PLATFORM_LINUX
#elif defined(__APPLE__)
#  include <TargetConditionals.h>
#  if TARGET_OS_MAC && !TARGET_OS_IPHONE
#    define ENGINE_PLATFORM_MACOS
#  elif TARGET_OS_IPHONE
#    define ENGINE_PLATFORM_IOS
#  endif
#else
#  error "Unknown or unsupported platform"
#endif

#endif //ENGINE_PLATFORM_MACROS_HEADER
