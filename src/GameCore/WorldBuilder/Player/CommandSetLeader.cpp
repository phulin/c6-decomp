#include "GameCore/WorldBuilder/Player/CommandSetLeader.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetLeader.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d010
const char * CommandSetLeader::GetName() const {
    return "Set Player Leader";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d020
bool CommandSetLeader::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d1d0
bool CommandSetLeader::CanUndo() const {
    return IsValidPlayerID();
}

} // namespace GameCore::WorldBuilder::Player
