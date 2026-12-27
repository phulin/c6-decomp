#pragma once
#include "GameCore/Unit/Commands/Command.hpp"
namespace GameCore::Unit::Commands {
inline Command::Command() : eCommand(UnitCommandTypes::NO_COMMAND), iFlags(0) {}
}
