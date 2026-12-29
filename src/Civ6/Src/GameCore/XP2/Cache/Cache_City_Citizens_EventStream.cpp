#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Cache/CityCitizens/EventStream/Manager.cpp.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.parts/EventEntryVector.hpp"
#include "au/GameCore/Cache/CityCitizens/EventStream/Entries.cpp.h"

namespace GameCore::Cache::CityCitizens::EventStream {

// Linux XP2 RVA 0x2710770
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_Citizens_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_CITIZENS");
    RegisterEvents();
}

// Linux XP2 RVA 0x2710870
const char * Manager::GetName() const {
    return "CityCitizens";
}

// Linux XP2 RVA 0x2710a90
void Manager::PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID) {
    const auto * pkCity = GameCore::City::CManager::GetCity(kID);
    if (pkCity) {
        const auto id = Add(pkCity, C6_CACHE_FULL);
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
            hEvent, GameCore::Events::CacheEventStreamID(0x878f03af, id));
    }
}

// Linux XP2 RVA 0x2710a70
void Manager::OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x878f03af) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x2710a10
void Manager::OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x878f03af, add));
}

// Linux XP2 RVA 0x27107c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xe808a01e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x67001fe1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate));
}

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x2710920
uint Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    const auto id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    entry.m_ePlayer = pkCity->GetOwner();
    entry.m_id = pkCity->GetID();
    City::Citizens::Fill(&pkCity->GetCitizens(), entry.m_kValues);
    return id;
}

// Linux XP2 RVA 0x2710850
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::CityCitizens::EventStream

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"

namespace GameCore::Cache::CityCitizens::EventStream {

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x878f03af;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::Process(uint id) {
    if (!ms_aEventInstances.is_element_valid(id)) return;
    const auto& entry = ms_aEventInstances[id].data;
    Context::EditPlayer(entry.m_ePlayer).EditCities().Update(entry, true);
    Destroy(id);
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, id);
}

} // namespace GameCore::Cache::CityCitizens::EventStream
#endif
