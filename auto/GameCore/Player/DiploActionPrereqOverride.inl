#pragma once
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DiploActionPrereqOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eWarType=%i, m_eCivicType=%i, m_eTechType=%i",
        m_eDiploAction, m_eCivicType, m_eTechType);
    return text;
}
}
