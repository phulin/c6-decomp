#include "GameCore/Map/Feature/Eruption.hpp"

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9750
Eruption::Eruption()
    : m_iTurn(0), m_iDuration(0), m_eSeverity(static_cast<decltype(m_eSeverity)>(-1)) {}

} // namespace GameCore::Map::Feature
