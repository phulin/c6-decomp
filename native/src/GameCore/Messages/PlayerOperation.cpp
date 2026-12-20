#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d26fa0
bool GameCore::Messages::PlayerOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d26ee0
const char * PlayerOperation::GetInstanceName() { return "PlayerOperation"; }

// Linux XP2 RVA 0x2d26f30
GameCore::Messages::BaseMessage * PlayerOperation::CreateMessage() { return new PlayerOperation(); }

} // namespace GameCore::Messages
