#include "AutoVariableString.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "au/GameCore/Player/BannedDiploActionsSpecificCivilizations.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8f20
AutoVariableString BannedDiploActionsSpecificCivilizations::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDiplocation=%i, m_eCivilization=%i", m_eDiploAction, m_eCivilization);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1670
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BannedDiploActionsSpecificCivilizations & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
