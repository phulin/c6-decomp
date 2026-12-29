#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString ChopFeatureBehavior::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeatureType=%i , m_bBan=%i, m_eYield=%i , m_iAmount=%i",
        m_eFeatureType, m_bBan, m_eYield, m_iAmount);
    return text;
}
}
