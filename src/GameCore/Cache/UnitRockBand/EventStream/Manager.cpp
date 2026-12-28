#include "GameCore/Events/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitRockBand/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitRockBand::EventStream {

// Linux XP2 RVA 0x28081c0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ROCKBAND");
    RegisterEvents();
}

// Linux XP2 RVA 0x28082f0
const char * Manager::GetName() const {
    return "UnitRockBand";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x28082d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitRockBand::EventStream

namespace GameCore::Cache::UnitRockBand::EventStream {

// Linux XP2 RVA 0x2808500
void Manager::OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xd1cca6fc) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitRockBand::EventStream

namespace GameCore::Cache::UnitRockBand::EventStream {

} // namespace GameCore::Cache::UnitRockBand::EventStream

namespace GameCore::Cache::UnitRockBand::EventStream {

// Linux XP2 RVA 0x28084f0
void Manager::OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::UnitRockBand::EventStream
