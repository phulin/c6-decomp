#pragma once
#include "GameCore/Player/FeatureUnlock.hpp"
namespace GameCore::Player {
inline FeatureUnlock::FeatureUnlock()
    : m_eFeature(FeatureTypes(-1)), m_eCivic(CivicTypes(-1)) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString FeatureUnlock::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeature=%i, m_eCivic=%i", m_eFeature, m_eCivic);
    return text;
}
}
