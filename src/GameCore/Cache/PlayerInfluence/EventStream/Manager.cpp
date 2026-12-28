#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerInfluence/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {

// Linux XP2 RVA 0x27e0370
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_INFLUENCE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e0630
const char * Manager::GetName() const {
    return "PlayerInfluence";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 6144> ms_aEventInstances;

// Linux XP2 RVA 0x27e0610
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerInfluence::EventStream

namespace GameCore::Cache::PlayerInfluence::EventStream {

// Linux XP2 RVA 0x27e0810
void Manager::OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishInfluenceCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
    PublishInfluenceCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData2));
}

// Linux XP2 RVA 0x27e07e0
void Manager::OnPlayerInfluenceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x2c0ff2f9) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerInfluence::EventStream

namespace GameCore::Cache::PlayerInfluence::EventStream {

} // namespace GameCore::Cache::PlayerInfluence::EventStream

namespace GameCore::Cache::PlayerInfluence::EventStream {

// Linux XP2 RVA 0x27e0830
void Manager::OnInfluenceChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kCity1.IsValid()) {
        PublishInfluenceCacheUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

// Linux XP2 RVA 0x27e0800
void Manager::OnLevyCounterChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishInfluenceCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27e07d0
void Manager::OnInfluenceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishInfluenceCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

} // namespace GameCore::Cache::PlayerInfluence::EventStream
