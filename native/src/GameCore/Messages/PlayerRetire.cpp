#include "GameCore/Messages/PlayerRetire.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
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

// Linux XP2 RVA 0x2d27110
bool GameCore::Messages::PlayerRetire::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerRetire::ms_szIntanceName = "PlayerRetire";

// Linux XP2 RVA 0x2d270a0
const char * PlayerRetire::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26fb0
PlayerRetire::PlayerRetire()
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d270d0
BaseMessage* PlayerRetire::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerRetire.h",
                28, 51, 0) PlayerRetire();
}

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d27020
void GameCore::Messages::PlayerRetire::Init(GameCore::PlayerTypes value) { this->m_ePlayer = value; }
