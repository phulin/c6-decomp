#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline FeatureUnlock::FeatureUnlock()
    : m_eFeature(FeatureTypes(-1)), m_eCivic(CivicTypes(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString FeatureUnlock::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeature=%i, m_eCivic=%i", m_eFeature, m_eCivic);
    return text;
}
}
