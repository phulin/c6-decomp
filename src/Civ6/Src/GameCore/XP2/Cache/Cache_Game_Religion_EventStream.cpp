#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "au/GameCore/Cache/GameReligion/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27684e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Religion_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_RELIGION");
    RegisterEvents();
}

// Linux XP2 RVA 0x2768610
const char * Manager::GetName() const {
    return "GameReligion";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27685f0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameReligion::EventStream

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27687e0
void Manager::OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xe0537466) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::GameReligion::EventStream

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27686c0
uint Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    GameCore::Cache::Game::Religion::Fill(&GameCore::Game::Religion::Get(), ms_aEventInstances[static_cast<unsigned int>(alloc)].data.m_kValues, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2768620
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xe0537466;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2768780
void Manager::OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xe0537466, add));
    }
}

// Linux XP2 RVA 0x2768700
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& religion = GameCore::Cache::Context::EditGame().EditReligion();
        religion.Update(value.data.m_kValues.m_Religions);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2768530
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x565abe26, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x314df199, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x486d648e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
}

} // namespace GameCore::Cache::GameReligion::EventStream

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x2768760
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::GameReligion::EventStream
