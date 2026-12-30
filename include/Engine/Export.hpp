#ifndef ENGINE_EXPORT_HEADER
#define ENGINE_EXPORT_HEADER

#ifdef ENGINE_STATIC_DEFINE
#  define ENGINE_EXPORT
#  define ENGINE_NO_EXPORT
#else
#  ifndef ENGINE_EXPORT
#    ifdef Engine_EXPORTS
#      if defined(_WIN32) || defined(__CYGWIN__)
#        define ENGINE_EXPORT __declspec(dllexport)
#      else
#        define ENGINE_EXPORT __attribute__((visibility("default")))
#      endif
#    else
#      if defined(_WIN32) || defined(__CYGWIN__)
#        define ENGINE_EXPORT __declspec(dllimport)
#      else
#        define ENGINE_EXPORT __attribute__((visibility("default")))
#      endif
#    endif
#  endif

#  ifndef ENGINE_NO_EXPORT
#    if defined(_WIN32) || defined(__CYGWIN__)
#      define ENGINE_NO_EXPORT
#    else
#      define ENGINE_NO_EXPORT __attribute__((visibility("hidden")))
#    endif
#  endif
#endif

#endif //ENGINE_EXPORT_HEADER
