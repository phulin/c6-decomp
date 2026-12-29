#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "au/GameCore/Player/ResolutionEffectRefund.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a671b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
