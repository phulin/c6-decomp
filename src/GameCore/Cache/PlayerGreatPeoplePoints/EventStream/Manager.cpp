#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db030
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_GREATPEOPLEPOINTS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27db150
const char * Manager::GetName() const {
    return "PlayerGreatPeoplePoints";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x27db0d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db290
void Manager::OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xd8e21d4e) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db0f0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::GreatPeoplePoints::Fill(&pkPlayer->GetGreatPeoplePoints(), &value.data.m_kVariants, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27db160
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xd8e21d4e;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27db280
void Manager::OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishGreatPeoplePointsCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27db200
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& greatPeoplePoints = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditGreatPeoplePoints();
        greatPeoplePoints.Update(value.data, true);
        Destroy(uiID);
    }
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db260
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27db2b0
void Manager::PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xd8e21d4e, add));
}

// Linux XP2 RVA 0x27db080
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x884c48ce, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnGreatPeoplePointsChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnPlayerGreatPeoplePointsCacheUpdate));
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
