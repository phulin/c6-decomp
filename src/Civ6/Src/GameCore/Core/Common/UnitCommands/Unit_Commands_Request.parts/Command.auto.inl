#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
namespace GameCore::Unit::Commands {
inline Command::Command() : eCommand(UnitCommandTypes::NO_COMMAND), iFlags(0) {}
}
