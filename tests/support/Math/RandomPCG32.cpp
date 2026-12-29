#include "CivTech/Libs/Math/Common/Math_Random.h"

namespace Math {

// Cache Lua owns a static generator. Civ6 supplies these two imports at
// 0x3c087b4 and 0x3c08814, loading the initial state from 0x4679360.
RandomPCG32::RandomPCG32() : m_kState{0x08f5dc87e5c07d8aULL, 3} {}
RandomPCG32::~RandomPCG32() = default;

} // namespace Math
