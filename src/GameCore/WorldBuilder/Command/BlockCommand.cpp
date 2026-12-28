#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5cd80
bool BlockCommand::CanUndo() const {
    return m_bCanUndo;
}

// Linux XP2 RVA 0x2d5cd70
const char * BlockCommand::GetName() const {
    return "Block Command";
}

// Linux XP2 RVA 0x2d5d6f0
uint BlockCommand::GetType() const {
    return 0x16244647;
}

} // namespace GameCore::WorldBuilder::Command
