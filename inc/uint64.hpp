#pragma once
#include <cstdint>

#include "Libraries.hpp"

#ifdef _WIN32
using uint64 = unsigned long long;
#else
using uint64 = std::uint64_t;
#endif
