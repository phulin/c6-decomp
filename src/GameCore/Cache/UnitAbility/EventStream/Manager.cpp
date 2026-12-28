#include "GameCore/Events/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitAbility/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb280
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ABILITY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27fb380
const char * Manager::GetName() const {
    return "UnitAbility";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27fb360
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb580
void Manager::OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xf23d3447) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb570
void Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

} // namespace GameCore::Cache::UnitAbility::EventStream
