#include "GameCore/Player/FeatureUnlock.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/FeatureUnlock.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::FeatureUnlock & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
