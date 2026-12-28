#include "GameCore/Events/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitExperience/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x28016e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_EXPERIENCE");
    RegisterEvents();
}

// Linux XP2 RVA 0x2801810
const char * Manager::GetName() const {
    return "UnitExperience";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x28017f0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801a20
void Manager::OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x1cb66348) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801a10
void Manager::OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::UnitExperience::EventStream
