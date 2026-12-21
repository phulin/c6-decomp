#include "GameCore/Messages/PlayerSnapshotStatus.hpp"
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

// Linux XP2 RVA 0x2d27760
bool GameCore::Messages::PlayerSnapshotStatus::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerSnapshotStatus::ms_szIntanceName = "PlayerSnapshotStatus";

// Linux XP2 RVA 0x2d27120
PlayerSnapshotStatus::PlayerSnapshotStatus()
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_snapShotProcessed(false),
      m_snapShotType(GameCore::SnapshotTypes::SNAPSHOTREASON_NONE),
      m_isHost(false) {}

// Linux XP2 RVA 0x2d276b0
const char * PlayerSnapshotStatus::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d27720
BaseMessage* PlayerSnapshotStatus::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSnapshotStatus.h",
                29, 51, 0) PlayerSnapshotStatus();
}

} // namespace GameCore::Messages
