#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitTrade/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809d00
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_TRADE");
    RegisterEvents();
}

// Linux XP2 RVA 0x2809dc0
const char * Manager::GetName() const {
    return "UnitTrade";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x2809da0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809fd0
void Manager::OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x6e4da9b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809fc0
void Manager::OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::UnitTrade::EventStream
