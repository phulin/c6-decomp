#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerGovernors/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Linux XP2 RVA 0x27d8e70
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.cpp",
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_GOVERNORS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27d9050
const char * Manager::GetName() const {
    return "PlayerGovernors";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x27d9030
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerGovernors::EventStream

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Linux XP2 RVA 0x27d9230
void Manager::OnPlayerGovernorsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xab584394) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerGovernors::EventStream

namespace GameCore::Cache::PlayerGovernors::EventStream {

} // namespace GameCore::Cache::PlayerGovernors::EventStream

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Linux XP2 RVA 0x27d9260
void Manager::OnGovernorPointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d9250
void Manager::OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d9270
void Manager::OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d9220
void Manager::OnGovernorAppointed(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d9280
void Manager::OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d9290
void Manager::OnGovernorEjected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

} // namespace GameCore::Cache::PlayerGovernors::EventStream
