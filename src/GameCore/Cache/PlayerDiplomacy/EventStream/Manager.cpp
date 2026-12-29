#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerDiplomacy/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Linux XP2 RVA 0x27cf400
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Diplomacy_EventStream.cpp"),
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_DIPLOMACY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27cf6f0
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 71168> ms_aEventInstances;

// Linux XP2 RVA 0x27cf6d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Linux XP2 RVA 0x27cf950
void Manager::OnDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cf930
void Manager::OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData2));
}

// Linux XP2 RVA 0x27cf910
void Manager::OnPlayerDiplomacyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x233209fd) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27cf900
void Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnAllPlayerDiplomacyChanged(hEvent, pkEventData, pkEventVariantMap);
}

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Linux XP2 RVA 0x27cf7a0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    GameCore::Cache::PlayerDiplomacy::EventStream::Entry entry;
    entry.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::Diplomacy::Fill(&pkPlayer->GetDiplomacy(), entry.m_kValues);
    GameCore::Cache::AI::Diplomatic::Fill(&pkPlayer->GetDiplomaticAI(), entry.m_kAIValues);
    return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>(entry)));
}

// Linux XP2 RVA 0x27cf8e0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27cf700
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x233209fd;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27cf960
void Manager::OnAllPlayerDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAliveIDs()) {
        PublishUpdate(hEvent, instance);
    }
}

// Linux XP2 RVA 0x27cf860
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& player = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer);
        auto& diplomacy = player.EditDiplomacy();
        diplomacy.Update(value.data, true);
        auto& diplomaticAI = player.EditDiplomaticAI();
        diplomaticAI.Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27cf9c0
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer) && GameCore::Player::Manager::GetInstance().IsValid(ePlayer)) {
        const auto add = Add(&GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer), C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x233209fd, add));
        }
    }
}

// Linux XP2 RVA 0x27cf450
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x21535587, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnTurnBegin), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x133d411c, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9a285e8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7dddaff1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x41d2c9c0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x14410052, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xeaa9d373, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3b09d4be, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x52e2805c, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnAllPlayerDiplomacyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7989583f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnDiplomacyPairUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerDiplomacy::EventStream::Manager::OnPlayerDiplomacyCacheUpdate));
}

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
