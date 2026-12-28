#include "AutoVariableString.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "au/GameCore/Player/ProposedPromotion.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba8840
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ProposedPromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
