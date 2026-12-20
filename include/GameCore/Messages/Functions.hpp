#pragma once

#include "GameCore/Messages/CivicsCommand.hpp"

namespace GameCore::Messages {

const char * GetCivicsCommandName(CivicsCommand::CivicsCommandType eCommand);
} // namespace GameCore::Messages
