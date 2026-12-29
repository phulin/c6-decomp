#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
namespace GameCore::Map::Feature {
inline Eruption::Eruption()
    : m_iTurn(0), m_iDuration(0), m_eSeverity(static_cast<decltype(m_eSeverity)>(-1)) {}
}
