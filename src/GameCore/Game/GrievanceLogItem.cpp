#include "AutoVariableString.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "au/GameCore/Game/GrievanceLogItem.cpp.h"

namespace GameCore::Game {



} // namespace GameCore::Game

// Linux XP2 RVA 0x29867e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GrievanceLogItem & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
