#include "AutoVariableString.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "au/GameCore/Player/BannedDiploActionsSpecificCivilizations.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1670
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BannedDiploActionsSpecificCivilizations & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
