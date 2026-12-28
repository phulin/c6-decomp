#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityResourceAllocationArray.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerResources/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8970
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.cpp",
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_RESOURCES");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e8b20
const char * Manager::GetName() const {
    return "PlayerResources";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4224> ms_aEventInstances;

// Linux XP2 RVA 0x27e8b00
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerResources::EventStream

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8ce0
void Manager::OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
}

// Linux XP2 RVA 0x27e8d00
void Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto owner = pkEventData->kUnit1.GetOwner();
    const auto valid = GameCore::Player::Manager::GetInstance().IsValid(owner);
    if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
        if (valid) {
            PublishUpdate(hEvent, owner);
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x27e8cc0
void Manager::OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x8b1a1d66) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27e8cb0
void Manager::OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

} // namespace GameCore::Cache::PlayerResources::EventStream
