#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Interfaces/VariantParameters.hpp"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IContext1.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Exports/Game.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Exports/Map.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Exports/CityCommands.hpp"
#include "GameCore/Exports/CityOperations.hpp"
#include "auto/GameCore/Context/Instance.inl"
#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Exports/GameCapabilities.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/InstancePlayers.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Exports/UnitCommands.hpp"
#include "GameCore/Exports/UnitOperations.hpp"
#include "GameCore/Exports/WorldBuilder.hpp"
#include "auto/GameCore/Game/Instance.inl"
#include "GameCore/Exports/YieldManager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.inl"
#include "Data/VariantValue.inl"
#include "GameCore/Stopwatch.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Interfaces/ICalendar1.hpp"
#include "GameCore/Interfaces/ICityCommands1.hpp"
#include "GameCore/Interfaces/ICityOperations1.hpp"
#include "GameCore/Interfaces/IDefinitions1.hpp"
#include "GameCore/Interfaces/IDiplomacyManager1.hpp"
#include "GameCore/Interfaces/IGame1.hpp"
#include "GameCore/Interfaces/IGameAsynch1.hpp"
#include "GameCore/Interfaces/IGameCapabilities1.hpp"
#include "GameCore/Interfaces/IMap1.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlayerVisibilityManager1.hpp"
#include "GameCore/Interfaces/IScriptSystemUtility1.hpp"
#include "GameCore/Interfaces/IUnitCommands1.hpp"
#include "GameCore/Interfaces/IUnitOperations1.hpp"
#include "GameCore/Interfaces/IWorldBuilder1.hpp"
#include "GameCore/Interfaces/IYieldManager1.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/GamePaused.hpp"
#include "GameCore/Messages/GameUpdate.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerConnectionChange.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/PlayerRetire.hpp"
#include "GameCore/Messages/PlayerSnapshotStatus.hpp"
#include "GameCore/Messages/PlayerSwap.hpp"
#include "GameCore/Messages/PlayerTurnComplete.hpp"
#include "GameCore/Messages/PlayerTurnUnready.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Allocator.hpp"
#include "Platform/Memory.hpp"
#include "Platform/SourcePaths.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Exports/Context.cpp.h"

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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

} // namespace GameCore::Exports

namespace GameCore::Exports {











} // namespace GameCore::Exports

namespace GameCore::Exports {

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
#include "GameCore/Serializer/Result.hpp"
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
