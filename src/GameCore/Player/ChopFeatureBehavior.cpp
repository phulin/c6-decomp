#include "AutoVariableString.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "au/GameCore/Player/ChopFeatureBehavior.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2b32e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ChopFeatureBehavior & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
