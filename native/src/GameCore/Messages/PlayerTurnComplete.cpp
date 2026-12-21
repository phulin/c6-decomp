#include "GameCore/Messages/PlayerTurnComplete.hpp"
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

// Linux XP2 RVA 0x2d28130
bool GameCore::Messages::PlayerTurnComplete::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerTurnComplete::ms_szIntanceName = "PlayerTurnComplete";

// Linux XP2 RVA 0x2d27a80
PlayerTurnComplete::PlayerTurnComplete()
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eReason(Reason::NONE) {}

// Linux XP2 RVA 0x2d28080
const char * PlayerTurnComplete::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d280f0
BaseMessage* PlayerTurnComplete::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h",
                31, 51, 0) PlayerTurnComplete();
}

} // namespace GameCore::Messages
