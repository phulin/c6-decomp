#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Messages {

// XP2 declaration 0x2d21fb0
const char * GetCivicsCommandName(xp2::Type<"GameCore::Messages::CivicsCommand::CivicsCommandType"> eCommand);
} // namespace GameCore::Messages
