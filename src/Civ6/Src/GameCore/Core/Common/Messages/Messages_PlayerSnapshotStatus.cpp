#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSnapshotStatus.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "au/GameCore/Messages/PlayerSnapshotStatus.cpp.h"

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

// Linux XP2 RVA 0x2d271c0
void PlayerSnapshotStatus::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) > 63u) {
        return;
    }

    GameCore::Context::Instance* context =
        GameCore::Context::Globals::GetContext();
    const GameCore::Configuration::Player::Instance& playerConfiguration =
        context->GetConfiguration().GetPlayerConfiguration(
            static_cast<unsigned int>(m_ePlayer));

    context = GameCore::Context::Globals::GetContext();
    if (!context->GetConfiguration().IsNetworkMultiplayer()) {
        return;
    }

    if (m_snapShotProcessed) {
        if (m_snapShotType == GameCore::SnapshotTypes::SNAPSHOTREASON_HOTJOIN ||
            m_snapShotType == GameCore::SnapshotTypes::SNAPSHOTREASON_LOADGAME) {
            if (GameCore::Context::Globals::GetLocalPlayer() == m_ePlayer) {
                return;
            }

            Localization::String message;
            message = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_CONNECTED"));
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            summary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_CONNECTED_TT"));
            summary << playerConfiguration.GetPlayerName();

            GameCore::Reporting::Notification::Send(
                GameCore::Context::Globals::GetLocalPlayer(),
                0x15d8627au,
                GameCore::Player::ComponentID(
                    m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
                message, summary);
        } else if (m_snapShotType ==
                   GameCore::SnapshotTypes::SNAPSHOTREASON_RESYNC) {
            if (GameCore::Context::Globals::GetLocalPlayer() == m_ePlayer) {
                return;
            }

            Localization::String message;
            message = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_RESYNC_COMPLETE"));
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            summary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_RESYNC_COMPLETE_TT"));
            summary << playerConfiguration.GetPlayerName();

            GameCore::Reporting::Notification::Send(
                GameCore::Context::Globals::GetLocalPlayer(),
                0x8578b1f0u,
                GameCore::Player::ComponentID(
                    m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
                message, summary);
        }
    } else {
        if (GameCore::Context::Globals::GetLocalPlayer() == m_ePlayer) {
            return;
        }

        Localization::String message;
        message = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_DESYNCED"));
        message << playerConfiguration.GetPlayerName();
        Localization::String summary;
        summary = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_DESYNCED_TT"));
        summary << playerConfiguration.GetPlayerName();

        GameCore::Reporting::Notification::Send(
            GameCore::Context::Globals::GetLocalPlayer(),
            0x32adab1eu,
            GameCore::Player::ComponentID(
                m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
            message, summary);
    }
}

// Linux XP2 RVA 0x2d275e0
void PlayerSnapshotStatus::PutInBufferBody(
    Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    Serialization::EnumToStream(kStream, m_snapShotType);
    kStream << m_snapShotProcessed;
    kStream << m_isHost;
}

// Linux XP2 RVA 0x2d27630
void PlayerSnapshotStatus::SetFromBufferBody(
    Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    Serialization::EnumFromStream(kStream, m_snapShotType);
    kStream >> m_snapShotProcessed;
    kStream >> m_isHost;
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d27680
void PlayerSnapshotStatus::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, snapShotProcessed=%i, snapShotType=%i", m_ePlayer, m_snapShotProcessed, m_snapShotType);
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

PlayerSnapshotStatus::PlayerSnapshotStatus(
    GameCore::PlayerTypes ePlayer, bool snapshotProcessed,
    GameCore::SnapshotTypes snapshotType, bool isHost)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_snapShotProcessed(snapshotProcessed),
      m_snapShotType(snapshotType),
      m_isHost(isHost) {}
}
#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
namespace GameCore::Messages {
inline const char * PlayerSnapshotStatus::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerSnapshotStatus::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_PlayerSnapshotStatus.h"),
                29, 51, 0) PlayerSnapshotStatus();
}

} // namespace GameCore::Messages
