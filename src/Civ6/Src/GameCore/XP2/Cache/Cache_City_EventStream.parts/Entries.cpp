#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.parts/EventEntryVector.hpp"
#include "au/GameCore/Cache/City/EventStream/Entries.cpp.h"

namespace GameCore::Cache::City::EventStream {

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x2716a60
uint Manager::Add(Command eCommand, const GameCore::City::Instance* pkCity, bool bChildObjects) {
    if (pkCity) {
        const auto id = ms_aEventInstances.Alloc();
        auto& entry = ms_aEventInstances[id].data;
        Instance::Fill(pkCity, entry.m_kCommon.m_kValues);
        entry.m_kCommon.m_eCommand = eCommand;
        Growth::Fill(&pkCity->GetGrowth(), entry.m_kGrowth.m_kValues);
        entry.m_kGrowth.m_eCommand = Command::UPDATE;
        Culture::Fill(&pkCity->GetCulture(), entry.m_kCulture.m_kValues);
        entry.m_kCulture.m_eCommand = Command::UPDATE;
        Gold::Fill(&pkCity->GetGold(), entry.m_kGold.m_kValues);
        entry.m_kGold.m_eCommand = Command::UPDATE;
        Religion::Fill(&pkCity->GetReligion(), entry.m_kReligion.m_kValues);
        entry.m_kReligion.m_eCommand = Command::UPDATE;
        Districts::Fill(&pkCity->GetDistricts(), entry.m_kDistricts.m_kValues);
        entry.m_kDistricts.m_eCommand = Command::UPDATE;
        Trade::Fill(&pkCity->GetTrade(), entry.m_kTrade.m_kValues);
        entry.m_kTrade.m_eCommand = Command::UPDATE;
        CulturalIdentity::Fill(&pkCity->GetCulturalIdentity(), entry.m_kCulturalIdentity.m_kValues);
        entry.m_kCulturalIdentity.m_eCommand = Command::UPDATE;
        Power::Fill(&pkCity->GetPower(), entry.m_kPower.m_kValues);
        entry.m_kPower.m_eCommand = Command::UPDATE;
        if (pkCity->HasCityBuildAI()) {
            AI::CityBuild::Fill(&pkCity->GetCityBuildAI(), entry.m_kCityAi.m_kValues);
            entry.m_kCityAi.m_eCommand = Command::UPDATE;
        }
        entry.m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
        return id;
    }
    return EventEntryVector::INVALID_KEY;
}

// Linux XP2 RVA 0x2716c10
void Manager::Process(uint uiID) {
    if (!ms_aEventInstances.is_element_valid(uiID)) return;
    const auto& entry = ms_aEventInstances[uiID].data;
    Context::EditPlayer(entry.m_kCommon.m_kValues.m_kVariants.m_eOwner).EditCities().Update(entry, true);
    Destroy(uiID);
}

// Linux XP2 RVA 0x2716c70
void Manager::Destroy(uint uiID) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x2716990
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x2716c80
void Manager::Clear() {
    ms_aEventInstances.clear();
}

// Linux XP2 RVA 0x27169c0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    System::EventStream::EntryStatus kStatus;
    kList.push_back(kStatus);
    kList.back().m_hType = static_cast<uint>(Type::STREAM_TYPE);
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

} // namespace GameCore::Cache::City::EventStream
