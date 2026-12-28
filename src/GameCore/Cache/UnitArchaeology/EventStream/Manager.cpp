#include "GameCore/Events/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitArchaeology/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {

// Linux XP2 RVA 0x27fce50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ARCHAEOLOGY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27fcf50
const char * Manager::GetName() const {
    return "UnitArchaeology";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27fcf30
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitArchaeology::EventStream

namespace GameCore::Cache::UnitArchaeology::EventStream {

// Linux XP2 RVA 0x27fd160
void Manager::OnUnitArchaeologyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x397e135b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitArchaeology::EventStream

namespace GameCore::Cache::UnitArchaeology::EventStream {

} // namespace GameCore::Cache::UnitArchaeology::EventStream

namespace GameCore::Cache::UnitArchaeology::EventStream {

// Linux XP2 RVA 0x27fd150
void Manager::OnUnitArchaeologyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::UnitArchaeology::EventStream
