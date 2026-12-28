#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerReligion/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e5b20
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.cpp",
        32, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_RELIGION");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e6140
const char * Manager::GetName() const {
    return "PlayerReligion";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x27e6120
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerReligion::EventStream

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e6350
void Manager::OnPlayerReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x8618ce6) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerReligion::EventStream

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e6310
void Manager::OnFaithChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishReligionCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27e63d0
void Manager::OnFaithChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishReligionCacheUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

// Linux XP2 RVA 0x27e6390
void Manager::OnFaithChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (GameCore::Reporting::Event::IsInBlock(0xe05ec908)) return;
    PublishReligionCacheUpdate(hEvent, pkEventData->kUnit1.GetPlayer());
}

} // namespace GameCore::Cache::PlayerReligion::EventStream

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e6370
void Manager::OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishReligionCacheUpdate(hEvent, pkEventData->kDistrict1.GetPlayer());
}

// Linux XP2 RVA 0x27e6420
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = pkEventData->kUnit1.GetPlayer();
    if (player == static_cast<GameCore::PlayerTypes>(-1)) {
        const auto player2 = pkEventData->kCity1.GetPlayer();
        if (player2 != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishReligionCacheUpdate(hEvent, player2);
            return;
        }
        return;
    }
    PublishReligionCacheUpdate(hEvent, player);
}

} // namespace GameCore::Cache::PlayerReligion::EventStream
