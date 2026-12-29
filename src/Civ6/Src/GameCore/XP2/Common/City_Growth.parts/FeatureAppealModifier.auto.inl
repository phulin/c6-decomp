#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString FeatureAppealModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eFeature=%i, m_iModifier=%i", m_eFeature, m_iModifier);
    return text;
}
}
