#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString HeroDiscoveryWeightData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_uiWeight = %i", m_eHeroClass, m_iWeight);
    return text;
}
}
