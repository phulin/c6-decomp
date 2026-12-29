#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a3520
inline TacticalUnit::TacticalUnit()
    : m_intermediateLocation() {
    m_iID = 0;
    m_iAuxData = 0;
    m_iMovesToTarget = -1;
    m_pTarget = nullptr;
    m_unitType = static_cast<GameCore::UnitTypes>(-1);
    m_expectedTargetDamage = 0;
    m_expectedSelfDamage = 0;
}

// Linux XP2 RVA 0x21a3600
inline void TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance* pPlot) {
    m_pTarget = pPlot;
}

// Linux XP2 RVA 0x21a36a0
inline int TacticalUnit::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x21a3a60
inline int TacticalUnit::GetAuxIntData() const {
    return m_iAuxData;
}

} // namespace GameCore::AI
