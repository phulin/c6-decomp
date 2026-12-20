#include "GameCore/Messages/CivicsCommand.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d22180
bool GameCore::Messages::CivicsCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21fd0
const char * CivicsCommand::GetInstanceName() { return "CivicsCommand"; }

// Linux XP2 RVA 0x2d22110
GameCore::Messages::BaseMessage * CivicsCommand::CreateMessage() { return new CivicsCommand(); }

} // namespace GameCore::Messages
