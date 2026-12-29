#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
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

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5d600
bool BlockCommand::IsClosed() const {
    return m_bIsClosed;
}

} // namespace GameCore::WorldBuilder::Command
