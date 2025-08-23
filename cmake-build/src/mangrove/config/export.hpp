
#ifndef MANGROVE_API_H
#define MANGROVE_API_H

#ifdef MANGROVE_STATIC
#  define MANGROVE_API
#  define MANGROVE_PRIVATE
#else
#  ifndef MANGROVE_API
#    ifdef MANGROVE_EXPORTS
        /* We are building this library */
#      define MANGROVE_API __declspec(dllexport)
#    else
        /* We are using this library */
#      define MANGROVE_API __declspec(dllimport)
#    endif
#  endif

#  ifndef MANGROVE_PRIVATE
#    define MANGROVE_PRIVATE 
#  endif
#endif

#ifndef MANGROVE_DEPRECATED
#  define MANGROVE_DEPRECATED __declspec(deprecated)
#endif

#ifndef MANGROVE_DEPRECATED_EXPORT
#  define MANGROVE_DEPRECATED_EXPORT MANGROVE_API MANGROVE_DEPRECATED
#endif

#ifndef MANGROVE_DEPRECATED_NO_EXPORT
#  define MANGROVE_DEPRECATED_NO_EXPORT MANGROVE_PRIVATE MANGROVE_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef MANGROVE_NO_DEPRECATED
#    define MANGROVE_NO_DEPRECATED
#  endif
#endif

#endif /* MANGROVE_API_H */
