#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"
#include "au/GameCore/WorldBuilder/Command/BlockCommand.cpp.h"

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5cd80
bool BlockCommand::CanUndo() const {
    return m_bCanUndo;
}

// Linux XP2 RVA 0x2d5cd70
const char * BlockCommand::GetName() const {
    return "Block Command";
}



} // namespace GameCore::WorldBuilder::Command
