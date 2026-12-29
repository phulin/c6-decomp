#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/FeatureUnlock.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::FeatureUnlock & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
