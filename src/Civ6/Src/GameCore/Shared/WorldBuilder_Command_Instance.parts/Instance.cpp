#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "au/GameCore/WorldBuilder/Command/Instance.cpp.h"

// Linux XP2 RVA 0x2d5a810
bool GameCore::WorldBuilder::Command::Instance::IsValid() const {
    return true;
}

namespace GameCore::WorldBuilder::Command {
Instance::Instance() = default;
}

namespace GameCore::WorldBuilder::Command {
Instance::~Instance() = default;
}
