#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27de9e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_INFLUENCE_MAP");
    RegisterEvents();
}

// Linux XP2 RVA 0x27deaa0
const char * Manager::GetName() const {
    return "PlayerInfluenceMap";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27dea80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27dec90
void Manager::OnPlayerInfluenceMapCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x914ba068) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27deb50
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::AI::InfluenceMap::Fill(&pkPlayer->GetInfluenceMap(), &value.data.m_kInfluenceMap);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27deab0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x914ba068;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27debb0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& influenceMap = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditInfluenceMap();
        influenceMap.Update(value.data.m_kInfluenceMap);
        Destroy(uiID);
    }
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27dec30
void Manager::OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(pkEventData->iData1)), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x914ba068, add));
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27dec10
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27dea30
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerTurnActivated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerInfluenceMap::EventStream::Manager::OnPlayerInfluenceMapCacheUpdate));
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
