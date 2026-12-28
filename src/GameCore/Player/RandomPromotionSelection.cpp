#include "AutoVariableString.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "au/GameCore/Player/RandomPromotionSelection.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba87f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
