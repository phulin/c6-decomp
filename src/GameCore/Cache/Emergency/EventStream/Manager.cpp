#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/Emergency/EventStream/Type.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Emergency/EventStream/ManagerEntry.hpp"
#include "GameCore/Cache/Emergency/EventStream/InstanceEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Emergency/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/Emergency/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728870
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.cpp",
        36, 51, 0) Manager);
    Dispatcher::RegisterEntryType("EMERGENCY_INSTANCE");
    Dispatcher::RegisterEntryType("EMERGENCY_MANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x2728b90
const char * Manager::GetName() const {
    return "Emergency";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<InstanceEntry>, 384> ms_aInstanceEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ManagerEntry>, 1024> ms_aManagerEventInstances;

// Linux XP2 RVA 0x2728b60
void Manager::Uninitialize() {
    ms_aInstanceEventInstances.destroy();
    ms_aManagerEventInstances.destroy();
}

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728e70
void Manager::OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728eb0
void Manager::OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e50
void Manager::OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e90
void Manager::OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728ea0
void Manager::OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e80
void Manager::OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e60
void Manager::OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Emergency::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::Emergency::EventStream
