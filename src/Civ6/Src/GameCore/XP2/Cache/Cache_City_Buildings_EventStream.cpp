#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::CityBuildings::EventStream { class Entry; }

namespace GameCore::Cache::CityBuildings::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>;

// Linux XP2 RVA 0x270e570
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_Buildings_EventStream.cpp"),
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_BUILDINGS");
    RegisterEvents();
}

// Linux XP2 RVA 0x270e750
const char * Manager::GetName() const {
    return "CityBuildings";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x270e730
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x270e950
void Manager::OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x658f2ca0) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x270e760
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x658f2ca0;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x270e870
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditCities().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x270e5c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xe66012a7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe074eef4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingRemoved), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x379681d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnGreatPersonActivated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe05ec908, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityTransfered), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x44855c91, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd559f80d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
}

// Linux XP2 RVA 0x270e800
uint Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkCity->GetOwner();
    value.data.m_id = pkCity->GetID();
    GameCore::Cache::City::Buildings::Fill(&pkCity->GetBuildings(), value.data.m_kValues);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x270e970
void Manager::OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    auto* map = GameCore::Context::Globals::GetMap();
    if (map) {
        auto* plot = map->GetPlot(pkEventData->kLocation);
        if (plot) {
            auto* city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
            if (city) {
                const auto add = Add(city, C6_CACHE_FULL);
                auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
                engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
            }
        }
    }
}

// Linux XP2 RVA 0x270eb30
void Manager::OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
}

// Linux XP2 RVA 0x270e8f0
void Manager::OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
}

// Linux XP2 RVA 0x270e8d0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x270ea10
void Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto owner = pkEventData->kUnit1.GetOwner();
    if (GameCore::Player::Manager::GetInstance().IsValid(owner)) {
        for (auto& city : GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetCities()) {
            const auto id = Add(GameCore::City::CManager::GetCity(city.GetComponentID()), C6_CACHE_FULL);
            GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, id));
        }
    }
}

// Linux XP2 RVA 0x270eb90
void Manager::OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908) && !GameCore::Reporting::Event::IsInBlock(0xd559f80d)) {
        const auto player = static_cast<GameCore::PlayerTypes>(pkEventData->iData1);
        if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
            for (auto& city : GameCore::Player::Manager::GetInstance().GetPlayer(player).GetCities()) {
                const auto id = Add(GameCore::City::CManager::GetCity(city.GetComponentID()), C6_CACHE_FULL);
                GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, id));
            }
        }
    }
}

} // namespace GameCore::Cache::CityBuildings::EventStream
