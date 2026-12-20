#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d21440
bool GameCore::Messages::CityCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21350
const char * CityCommand::GetInstanceName() { return "CityCommand"; }

// Linux XP2 RVA 0x2d213d0
GameCore::Messages::BaseMessage * CityCommand::CreateMessage() { return new CityCommand(); }

} // namespace GameCore::Messages
