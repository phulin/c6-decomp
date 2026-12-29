#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"

#include <utility>

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d61550
// Linux XP2 RVA 0x2d61680
// Linux XP2 RVA 0x2d617b0
// Linux XP2 RVA 0x2d618f0
// Linux XP2 RVA 0x2d61a20
// Linux XP2 RVA 0x2d61b50
// Linux XP2 RVA 0x2d61c80
// Linux XP2 RVA 0x2d61db0
// Linux XP2 RVA 0x2d61f00
// Linux XP2 RVA 0x2d62030
// Linux XP2 RVA 0x2d6e6f0
template<class CommandType, class... Args>
bool Manager::Do(Args&&... args) {
    InstancePtr command(new (Platform::GetMemBlockType(),
                             "../../../Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h",
                             76, 51, 0) CommandType(std::forward<Args>(args)...));
    if (command->Redo()) {
        Add(command);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Command
