#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "au/GameCore/Cache/City/EventStream/Manager.cpp.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.parts/EventEntryVector.hpp"
#include "au/GameCore/Cache/City/EventStream/Entries.cpp.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "au/GameCore/Cache/City/EventStream/Entry.cpp.h"

// Linux XP2 RVA 0x2715d30
void GameCore::Cache::City::EventStream::Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_EventStream.cpp"),
        44, 51, 0) GameCore::Cache::City::EventStream::Manager);
    Dispatcher::RegisterEntryType("CITY");
    RegisterEvents();
}

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x27169b0
const char * Manager::GetName() const {
    return "City";
}

// Linux XP2 RVA 0x2716df0
void Manager::OnCityRemovedFromMap(uint event, const GameCore::Events::EventData1 * data, const ::Data::TypedVariantMap *) {
    PublishDestroy(event, data->kCity1);
}

// Linux XP2 RVA 0x27175f0
static void PublishCityCacheCreate(GameCore::Player::ComponentID id) {
    const auto* city = GameCore::City::CManager::GetCity(id);
    const auto idInStream = Manager::Add(Command::CREATE, city, false);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        0xfa5b1159, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
    GameCore::Cache::CityBuildQueue::EventStream::Manager::PublishUpdate(0x2842ce14, id);
    GameCore::Cache::CityCitizens::EventStream::Manager::PublishUpdate(0xe808a01e, id);
    GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(
        0xe5999d60, static_cast<PlayerTypes>(id.GetPlayer()));
    GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(
        0x20f2116e, static_cast<PlayerTypes>(id.GetPlayer()));
}

// Linux XP2 RVA 0x2717690
static void PublishCityCacheUpdate(uint event, GameCore::Player::ComponentID id) {
    if (!id.IsValid()) return;
    const auto idInStream = Manager::Add(Command::UPDATE, GameCore::City::CManager::GetCity(id), C6_CACHE_FULL);
    if (idInStream == ~0u) return;
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        event, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
}

// Linux XP2 RVA 0x2717700
static void PublishPlayerCityCacheUpdate(uint event, PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;
    const auto& owner = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    for (const auto& city : owner.GetCities())
        PublishCityCacheUpdate(event, city.GetComponentID());
}

// Linux XP2 RVA 0x2715d80
void Manager::RegisterEvents() {
    Dispatcher::Register(0xe66012a7, OnBuildingChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7c83dae, OnBuildingAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0xe074eef4, OnBuildingAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0xfa5b1159, OnCityAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0x2b1ba0f8, OnCityFocusChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x53f22816, OnCityRemovedFromMap, OnCityCacheUpdate);
    Dispatcher::Register(0xe808a01e, OnCityFocusChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xc2f385c0, OnCityWorkerChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd4820ab3, OnCityNameChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x30fbf8d2, OnCityPropertyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x10419f1f, OnCityPopulationChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x51c84cba, OnReligionChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x99e85ec6, OnReligionFollowersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x418bc436, OnCityMadePurchase, OnCityCacheUpdate);
    Dispatcher::Register(0xef1e2348, OnCityYieldModifiersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xe5b20b82, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x30ae2a3d, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xb1a27578, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xc3183902, OnDistrictChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7bbbe6e0, OnCapitalCityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1d103404, OnCityCommandStarted, OnCityCacheUpdate);
    Dispatcher::Register(0x5d706996, OnTradeRouteActivityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x14deda5a, OnTradeRouteActivityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7dddaff1, OnWarDeclared, OnCityCacheUpdate);
    Dispatcher::Register(0x41d2c9c0, OnPeaceMade, OnCityCacheUpdate);
    Dispatcher::Register(0xf621c5ac, OnResearchCompleted, OnCityCacheUpdate);
    Dispatcher::Register(0x44855c91, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd127ff37, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd559f80d, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x379681d, OnGreatPersonActivated, OnCityCacheUpdate);
    Dispatcher::Register(0xa235ddf7, OnAiAdvisorUpdated, OnCityCacheUpdate);
    Dispatcher::Register(0xc08fc0f9, OnGoodyHutReward, OnCityCacheUpdate);
    Dispatcher::Register(0xde2d2813, OnCityOccupationChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1153df52, OnPlayerResourceChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xe05ec908, OnCityTransfered, OnCityCacheUpdate);
    Dispatcher::Register(0xcf9c73f1, OnGovernorAssigned, OnCityCacheUpdate);
    Dispatcher::Register(0xdb0807b6, OnGovernorEstablished, OnCityCacheUpdate);
    Dispatcher::Register(0xcb6c9e05, OnGovernorChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x8c6b2399, OnGovernorPromoted, OnCityCacheUpdate);
    Dispatcher::Register(0x89de2474, OnCityLoyaltyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x242e68c, OnCulturalIdentityConversionOutcomeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x312df0f6, OnCulturalIdentityPerturnFromModifiersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x2c333ac8, OnPlayerAgeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xa7e78c7a, OnPlayerDarkAgeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x5a1081ff, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0xe0e14d36, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0x697de853, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0xe869c8ff, OnRandomEvent, OnCityCacheUpdate);
    Dispatcher::Register(0xd210fbfb, OnCityPowerChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1a71e9f0, OnGreatWorkChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x9648f000, OnGreatWorkChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x6e63a083, OnPlayerTurnEnd, OnCityCacheUpdate);
    Dispatcher::Register(0xf16721cf, OnPlayerTurnEnd, OnCityCacheUpdate);
}

