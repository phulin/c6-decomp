#include "GameCore/Player/BuildingFavor.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/BuildingFavor.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BuildingFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
