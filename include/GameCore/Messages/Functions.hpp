#pragma once

#include "GameCore/Messages/CivicsCommand.hpp"

namespace GameCore::Messages {

// XP2 declaration 0x2d21fb0
const char * GetCivicsCommandName(CivicsCommand::CivicsCommandType eCommand);
} // namespace GameCore::Messages
