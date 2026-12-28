#pragma once
#include <cstdint>

#include "Libraries.hpp"

#ifdef _WIN32
using int64 = long long;
#else
using int64 = std::int64_t;
#endif
