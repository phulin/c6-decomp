#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"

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
