#pragma once
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString ChopFeatureBehavior::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeatureType=%i , m_bBan=%i, m_eYield=%i , m_iAmount=%i",
        m_eFeatureType, m_bBan, m_eYield, m_iAmount);
    return text;
}
}
