#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

#include <cstdint>
#include <type_traits>

static_assert(std::is_same<int64, std::int64_t>::value, "game signed type");
static_assert(std::is_same<uint64, std::uint64_t>::value, "game unsigned type");
static_assert(std::is_same<hksInt64, long long>::value, "Havok signed type");
static_assert(std::is_same<hksUint64, unsigned long long>::value, "Havok unsigned type");
#ifdef _WIN32
static_assert(std::is_same<int64, hksInt64>::value, "Win64 uses the same underlying type");
#else
static_assert(std::is_same<int64, long>::value, "Linux XP2 uses long for int64");
#endif
