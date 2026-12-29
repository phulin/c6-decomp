#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
namespace GameCore::WorldBuilder::Command {
inline uint BlockCommand::GetType() const {
    return 0x16244647;
}
}
