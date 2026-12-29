#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSnapshotStatus.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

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
