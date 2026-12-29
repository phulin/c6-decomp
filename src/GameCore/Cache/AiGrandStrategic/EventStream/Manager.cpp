#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceCultureAI.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "Platform/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Events/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "Data/TypedVariantMap.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Manager.hpp"
#include "au/GameCore/Cache/AiGrandStrategic/EventStream/Manager.cpp.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x2706a80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706aa0
const char * Manager::GetName() const {
    return "AI_GrandStrategic";
}

// Linux XP2 RVA 0x2706c60
void Manager::OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x2706c70
void Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x873f4784) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706b50
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    auto& cultureAI = pkPlayer->GetCultureAI();
    auto& grandStrategicAI = pkPlayer->GetGrandStrategicAI();
    auto& researchAI = pkPlayer->GetResearchAI();
    value.data.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::AI::GrandStrategic::Fill(&cultureAI, value.data.m_kValues);
    GameCore::Cache::AI::GrandStrategic::Fill(&grandStrategicAI, value.data.m_kValues);
    GameCore::Cache::AI::GrandStrategic::Fill(&researchAI, value.data.m_kValues);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2706ab0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x873f4784;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27069a0
void Manager::Initialize() {
    GameCore::Cache::Dispatcher::Register(new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.cpp", 34, 51, 0) GameCore::Cache::AiGrandStrategic::EventStream::Manager());
    GameCore::Cache::Dispatcher::RegisterEntryType("AI_GRAND_STRATEGIC");
    RegisterEvents();
}

// Linux XP2 RVA 0x2706be0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditGrandStrategicAI().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27069f0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x80f1366d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnAiUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x48062f97, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnAiUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::AiGrandStrategic::EventStream::Manager::OnPlayerCacheUpdate));
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706c90
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    auto* validPlayer = GameCore::Player::Manager::GetInstance().EditValidPlayer(ePlayer);
    if (validPlayer) {
        const auto add = Add(validPlayer, C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x873f4784, add));
        }
    }
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706c40
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
