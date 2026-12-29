#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameCore/Player/TourismLocation.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cf80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
