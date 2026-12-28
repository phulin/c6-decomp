#include "AutoVariableString.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "au/GameCore/Player/BasePromotion.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba8890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BasePromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
