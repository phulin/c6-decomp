#include "GameCore/Player/CasusBelliData.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/CasusBelliData.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CasusBelliData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
