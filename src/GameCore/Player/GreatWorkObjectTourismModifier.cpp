#include "AutoVariableString.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "au/GameCore/Player/GreatWorkObjectTourismModifier.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d0c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
