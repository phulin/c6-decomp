#include "AutoVariableString.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "au/GameCore/Player/PromiseData.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1350
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PromiseData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
