#include "GameCore/PlayerStats/Reflection/Variants1.hpp"

namespace GameCore::PlayerStats::Reflection {

// Linux XP2 RVA 0x27ea810
Variants1::Variants1()
    : m_xTourism(true, {}, {}) {}

// Linux XP2 RVA 0x27ea870
Variants1::~Variants1() = default;

// Linux XP2 RVA 0x27ea890
Variants1& Variants1::operator=(const Variants1&) = default;

// Linux XP2 RVA 0x27eb450
Variants1::Variants1(Variants1&&) = default;

// Linux XP2 RVA 0x27ebac0
Variants1::Variants1(const Variants1&) = default;

} // namespace GameCore::PlayerStats::Reflection
