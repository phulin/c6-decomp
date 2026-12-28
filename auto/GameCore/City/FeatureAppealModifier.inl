#pragma once
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString FeatureAppealModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eFeature=%i, m_iModifier=%i", m_eFeature, m_iModifier);
    return text;
}
}
