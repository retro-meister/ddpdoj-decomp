#ifndef DDPDOJ_LAYOUT_CHECK_H
#define DDPDOJ_LAYOUT_CHECK_H

#ifdef __MWERKS__
/* A false condition gives this declaration an invalid array bound. */
#define LAYOUT_ASSERT(condition, message) extern char ddpdoj_layout_check[(condition) ? 1 : -1]
#define LAYOUT_OFFSET(type, member) ((unsigned int)&((type *)0)->member)
#else
#include <stddef.h>
#define LAYOUT_ASSERT(condition, message) _Static_assert(condition, message)
#define LAYOUT_OFFSET(type, member) offsetof(type, member)
#endif

#endif
