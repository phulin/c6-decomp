#pragma once
#include "GameCore/Map/Feature/Eruption.hpp"
namespace GameCore::Map::Feature {
inline Eruption::Eruption()
    : m_iTurn(0), m_iDuration(0), m_eSeverity(static_cast<decltype(m_eSeverity)>(-1)) {}
}
