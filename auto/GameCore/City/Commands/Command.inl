#pragma once
#include "GameCore/City/Commands/Command.hpp"
namespace GameCore::City::Commands {
inline Command::Command() : eCommand(CityCommandTypes::NO_CITY_COMMAND), iFlags(0) {}
}
