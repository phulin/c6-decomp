#include "GameCore/Messages/GameTurnComplete.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d233c0
bool GameCore::Messages::GameTurnComplete::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23350
const char * GameTurnComplete::GetInstanceName() { return "GameTurnComplete"; }

// Linux XP2 RVA 0x2d23380
GameCore::Messages::BaseMessage * GameTurnComplete::CreateMessage() { return new GameTurnComplete(); }

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d232a0
void GameCore::Messages::GameTurnComplete::Init(GameCore::PlayerTypes value) { this->m_ePlayer = value; }
