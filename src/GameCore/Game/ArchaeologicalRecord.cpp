#include "AutoVariableString.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "au/GameCore/Game/ArchaeologicalRecord.cpp.h"

namespace GameCore::Game {







} // namespace GameCore::Game

// Linux XP2 RVA 0x29605c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ArchaeologicalRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
