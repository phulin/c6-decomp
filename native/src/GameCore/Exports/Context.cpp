#include "GameCore/Exports/Context.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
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
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Exports {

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

// Linux XP2 RVA 0x2c7e490
GameCore::Interfaces::ContextUpdateResult Context::Update(bool bIsRunning) {
    if (!bIsRunning) GameCore::Game::Autoplay::Manager::Update();
    return Interfaces::ContextUpdateResult::NONE;
}

} // namespace GameCore::Exports
