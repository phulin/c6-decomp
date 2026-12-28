#include "GameCore/Player/BeliefYield.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/BeliefYield.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2b61790
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BeliefYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
