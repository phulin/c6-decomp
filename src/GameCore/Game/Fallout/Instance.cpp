#include "AutoVariableString.hpp"
#include "GameCore/Game/Fallout/Instance.hpp"
#include "au/GameCore/Game/Fallout/Instance.cpp.h"

namespace GameCore::Game::Fallout {





} // namespace GameCore::Game::Fallout

// Linux XP2 RVA 0x29aa570
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Fallout::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
