#include "GameCore/Unit/Commands/Command.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2021b80
Command::Command() : eCommand(UnitCommandTypes::NO_COMMAND), iFlags(0) {}

} // namespace GameCore::Unit::Commands
