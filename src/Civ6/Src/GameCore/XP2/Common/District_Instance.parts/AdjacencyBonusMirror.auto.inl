#pragma once
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::District {
inline AutoVariableString AdjacencyBonusMirror::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldToMirror=%i, m_eYieldToGrant=%i, m_iMirrorCount=%i",
        m_eYieldToMirror, m_eYieldToGrant, m_iMirrorCount);
    return text;
}
}
