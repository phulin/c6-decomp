#include "GameCore/Messages/PlayerSwap.hpp"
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
#include "GameCore/Messages/BaseMessage.inl"

// Linux XP2 RVA 0x2d27a70
bool GameCore::Messages::PlayerSwap::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerSwap::ms_szIntanceName = "PlayerSwap";

// Linux XP2 RVA 0x2d27770
PlayerSwap::PlayerSwap()
    : BaseMessage(HashValue, GetInstanceName()),
      m_firstPlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_secondPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d27a00
const char * PlayerSwap::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d27a30
BaseMessage* PlayerSwap::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h",
                29, 51, 0) PlayerSwap();
}

} // namespace GameCore::Messages
