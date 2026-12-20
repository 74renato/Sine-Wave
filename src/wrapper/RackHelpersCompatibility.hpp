#pragma once

#if defined(_MSC_VER)
#include <string>

#define __attribute__(...)
#include <sst/rackhelpers/neighbor_connectable.h>
#undef __attribute__
#endif
