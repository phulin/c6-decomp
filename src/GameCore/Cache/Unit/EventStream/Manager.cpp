#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "auto/GameCore/Player/Units.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Unit/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/Unit/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27fe7d0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.cpp",
        40, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ff220
const char * Manager::GetName() const {
    return "Unit";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4992> ms_aEventInstances;

// Linux XP2 RVA 0x27ff200
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff7c0
void Manager::OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff7b0
void Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff7a0
void Manager::OnCivicCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff790
void Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff440
void Manager::OnUnitCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x15d11e18) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27ff460
void Manager::OnUnitCreateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCreate(hEvent, pkEventData->kUnit1, pkEventData->iData1);
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff800
void Manager::OnBarbarianSpottedCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) {
        PublishUpdate(hEvent, pkEventData->kUnit1);
        return;
    }
}

// Linux XP2 RVA 0x27ff7d0
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) {
        PublishUpdate(hEvent, pkEventData->kUnit1);
        return;
    }
}

// Linux XP2 RVA 0x27ff830
void Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) {
        PublishUpdate(hEvent, pkEventData->kUnit1);
        return;
    }
}

// Linux XP2 RVA 0x27ff470
void Manager::OnUnitDestroyEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishDestroy(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff430
void Manager::OnUnitUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::Unit::EventStream
