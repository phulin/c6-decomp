#pragma once

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2702e90
inline ExecuteScript::ClassParameters * ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters *>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
