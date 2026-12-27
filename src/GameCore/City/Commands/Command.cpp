#include "GameCore/City/Commands/Command.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x1fe6f80
Command::Command() : eCommand(CityCommandTypes::NO_CITY_COMMAND), iFlags(0) {}

} // namespace GameCore::City::Commands
