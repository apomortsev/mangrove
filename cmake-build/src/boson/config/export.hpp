
#ifndef BOSON_API_H
#define BOSON_API_H

#ifdef BOSON_STATIC
#  define BOSON_API
#  define BOSON_PRIVATE
#else
#  ifndef BOSON_API
#    ifdef BOSON_EXPORTS
        /* We are building this library */
#      define BOSON_API __declspec(dllexport)
#    else
        /* We are using this library */
#      define BOSON_API __declspec(dllimport)
#    endif
#  endif

#  ifndef BOSON_PRIVATE
#    define BOSON_PRIVATE 
#  endif
#endif

#ifndef BOSON_DEPRECATED
#  define BOSON_DEPRECATED __declspec(deprecated)
#endif

#ifndef BOSON_DEPRECATED_EXPORT
#  define BOSON_DEPRECATED_EXPORT BOSON_API BOSON_DEPRECATED
#endif

#ifndef BOSON_DEPRECATED_NO_EXPORT
#  define BOSON_DEPRECATED_NO_EXPORT BOSON_PRIVATE BOSON_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef BOSON_NO_DEPRECATED
#    define BOSON_NO_DEPRECATED
#  endif
#endif

#endif /* BOSON_API_H */
