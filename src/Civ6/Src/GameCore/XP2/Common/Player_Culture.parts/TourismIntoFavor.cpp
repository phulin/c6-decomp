#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/TourismIntoFavor.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d070
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismIntoFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
