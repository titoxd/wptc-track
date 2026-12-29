#ifndef WPTC_MSVC_COMPAT_STRINGS_H
#define WPTC_MSVC_COMPAT_STRINGS_H

#include <string.h>

#ifdef _MSC_VER
#define strcasecmp _stricmp
#define strncasecmp _strnicmp

#if !defined(__clang__) && !defined(__attribute__)
#define __attribute__(...)
#endif
#endif

#endif /* WPTC_MSVC_COMPAT_STRINGS_H */
