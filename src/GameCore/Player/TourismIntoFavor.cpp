#include "GameCore/Player/TourismIntoFavor.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/TourismIntoFavor.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d070
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismIntoFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
