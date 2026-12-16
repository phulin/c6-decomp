#include "GameCore/Map/Feature/Eruption.hpp"

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9750
Eruption::Eruption() : m_iTurn(0), m_iDuration(0), m_eSeverity{-1} {}

Eruption::Eruption(int turn, int duration, int severity)
    : m_iTurn(turn), m_iDuration(duration), m_eSeverity{severity} {}

} // namespace GameCore::Map::Feature
