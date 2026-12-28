#include "AutoVariableString.hpp"
#include "GameCore/Player/TourismLocation.hpp"
#include "au/GameCore/Player/TourismLocation.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cf80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
