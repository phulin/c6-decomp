#pragma once
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString BannedDiploActionsSpecificCivilizations::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDiplocation=%i, m_eCivilization=%i", m_eDiploAction, m_eCivilization);
    return text;
}
}
