#pragma once
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
namespace GameCore::City::Commands {
inline Command::Command() : eCommand(CityCommandTypes::NO_CITY_COMMAND), iFlags(0) {}
}
