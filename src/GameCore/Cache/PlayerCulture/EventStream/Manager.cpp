#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerCulture/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cbd50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.cpp",
        32, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_CULTURE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27cc3f0
const char * Manager::GetName() const {
    return "PlayerCulture";
}

} // namespace GameCore::Cache::PlayerCulture::EventStream

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cc6e0
void Manager::PublishUpdate(uint hEvent, PlayerTypes ePlayer) {
    auto* player = GameCore::Player::Manager::GetInstance().EditValidPlayer(ePlayer);
    if (!player) return;
    const auto id = Add(player, false);
    if (id == ~0u) return;
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        hEvent, GameCore::Events::CacheEventStreamID(0x3afc843a, id));
}

} // namespace GameCore::Cache::PlayerCulture::EventStream

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cc690
void Manager::OnCultureChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

// Linux XP2 RVA 0x27cc5e0
void Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc670
void Manager::OnCivicsUnlocked(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc680
void Manager::OnCultureUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc5b0
void Manager::OnCultureYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc5f0
void Manager::OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27cc630
void Manager::OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27cc5c0
void Manager::OnPlayerCultureCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x3afc843a) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerCulture::EventStream
