#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x213cd50
inline const GameCore::IdList& GrandStrategic::GetPrimaryRegions() const {
    return m_primaryRegions.get();
}

// Linux XP2 RVA 0x213cd60
inline const GameCore::IdList& GrandStrategic::GetSecondaryRegions() const {
    return m_expansionRegions.get();
}

// Linux XP2 RVA 0x213cd70
inline const GameCore::IdList& GrandStrategic::GetTertiaryRegions() const {
    return m_tertiaryRegions.get();
}

} // namespace GameCore::AI
