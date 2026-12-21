#include "GameCore/Messages/PlayerConnectionChange.hpp"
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

// Linux XP2 RVA 0x2d26c00
bool GameCore::Messages::PlayerConnectionChange::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerConnectionChange::ms_szIntanceName = "PlayerConnectionChange";

// Linux XP2 RVA 0x2d264f0
PlayerConnectionChange::PlayerConnectionChange()
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_bConnecting(false),
      m_bkicked(false) {}

// Linux XP2 RVA 0x2d26b90
const char * PlayerConnectionChange::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26bc0
BaseMessage* PlayerConnectionChange::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h",
                33, 51, 0) PlayerConnectionChange();
}

} // namespace GameCore::Messages
