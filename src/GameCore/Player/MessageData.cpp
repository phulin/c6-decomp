#include "GameCore/Player/MessageData.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/MessageData.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab13f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MessageData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