// Linux XP2 RVA 0x2716d90
void Manager::OnCityAddedToMap(unsigned, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheCreate(data->kCity1);
}

// Linux XP2 RVA 0x2716dc0
void Manager::OnCityFocusChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e30
void Manager::OnCityNameChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e60
void Manager::OnCityPropertyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e00
void Manager::OnCityWorkerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e90
void Manager::OnCityPopulationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f20
void Manager::OnCityMadePurchase(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f50
void Manager::OnCityYieldModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716c90
void Manager::OnBuildingChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908)) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716d00
void Manager::OnBuildingAddedToMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (Reporting::Event::IsInBlock(0xe05ec908)) return;
    const auto* plot = GameCore::Map::GetInstance().GetPlot(data->kLocation);
    if (!plot) return;
    const auto* city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (city) PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2716ec0
void Manager::OnReligionChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716ef0
void Manager::OnReligionFollowersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f80
void Manager::OnImprovementChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    const auto* plot = Context::GetMap().GetPlot(location);
    const auto* city = City::Manager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (city) PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2717020
void Manager::OnDistrictChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    if (const auto* city = GameCore::City::CManager::GetCityAt(location))
        PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2717580
void Manager::OnPlayerTurnEnd(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717090
void Manager::OnCapitalCityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27170c0
void Manager::OnCityCommandStarted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27170f0
void Manager::OnTradeRouteActivityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
    PublishCityCacheUpdate(event, data->kCity2);
}

// Linux XP2 RVA 0x2717140
void Manager::OnWarDeclared(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData2));
}

// Linux XP2 RVA 0x2717160
void Manager::OnPeaceMade(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData2));
}

// Linux XP2 RVA 0x2717180
void Manager::OnResearchCompleted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717190
void Manager::OnPolicyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0xd559f80d))
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27171d0
void Manager::OnGreatPersonActivated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->kUnit1.GetOwner()));
}

// Linux XP2 RVA 0x27171f0
void Manager::OnAiAdvisorUpdated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717200
void Manager::OnGoodyHutReward(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717240
void Manager::OnCityOccupationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717280
void Manager::OnPlayerResourceChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0x1153df52))
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27172c0
void Manager::OnCityTransfered(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!data->kCity1.IsValid()) return;
    for (PlayerTypes player : Player::Manager::GetInstance().GetAliveIDs()) PublishPlayerCityCacheUpdate(event, player);
}

// Linux XP2 RVA 0x2717320
void Manager::OnGovernorAssigned(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173a0
void Manager::OnGovernorChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173b0
void Manager::OnGovernorPromoted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717360
void Manager::OnGovernorEstablished(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173c0
void Manager::OnCityLoyaltyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717400
void Manager::OnCulturalIdentityConversionOutcomeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717440
void Manager::OnCulturalIdentityPerturnFromModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717480
void Manager::OnPlayerAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717490
void Manager::OnPlayerDarkAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27174a0
void Manager::OnEmergencyUpdate(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27174b0
void Manager::OnRandomEvent(unsigned event, const Events::EventData1*, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, Context::GetLocalPlayer());
}

// Linux XP2 RVA 0x27174d0
void Manager::OnCityPowerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717500
void Manager::OnGreatWorkChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
    if (data->kCity2.IsValid()) PublishCityCacheUpdate(event, data->kCity2);
}

// Linux XP2 RVA 0x2716ce0
void Manager::OnCityCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == static_cast<uint>(Type::STREAM_TYPE)) Process(event.kStreamID.uiID);
}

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

// Linux XP2 RVA 0x2717f10
Entry::Common::Common() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f20
Entry::Growth::Growth() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f30
Entry::Culture::Culture() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f40
Entry::Gold::Gold() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f50
Entry::Religion::Religion() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f60
Entry::Districts::Districts() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f70
Entry::Trade::Trade() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f80
Entry::CulturalIdentity::CulturalIdentity() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f90
Entry::Power::Power() : m_eCommand{} {}

// Linux XP2 RVA 0x2717fa0
Entry::CityAi::CityAi() : m_eCommand{} {}

} // namespace GameCore::Cache::City::EventStream
