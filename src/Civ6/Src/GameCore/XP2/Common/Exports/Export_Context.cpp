#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Exports { class Context; }

namespace GameCore::Exports {

using ContextArray = eastl::vector<GameCore::Exports::Context *, eastl::allocator>;

} // namespace GameCore::Exports

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

enum class CloudNotificationVariantKeys : uint { MatchID = static_cast<uint>(-1209524872), MatchName = static_cast<uint>(-902163392), };

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IContext.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameAsynch.h"
#include "Civ6/Src/GameCore/Core/Common/Export_GameCapabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_WorldBuilder.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_YieldManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Shared/Stopwatch.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICalendar.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDefinitions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDiplomacyManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGame.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameAsynch.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCapabilities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IWorldBuilder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerRetire.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSnapshotStatus.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.inl"

#include <EASTL/string.h>

namespace GameCore::Exports {

#ifndef _MSC_VER
// Linux XP2 RVA 0x2c7c690
void Context::Free(void * p) {
    Platform::Free(p);
}

// Linux XP2 RVA 0x2c7c6b0
void * Context::Allocate(size_t bytes) {
    return Platform::Malloc(bytes,
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.cpp",
        251, 51, 0);
}
#endif

// Linux XP2 RVA 0x2c7cf10
GameCore::Interfaces::ICalendar1* Context::GetCalendar() {
    return new Calendar();
}

// Linux XP2 RVA 0x2c7cf50
GameCore::Interfaces::IDefinitions1* Context::GetDefinitions() {
    return new Definitions();
}

// Linux XP2 RVA 0x2c7cf90
GameCore::Interfaces::IDiplomacyManager1* Context::GetDiplomacyManager() {
    return new DiplomacyManager();
}

// Linux XP2 RVA 0x2c7d0c0
void Context::PostInitialize(bool bWasLoad) {
    m_pkContext->PostInitialize(bWasLoad);
}

// Linux XP2 RVA 0x2c7d310
void Context::ReceiveMessage(int sender, ::Serialization::MemoryIStream& kStream) {
    Messages::Manager::ReceiveMessage(sender, kStream);
}

// Linux XP2 RVA 0x2c7d320
void Context::QueueMessage(int sender, ::Serialization::MemoryIStream& kStream) {
    Messages::Manager::QueueMessage(sender, kStream);
}

// Linux XP2 RVA 0x2c7d330
void Context::ProcessMessages() {
    Messages::Manager::ProcessMessages();
}

// Linux XP2 RVA 0x2c7d340
bool Context::HasPendingMessages() {
    return Messages::Manager::HasPendingMessages();
}

// Linux XP2 RVA 0x2c7d350
bool Context::SetMessageRecording(bool bState) {
    const bool previous = Messages::Manager::IsRecording();
    Messages::Manager::SetRecording(bState);
    return previous;
}

// Linux XP2 RVA 0x2c7d370
bool Context::IsMessageRecording() {
    return Messages::Manager::IsRecording();
}

// Linux XP2 RVA 0x2c7d380
bool Context::SetMessagePlayback(bool bState) {
    const bool previous = Messages::Manager::IsPlayback();
    Messages::Manager::SetPlayback(bState);
    return previous;
}

// Linux XP2 RVA 0x2c7d3a0
bool Context::IsMessagePlayback() {
    return Messages::Manager::IsPlayback();
}

// Linux XP2 RVA 0x2c7d3b0
bool Context::HasMessagesToPlayback() {
    return Messages::Manager::HasPlayback();
}

// Linux XP2 RVA 0x2c7d3c0
bool Context::LoadMessageRecorderState(::Serialization::IStream& loadStream) {
    return Messages::Manager::ReadRecordQueue(loadStream);
}

// Linux XP2 RVA 0x2c7d420
bool Context::IsWorldBuilderActive() {
    return m_pkContext->GetWorldBuilder().IsActive();
}

// Linux XP2 RVA 0x2c7d490
void Context::RequestAction(GameCore::ActionTypes eAction, GameCore::PlayerTypes eRequester) {
    Context::RequestAction(eAction, eRequester, Interfaces::VariantParameters());
}

// Linux XP2 RVA 0x2c7d4f0
void Context::RequestAction(GameCore::ActionTypes eAction, GameCore::PlayerTypes eRequester,
                            const GameCore::Interfaces::VariantParameters& kParameters) {
    using Reason = Events::TurnRequest::RequestSubTypes;
    using Reporting::Notification::Send;
    using Reporting::Notification::Type;
    if (Context::IsWorldBuilderActive()) return;
    PlayerTypes requestPlayerID = eRequester;
    if (requestPlayerID == PlayerTypes::NO_PLAYER)
        requestPlayerID = GameCore::Context::Globals::GetLocalPlayer();

    switch (eAction) {
    case ActionTypes::ACTION_ENDTURN: {
        Reason eReason = Reason::NONE;
        if (const auto* parameter = kParameters.FindVariant(0x34bfb075))
            eReason = static_cast<Reason>(Utilities::GetNumberOrHash(parameter));
        Messages::PlayerTurnComplete message(requestPlayerID, eReason);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_CONNECT: {
        Messages::PlayerConnectionChange message(requestPlayerID, true, false);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_DISCONNECT: {
        const auto* parameter = kParameters.FindVariant(0xf1995fd1);
        const bool kicked = parameter && static_cast<bool>(*parameter);
        Messages::PlayerConnectionChange message(requestPlayerID, false, kicked);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_SWAP: {
        const auto* parameter = kParameters.FindVariant(0xaad94993);
        int targetPlayerID = parameter ? static_cast<int>(*parameter) : -1;
        Messages::PlayerSwap message(requestPlayerID, static_cast<PlayerTypes>(targetPlayerID));
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_SNAPSHOT_REQUESTED: {
        Messages::PlayerSnapshotStatus message(requestPlayerID, false, SnapshotTypes::SNAPSHOTREASON_NONE, false);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_SNAPSHOT_PROCESSED: {
        SnapshotTypes snapshotType = SnapshotTypes::SNAPSHOTREASON_LOADGAME;
        if (const auto* parameter = kParameters.FindVariant(0xcbc644a2))
            snapshotType = static_cast<SnapshotTypes>(static_cast<int>(*parameter));
        const auto* parameter = kParameters.FindVariant(0x4726fb97);
        const bool isHost = parameter && static_cast<bool>(*parameter);
        Messages::PlayerSnapshotStatus message(requestPlayerID, true, snapshotType, isHost);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_PLAYER_MOD_STATUS: {
        const auto* remaining = kParameters.FindVariant(0xd04fb732);
        const int modsRemaining = remaining ? static_cast<int>(*remaining) : 0;
        const auto* required = kParameters.FindVariant(0x9789ca06);
        const int modsRequired = required ? static_cast<int>(*required) : 0;
        const auto& player = m_pkContext->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(eRequester));
        Data::TypedVariantVectorMap values;
        Localization::String message;
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_MOD_STATUS"));
        message << player.GetPlayerName();
        Localization::String summary;
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_MOD_STATUS_TT"));
        summary << player.GetPlayerName();
        summary << modsRemaining;
        summary << modsRequired;
        Send(Context::GetLocalPlayer(), Type(0x22b21ce1), message, summary, values);
        break;
    }
    case ActionTypes::ACTION_HOST_MIGRATION_STARTED: {
        Data::TypedVariantVectorMap values;
        Localization::String message;
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_HOST_MIGRATION"));
        Localization::String summary;
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_HOST_MIGRATION_TT"));
        Send(Context::GetLocalPlayer(), Type(0xb6299d35), message, summary, values);
        break;
    }
    case ActionTypes::ACTION_HOST_MIGRATION_FINISHED: {
        if (eRequester != PlayerTypes::NO_PLAYER) {
            Data::TypedVariantVectorMap values;
            const auto& player = m_pkContext->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(eRequester));
            Localization::String message;
            message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_HOST_CHANGED"));
            Localization::String summary;
            summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_HOST_CHANGED_TT"));
            summary << player.GetPlayerName();
            Send(Context::GetLocalPlayer(), Type(0x48f3b58c), message, summary, values);
        }
        break;
    }
    case ActionTypes::ACTION_PLAYBYCLOUD_YOURTURN: {
        eastl::string gameName;
        const auto* parameter = kParameters.FindVariant(0xcfcadc3e);
        if (parameter) {
            if (const char* name = static_cast<const char*>(*parameter)) gameName = name;
        }
        int notifyType = 0;
        parameter = kParameters.FindVariant(0x6065b5cf);
        if (parameter) notifyType = static_cast<int>(*parameter);
        int matchID = -1;
        parameter = kParameters.FindVariant(0xf4eda5cb);
        if (parameter) matchID = static_cast<int>(*parameter);
        Localization::String message;
        Localization::String summary;
        if (notifyType == 1) {
            message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_YOURTURN"));
            summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_YOURTURN_TT"));
        } else if (notifyType == 2) {
            message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_GAMEREADY"));
            summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_GAMEREADY_TT"));
        }
        summary << gameName.c_str();
        Data::TypedVariantVectorMap values;
        values.SetVariant(0xb7e81d78, matchID);
        values.SetVariant(0xca3a1440, gameName.c_str());
        Send(Context::GetLocalPlayer(), Type(0xd3e96b9d), message, summary, values);
        break;
    }
    case ActionTypes::ACTION_PLAYBYCLOUD_NEWCOMPLETE: {
        eastl::string gameName;
        const auto* parameter = kParameters.FindVariant(0xcfcadc3e);
        if (parameter) {
            if (const char* name = static_cast<const char*>(*parameter)) gameName = name;
        }
        int matchID = -1;
        parameter = kParameters.FindVariant(0xf4eda5cb);
        if (parameter) matchID = static_cast<int>(*parameter);
        Data::TypedVariantVectorMap values;
        values.SetVariant(0xb7e81d78, matchID);
        values.SetVariant(0xca3a1440, gameName.c_str());
        const auto& kPlayerConfig = m_pkContext->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(eRequester));
        Localization::String message;
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_UNSEENCOMPLETE"));
        Localization::String summary;
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_PLAYBYCLOUD_UNSEENCOMPLETE_TT"));
        summary << gameName.c_str();
        Send(Context::GetLocalPlayer(), Type(0xf089a5f9), message, summary, values);
        break;
    }
    case ActionTypes::ACTION_RETIRE: {
        Messages::PlayerRetire message(requestPlayerID);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_GAME_UPDATE: {
        const auto* initial = kParameters.FindVariant(0xc4af951d);
        const bool initialProcessing = initial && static_cast<bool>(*initial);
        const auto* count = kParameters.FindVariant(0xef0eacf9);
        const uint passes = count ? static_cast<uint>(*count) : 1;
        Messages::GameUpdate message(requestPlayerID, initialProcessing, passes);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_GAME_PAUSED: {
        const auto* parameter = kParameters.FindVariant(0x86c5b7d8);
        const bool paused = parameter && static_cast<bool>(*parameter);
        Messages::GamePaused message(paused);
        Messages::Manager::BroadcastMessage(message);
        break;
    }
    case ActionTypes::ACTION_UNREADYTURN:
        if (GameCore::Player::Processor::RequestTurnUnready(requestPlayerID, Reason::APP_UI)) {
            Messages::PlayerTurnUnready message(requestPlayerID);
            Messages::Manager::BroadcastMessage(message);
        }
        break;
    default:
        break;
    }
}

// Linux XP2 RVA 0x2c7e2c0
void Context::RequestUnitOperation(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters) {
    Cache::Unit::Manager::RequestOperation(kUnit, eOperation, kParameters);
}

// Linux XP2 RVA 0x2c7e2d0
void Context::RequestCityOperation(
    const GameCore::Player::ComponentID& kCity,
    GameCore::City::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters) {
    if (eOperation == GameCore::City::Operations::Types::BUILD)
        Cache::City::Manager::RequestOperation(kCity, eOperation, kParameters);
}

// Linux XP2 RVA 0x2c7e2f0
void Context::RequestPlayerOperation(
    GameCore::PlayerTypes ePlayer,
    GameCore::Player::Operations::Types::TypeHash eOperation,
    const GameCore::Interfaces::VariantParameters& kParameters) {
    if (ePlayer < PlayerTypes(0) || ePlayer >= PlayerTypes::MAX_PLAYERS) return;
    const auto& player = Cache::Player::Manager::GetInstance().GetPlayer(ePlayer);
    if (!player.IsTurnActive() && eOperation != GameCore::Player::Operations::Types::START_OBSERVER_MODE) return;

    GameCore::Player::Operations::Request request;
    GameCore::Player::Operations::Manager::MakeRequest(ePlayer, eOperation, kParameters, &request);
    Messages::PlayerOperation message(ePlayer, request);
    Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x2c7e490
GameCore::Interfaces::ContextUpdateResult Context::Update(bool bIsRunning) {
    if (!bIsRunning) GameCore::Game::Autoplay::Manager::Update();
    return Interfaces::ContextUpdateResult::NONE;
}

// Linux XP2 RVA 0x2c7cab0
GameCore::PlayerTypes Context::GetLocalObserver() const {
    auto* game = m_pkContext->GetGame();
    if (game) {
        if (game->IsInitialized()) return game->GetLocalObserver();
        return static_cast<GameCore::PlayerTypes>(-1);
    }
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2c7ca80
GameCore::PlayerTypes Context::GetLocalPlayer() const {
    auto* game = m_pkContext->GetGame();
    if (game) {
        if (game->IsInitialized()) return game->GetLocalPlayer();
        return static_cast<GameCore::PlayerTypes>(-1);
    }
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2c7ca70
int Context::GetMaxPlayers() const {
    return 64;
}

// Linux XP2 RVA 0x2c7c9a0
void Context::Initialize() {
    m_pkContext->Initialize();
}

// Linux XP2 RVA 0x2c7c9d0
bool Context::InitializeDatabase(::Database::IDatabaseConnection1 * db) const {
    return m_pkContext->InitializeDatabase(db);
}

// Linux XP2 RVA 0x2c7d0b0
bool Context::InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors) {
    return m_pkContext->InitializeNewGame(pkSourceConfig, pkErrors);
}

// Linux XP2 RVA 0x2c7d220
void Context::InitializeSyncRandomSeed(int iSeed) {
    m_pkContext->InitializeSyncRandomSeed(iSeed);
}

// Linux XP2 RVA 0x2c7e3d0
void Context::InitializeTuner() {
    m_pkContext->GetTuner().Initialize();
}

// Linux XP2 RVA 0x2c7d2e0
GameCore::Serializer::Result Context::InitializeVisualState() {
    m_pkContext->InitializeVisualState();
    return static_cast<GameCore::Serializer::Result>(0);
}

// Linux XP2 RVA 0x2c7c9b0
bool Context::IsInitialied() {
    if (m_pkContext) return m_pkContext->IsInitialized();
    return false;
}

// Linux XP2 RVA 0x2c7d290
void Context::OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, ::Data::TypedVariantKeyedContainer * pkValues) {
    GameCore::Messages::Manager::OnSaveComplete(eResult, eType, eStateType, bIsAutosave, pkValues);
}

// Linux XP2 RVA 0x2c7d230
GameCore::Serializer::Result Context::Save(::Serialization::OStream & saveStream) {
    return m_pkContext->Write(saveStream);
}

// Linux XP2 RVA 0x2c7d080
void Context::SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig) {
    m_pkContext->SetConfiguration(kSourceConfig);
}

// Linux XP2 RVA 0x2c7c9f0
void Context::SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    GameCore::Context::Globals::SetEngineUtility(pkInterface);
}

// Linux XP2 RVA 0x2c7c9e0
bool Context::ValidateDatabase(::Database::IDatabaseConnection1 * db) const {
    return m_pkContext->ValidateDatabase(db);
}

// Linux XP2 RVA 0x2c7d410
void Context::CachingEventPlaybackComplete() {
    GameCore::Cache::Dispatcher::CachingEventPlaybackComplete();
}

// Linux XP2 RVA 0x2c7d280
bool Context::EnableCacheUpdates(bool bState) {
    return GameCore::Cache::Dispatcher::EnableUpdates(bState);
}

// Linux XP2 RVA 0x2c7cb90
const GameCore::Interfaces::IGame1 * Context::GetCacheGame() const {
    return new GameCore::Exports::Game(&GameCore::Cache::Context::GetGame());
}

// Linux XP2 RVA 0x2c7cc40
const GameCore::Interfaces::IMap1 * Context::GetCacheMap() const {
    return new GameCore::Exports::Map(&GameCore::Cache::Context::GetMap());
}

// Linux XP2 RVA 0x2c7cd00
const GameCore::Interfaces::IPlayer1 * Context::GetCachePlayer(GameCore::PlayerTypes ePlayer) const {
    auto* validPlayer = GameCore::Cache::Context::GetValidPlayer(ePlayer);
    if (validPlayer) return new GameCore::Exports::Player(validPlayer);
    return nullptr;
}

// Linux XP2 RVA 0x2c7cdc0
const GameCore::Interfaces::IPlayerVisibilityManager1 * Context::GetCachePlayerVisibilityManager() const {
    return new GameCore::Exports::PlayerVisibilityManager(&GameCore::Cache::Context::GetPlayerVisibility());
}

// Linux XP2 RVA 0x2c7ce90
GameCore::Interfaces::ICityCommands1 * Context::GetCityCommands() {
    return new GameCore::Exports::CityCommands();
}

// Linux XP2 RVA 0x2c7ced0
GameCore::Interfaces::ICityOperations1 * Context::GetCityOperations() {
    return new GameCore::Exports::CityOperations();
}

// Linux XP2 RVA 0x2c7cae0
GameCore::Interfaces::IGame1 * Context::GetGame() {
    auto* game = m_pkContext->GetGame();
    if (game) {
        if (game->IsInitialized()) return new GameCore::Exports::Game(game);
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7cb40
GameCore::Interfaces::IGameAsynch1 * Context::GetGameAsynch() {
    auto* game = m_pkContext->GetGame();
    if (game) return new GameCore::Exports::GameAsynch(game);
    return nullptr;
}

// Linux XP2 RVA 0x2c7d030
GameCore::Interfaces::IGameCapabilities1 * Context::GetGameCapabilities() {
    return new GameCore::Exports::GameCapabilities(m_pkContext->GetCapabilities());
}

// Linux XP2 RVA 0x2c7cc80
GameCore::Interfaces::IPlayer1 * Context::GetPlayer(GameCore::PlayerTypes ePlayer) {
    auto* game = m_pkContext->GetGame();
    if (game) {
        if (game->IsInitialized()) {
            auto* validPlayer = game->GetPlayerManager().EditValidPlayer(ePlayer);
            if (validPlayer) return new GameCore::Exports::Player(validPlayer);
            return nullptr;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7ce50
GameCore::Interfaces::IUnitCommands1 * Context::GetUnitCommands() {
    return new GameCore::Exports::UnitCommands();
}

// Linux XP2 RVA 0x2c7ce10
GameCore::Interfaces::IUnitOperations1 * Context::GetUnitOperations() {
    return new GameCore::Exports::UnitOperations();
}

// Linux XP2 RVA 0x2c7d440
GameCore::Interfaces::IWorldBuilder1 * Context::GetWorldBuilder() {
    return new GameCore::Exports::WorldBuilder(&m_pkContext->GetWorldBuilder());
}

// Linux XP2 RVA 0x2c7cfd0
GameCore::Interfaces::IYieldManager1 * Context::GetYieldManager() {
    return new GameCore::Exports::YieldManager(&m_pkContext->GetGame()->EditMap().GetImprovementYields());
}

// Linux XP2 RVA 0x2c7d3e0
void Context::UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren) {
    GameCore::Cache::Context::EditInstance().UpdateCache(kID, bUpdateChildren);
}

// Linux XP2 RVA 0x2c7d3d0
void Context::UpdateCache(const GameCore::Events::CacheEventData & kEvent) {
    GameCore::Cache::Dispatcher::Receive(kEvent);
}

// Linux XP2 RVA 0x2c7d090
const Data::TypedVariantMap & Context::GetConfiguration() const {
    return m_pkContext->GetConfiguration().GetRootValues();
}

// Linux XP2 RVA 0x2c7cbd0
GameCore::Interfaces::IMap1 * Context::GetMap() {
    auto* game = m_pkContext->GetGame();
    if (game && game->IsInitialized()) return new GameCore::Exports::Map(&game->GetMap());
    return nullptr;
}

// Linux XP2 RVA 0x2c7cd50
GameCore::Interfaces::IPlayerVisibilityManager1 * Context::GetPlayerVisibilityManager() {
    auto* game = m_pkContext->GetGame();
    if (game && game->IsInitialized()) return new GameCore::Exports::PlayerVisibilityManager(&game->GetMap().GetPlayerVisibility());
    return nullptr;
}

// Linux XP2 RVA 0x2c7c7c0
void * Context::QueryInterface(::Types::GUID guidInterface) {
    if (!(guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId()) && !(guidInterface == GameCore::Interfaces::IContext1::GetInterfaceId())) return nullptr;
    return this;
}

// Linux XP2 RVA 0x2c7d170
bool Context::ResolveDependentValues(::Data::TypedVariantMap * pkConfig) {
    GameCore::Configuration::Game::Instance config(pkConfig, false);
    return GameCore::Game::Initializer::ResolveDependentValues(config);
}

// Linux XP2 RVA 0x2c7d120
bool Context::ResolveRandomValues(::Data::TypedVariantMap * pkConfig) {
    GameCore::Configuration::Game::Instance config(pkConfig, false);
    return GameCore::Game::Initializer::ResolveRandomValues(config);
}

// Linux XP2 RVA 0x2c7d0d0
bool Context::ResolveScriptedValues(::Data::TypedVariantMap * pkConfig) {
    GameCore::Configuration::Game::Instance config(pkConfig, false);
    return GameCore::Game::Initializer::ResolveScriptedValues(config);
}

// Linux XP2 RVA 0x2c7d1c0
bool Context::SetCivilizationDefaults(::Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer) {
    return GameCore::Configuration::Game::Instance(pkConfig, false).EditPlayerConfiguration(static_cast<unsigned int>(ePlayer)).SetCivilizationDefaults();
}

// Linux XP2 RVA 0x2c7e4a0
void Context::SetProfileParameter(uint uiParameter, const ::Data::TypedVariant & kValue) {
    if (uiParameter != 0x8654a066) {
        if (uiParameter == 0xe30f371e) {
            GameCore::Stopwatch::SetGlobalEnabled(static_cast<bool>(kValue));
            return;
        }
        return;
    }
    GameCore::Stopwatch::SetLoggingDepth(static_cast<int>(kValue));
}

// Linux XP2 RVA 0x2c7d300
void Context::ShutdownGame() {
    m_pkContext->ShutdownGame();
}

// Linux XP2 RVA 0x2c7c7a0
void Context::Uninitialize() {
    if (IsInitialied()) m_pkContext->Uninitialize();
}

// Linux XP2 RVA 0x2c7e480
void Context::WriteHistoryLog() {

}

// Linux XP2 RVA 0x2c7c6d0
Context::Context() : m_pkContext(nullptr) {
#ifdef _MSC_VER
    m_pkContext = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON(R"(Exports\Export_Context.cpp)"),
                       107, 51, 0) GameCore::XP2::Context::Instance();
#else
    m_pkContext = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.cpp", 114, 51, 0) GameCore::XP2::Context::Instance();
#endif
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Exports {

Serializer::Result Context::Load(::Serialization::IStream& input) {
    const bool previous = EnableCacheUpdates(false);
    const auto result = m_pkContext->Read(input);
    EnableCacheUpdates(previous);
    return result;
}

Serializer::Result Context::RestoreVisualState() {
    const bool previous = EnableCacheUpdates(false);
    m_pkContext->RestoreVisualState();
    EnableCacheUpdates(previous);
    return Serializer::Result::OK;
}

void Context::StartupGame() {
    m_pkContext->StartupGame();
}

// Linux XP2 0x2c7e4e0 returns immediately.
void Context::SetProfileParameters(uint, const Interfaces::VariantParameters&) {}

} // namespace GameCore::Exports
#endif

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7e3b0
bool Context::CanStartPlayerOperation(
    GameCore::PlayerTypes ePlayer,
    GameCore::Player::Operations::Types::TypeHash eOperation,
    const GameCore::Interfaces::VariantParameters& kParameters,
    const bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) {
    return GameCore::Player::Operations::Manager::CanStart(
        ePlayer, eOperation, kParameters, bIsExclusionTest, pkResults);
}

} // namespace GameCore::Exports
