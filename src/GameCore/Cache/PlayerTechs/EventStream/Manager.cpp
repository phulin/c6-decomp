#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "auto/GameAttribute.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerTechs/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ecd90
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.cpp",
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_TECHS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ed360
const char * Manager::GetName() const {
    return "PlayerTechs";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4736> ms_aEventInstances;

// Linux XP2 RVA 0x27ed340
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed530
void Manager::OnPlayerTechCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x3a22caec) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed580
void Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27ed5c0
void Manager::OnResearchYieldChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed410
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkPlayer->GetID();
    auto& techs = pkPlayer->GetTechs();
    GameCore::Cache::Player::Techs::Fill(&techs, value.data.m_kValues, true);
    GameCore::Cache::Player::Techs::GetTurnsLeftForTechs(&techs, value.data.m_TurnsLeftForTech, value.data.m_kValues.m_ScienceYield.Value());
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27ed370
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x3a22caec;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27ed610
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = pkEventData->kUnit1.GetPlayer();
    if (player == static_cast<GameCore::PlayerTypes>(-1)) {
        const auto player2 = pkEventData->kCity1.GetPlayer();
        if (player2 != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishUpdate(hEvent, player2);
            return;
        }
        return;
    }
    PublishUpdate(hEvent, player);
}

// Linux XP2 RVA 0x27ed550
void Manager::OnResearchChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed520
void Manager::OnResearchYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed570
void Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed560
void Manager::OnResearchQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed4a0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& techs = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditTechs();
        techs.Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27ecde0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xdca96e74, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x48062f97, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x4378a305, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchQueueChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf621c5ac, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchCompleted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x90fb33e4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x862d3681, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x77838837, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x44855c91, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd127ff37, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd559f80d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2b1ba0f8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x53f22816, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x10419f1f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe66012a7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe808a01e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc2f385c0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x418bc436, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xef1e2348, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd35e571d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchYieldChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc08fc0f9, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnGoodyHutReward), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x486d648e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6e63a083, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf16721cf, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnResearchChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerTechs::EventStream::Manager::OnPlayerTechCacheUpdate));
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed500
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27ed650
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x3a22caec, add));
}

} // namespace GameCore::Cache::PlayerTechs::EventStream
