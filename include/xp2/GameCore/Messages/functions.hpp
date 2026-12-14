#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Messages {

// XP2 declaration 0x2d21fb0
const char * GetCivicsCommandName(xp2::Type<"GameCore::Messages::CivicsCommand::CivicsCommandType"> eCommand);
} // namespace xp2::GameCore::Messages
