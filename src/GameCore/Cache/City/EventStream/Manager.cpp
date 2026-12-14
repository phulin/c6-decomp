#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/functions.hpp"
#include "GameCore/Reporting/Event/functions.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/map/instance.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include <EASTL/list.h>
#include <optional>

namespace GameCore::Cache::City::EventStream {

static constexpr unsigned cityType = 0xe431107f;
static std::optional<Owners> owners;
KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 21504> ms_aEventInstances;

// Linux XP2 RVA 0x2715d30
void Manager::Initialize(const Owners& context) {
    owners.emplace(context);
    Dispatcher::Register(new Manager);
    Dispatcher::RegisterEntryType("CITY");
    RegisterEvents();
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

// Linux XP2 RVA 0x2716990
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
    owners.reset();
}

// Linux XP2 RVA 0x27169a0
void Manager::UnregisterEvents() {}

// Linux XP2 RVA 0x27169b0
const char* Manager::GetName() const {
    return "City";
}

// Linux XP2 RVA 0x27169c0
void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.emplace_back();
    auto& status = list.back();
    status.m_hType = cityType;
    status.m_uiAllocated = ms_aEventInstances.size();
    status.m_uiReserved = ms_aEventInstances.capacity();
    status.m_uiNodeSize = ms_aEventInstances.entry_size();
    status.m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

template<class Component>
static void fillChild(auto& child, const auto* source, auto&... args) {
    Component::Fill(source, child.m_kValues, args...);
    child.m_eCommand = Command::UPDATE;
}

// Linux XP2 RVA 0x2716a60
unsigned Manager::Add(Command command, const GameCore::City::Instance* city, bool) {
    /* XP2 assembly
    0x2716a60: push   rbp
    0x2716a61: push   r15
    0x2716a63: push   r14
    0x2716a65: push   rbx
    0x2716a66: push   rax
    0x2716a67: mov    rbx,rsi
    0x2716a6a: mov    r15d,edi
    0x2716a6d: test   rbx,rbx
    0x2716a70: je     2716bfb
    0x2716a76: lea    rbp,[rip+0x14eb1c3]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716a7d: mov    rdi,rbp
    0x2716a80: call   1ec7420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::Alloc()@plt>
    0x2716a85: mov    r14d,eax
    0x2716a88: mov    rdi,rbp
    0x2716a8b: mov    esi,r14d
    0x2716a8e: call   1e52ff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::operator[](unsigned int)@plt>
    0x2716a93: mov    rbp,rax
    0x2716a96: lea    rsi,[rbp+0x8]
    0x2716a9a: mov    rdi,rbx
    0x2716a9d: call   1f31c10 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values&)@plt>
    0x2716aa2: mov    DWORD PTR [rbp+0x0],r15d
    0x2716aa6: mov    rdi,rbx
    0x2716aa9: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x2716aae: lea    rsi,[rbp+0xa4]
    0x2716ab5: mov    rdi,rax
    0x2716ab8: call   1ef4020 <GameCore::Cache::City::Growth::Fill(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values&)@plt>
    0x2716abd: mov    DWORD PTR [rbp+0xa0],0x3
    0x2716ac7: mov    rdi,rbx
    0x2716aca: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2716acf: lea    rsi,[rbp+0x144]
    0x2716ad6: mov    rdi,rax
    0x2716ad9: call   1ef5370 <GameCore::Cache::City::Culture::Fill(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values&)@plt>
    0x2716ade: mov    DWORD PTR [rbp+0x140],0x3
    0x2716ae8: mov    rdi,rbx
    0x2716aeb: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2716af0: lea    rsi,[rbp+0x160]
    0x2716af7: mov    rdi,rax
    0x2716afa: call   1e35700 <GameCore::Cache::City::Gold::Fill(GameCore::City::Gold const*, GameCore::Cache::City::Gold::Values&)@plt>
    0x2716aff: mov    DWORD PTR [rbp+0x15c],0x3
    0x2716b09: mov    rdi,rbx
    0x2716b0c: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2716b11: lea    rsi,[rbp+0x170]
    0x2716b18: mov    rdi,rax
    0x2716b1b: call   1e4a850 <GameCore::Cache::City::Religion::Fill(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values&)@plt>
    0x2716b20: mov    DWORD PTR [rbp+0x168],0x3
    0x2716b2a: mov    rdi,rbx
    0x2716b2d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2716b32: lea    rsi,[rbp+0x1cc]
    0x2716b39: mov    rdi,rax
    0x2716b3c: call   1fb1150 <GameCore::Cache::City::Districts::Fill(GameCore::City::Districts const*, GameCore::Cache::City::Districts::Values&)@plt>
    0x2716b41: mov    DWORD PTR [rbp+0x1c8],0x3
    0x2716b4b: mov    rdi,rbx
    0x2716b4e: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x2716b53: lea    rsi,[rbp+0x1e0]
    0x2716b5a: mov    rdi,rax
    0x2716b5d: call   1e4db00 <GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)@plt>
    0x2716b62: mov    DWORD PTR [rbp+0x1d8],0x3
    0x2716b6c: mov    rdi,rbx
    0x2716b6f: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2716b74: lea    rsi,[rbp+0x2a8]
    0x2716b7b: mov    rdi,rax
    0x2716b7e: call   1faf6d0 <GameCore::Cache::City::CulturalIdentity::Fill(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values&)@plt>
    0x2716b83: mov    DWORD PTR [rbp+0x2a0],0x3
    0x2716b8d: mov    rdi,rbx
    0x2716b90: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x2716b95: lea    rsi,[rbp+0x390]
    0x2716b9c: mov    rdi,rax
    0x2716b9f: call   1fb62c0 <GameCore::Cache::City::Power::Fill(GameCore::City::Power const*, GameCore::Cache::City::Power::Values&)@plt>
    0x2716ba4: mov    DWORD PTR [rbp+0x388],0x3
    0x2716bae: mov    rdi,rbx
    0x2716bb1: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x2716bb6: test   al,al
    0x2716bb8: je     2716bdb
    0x2716bba: mov    rdi,rbx
    0x2716bbd: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2716bc2: lea    rsi,[rbp+0x428]
    0x2716bc9: mov    rdi,rax
    0x2716bcc: call   1ee6f50 <GameCore::Cache::AI::CityBuild::Fill(GameCore::AI::CityBuild const*, GameCore::Cache::AI::CityBuild::Values&)@plt>
    0x2716bd1: mov    DWORD PTR [rbp+0x420],0x3
    0x2716bdb: add    rbp,0x4d8
    0x2716be2: mov    rdi,rbx
    0x2716be5: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2716bea: xor    edx,edx
    0x2716bec: xor    ecx,ecx
    0x2716bee: mov    rdi,rbp
    0x2716bf1: mov    rsi,rax
    0x2716bf4: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x2716bf9: jmp    2716c01
    0x2716bfb: mov    r14d,0xffffffff
    0x2716c01: mov    eax,r14d
    0x2716c04: add    rsp,0x8
    0x2716c08: pop    rbx
    0x2716c09: pop    r14
    0x2716c0b: pop    r15
    0x2716c0d: pop    rbp
    0x2716c0e: ret
    */
    if (!city) return ms_aEventInstances.INVALID_KEY;
    const auto id = ms_aEventInstances.Alloc();
    Entry& entry = ms_aEventInstances[id].data;
    Instance::Fill(city, entry.m_kCommon.m_kValues, owners->transfers);
    entry.m_kCommon.m_eCommand = command;

    // XP2 fills the children even when bChildObjects is false.
    const auto& identity = owners->transfers.pressure;
    fillChild<Growth>(entry.m_kGrowth, &city->GetGrowth(), identity.economic);
    fillChild<Culture>(entry.m_kCulture, &city->GetCulture(), owners->border, identity.economic);
    fillChild<Gold>(entry.m_kGold, &city->GetGold());
    const auto& cities = owners->transfers.cities;
    fillChild<Religion>(entry.m_kReligion, &city->GetReligion(), cities.grants.faith, cities.religions,
                        owners->diplomacy, owners->treaties);
    fillChild<Districts>(entry.m_kDistricts, city, owners->populationPerDistrict);
    fillChild<Trade>(entry.m_kTrade, &city->GetTrade(), owners->trade, owners->live.game);
    fillChild<CulturalIdentity>(entry.m_kCulturalIdentity, &city->GetCulturalIdentity(), identity);
    const c6::PowerContext power{city->GetBuildings(), city->GetBuildQueue(), owners->power};
    fillChild<Power>(entry.m_kPower, &city->GetPower(), power);
    if (city->HasCityBuildAI())
        fillChild<AI::CityBuild>(entry.m_kCityAi, &city->GetCityBuildAI());
    entry.m_kProperties.Copy(city->GetDynamicProperties());
    return id;
}

// Linux XP2 RVA 0x2716c10
void Manager::Process(unsigned id) {
    if (!ms_aEventInstances.is_element_valid(id)) return;
    const Entry& entry = ms_aEventInstances[id].data;
    const PlayerTypes owner = entry.m_kCommon.m_kValues.m_kVariants.m_eOwner;
    owners->players[static_cast<unsigned>(owner)]->EditCities().Update(entry, true, owners->map);
    Destroy(id);
}

// Linux XP2 RVA 0x2716c70
void Manager::Destroy(unsigned id) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, id);
}

// Linux XP2 RVA 0x2716c80
void Manager::Clear() {
    ms_aEventInstances.clear();
}

static const GameCore::City::Instance* liveCity(const GameCore::Player::ComponentID& id) {
    using Cities = GameCore::City::CManager;
    return Cities{owners->live}.GetCity(Cities::Core::live, id);
}

static void publish(unsigned event, unsigned id) {
    GameCore::Context::Globals::GetEngineUtility()->SendCacheEvent(event, {cityType, id});
}

// Linux XP2 RVA 0x2717590
void Manager::PublishDestroy(unsigned event, const GameCore::Player::ComponentID& id) {
    publish(event, Add(Command::DESTROY, liveCity(id), false));
}

// Linux XP2 RVA 0x27175f0
static void PublishCityCacheCreate(GameCore::Player::ComponentID id) {
    /* XP2 assembly
    0x27175f0: push   rbp
    0x27175f1: push   r15
    0x27175f3: push   r14
    0x27175f5: push   rbx
    0x27175f6: push   rax
    0x27175f7: mov    rbx,rdi
    0x27175fa: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27175ff: mov    edi,0x1
    0x2717604: xor    edx,edx
    0x2717606: mov    rsi,rax
    0x2717609: call   1efe230 <GameCore::Cache::City::EventStream::Manager::Add(GameCore::Cache::City::EventStream::Command, GameCore::City::Instance const*, bool)@plt>
    0x271760e: mov    r14d,eax
    0x2717611: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2717616: mov    rbp,rax
    0x2717619: mov    rax,QWORD PTR [rbp+0x0]
    0x271761d: mov    r15,QWORD PTR [rax+0xb8]
    0x2717624: mov    rdi,rsp
    0x2717627: mov    esi,0xe431107f
    0x271762c: mov    edx,r14d
    0x271762f: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x2717634: mov    rdx,QWORD PTR [rsp]
    0x2717638: mov    esi,0xfa5b1159
    0x271763d: mov    rdi,rbp
    0x2717640: call   r15
    0x2717643: mov    edi,0x2842ce14
    0x2717648: mov    rsi,rbx
    0x271764b: call   1e27470 <GameCore::Cache::CityBuildQueue::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x2717650: mov    edi,0xe808a01e
    0x2717655: mov    rsi,rbx
    0x2717658: call   1f0cba0 <GameCore::Cache::CityCitizens::EventStream::Manager::PublishUpdate(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x271765d: mov    rdi,rbx
    0x2717660: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2717665: mov    edi,0xe5999d60
    0x271766a: mov    esi,eax
    0x271766c: call   1f0de10 <GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x2717671: mov    rdi,rbx
    0x2717674: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2717679: mov    edi,0x20f2116e
    0x271767e: mov    esi,eax
    0x2717680: call   1f91bd0 <GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(unsigned int, GameCore::PlayerTypes)@plt>
    0x2717685: add    rsp,0x8
    0x2717689: pop    rbx
    0x271768a: pop    r14
    0x271768c: pop    r15
    0x271768e: pop    rbp
    0x271768f: ret
    */
    publish(0xfa5b1159, Manager::Add(Command::CREATE, liveCity(id), false));
    CityBuildQueue::EventStream::Manager::PublishUpdate(0x2842ce14, id);
    CityCitizens::EventStream::Manager::PublishUpdate(0xe808a01e, id);
    PlayerCulture::EventStream::Manager::PublishUpdate(0xe5999d60, PlayerTypes{id.GetPlayer()});
    PlayerTreasury::EventStream::Manager::PublishUpdate(0x20f2116e, PlayerTypes{id.GetPlayer()});
}

// Linux XP2 RVA 0x2717690
static void PublishCityCacheUpdate(unsigned event, GameCore::Player::ComponentID id) {
    if (!id.IsValid()) return;
    const auto key = Manager::Add(Command::UPDATE, liveCity(id), false);
    if (key != ms_aEventInstances.INVALID_KEY) publish(event, key);
}

// Linux XP2 RVA 0x2717700
static void PublishPlayerCityCacheUpdate(unsigned event, PlayerTypes player) {
    const auto owner = static_cast<int>(player);
    if (!owners->live.build.yields.players.IsValid(owner)) return;
    const auto& cities = owners->live.build.game.players.at(owner);
    for (auto it = cities.Begin(), end = cities.End(); it != end; ++it)
        PublishCityCacheUpdate(event, it->second.GetComponentID());
}

// Linux XP2 RVA 0x2716c90
void Manager::OnBuildingChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908)) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716ce0
void Manager::OnCityCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == cityType) Process(event.kStreamID.uiID);
}

// Linux XP2 RVA 0x2716d00
void Manager::OnBuildingAddedToMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (Reporting::Event::IsInBlock(0xe05ec908)) return;
    const auto& map = owners->live;
    const auto* plot = map.grid.GetPlot(data->kLocation);
    if (!plot) return;
    const auto id = c6::teleport_operations::GetOwningCity(map.build.yields.plots.at(plot->index));
    if (const auto* city = liveCity(id)) PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2716d90
void Manager::OnCityAddedToMap(unsigned, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    /* XP2 assembly
    0x2716d90: push   rbx
    0x2716d91: sub    rsp,0x10
    0x2716d95: add    rsi,0x18
    0x2716d99: lea    rbx,[rsp+0x8]
    0x2716d9e: mov    rdi,rbx
    0x2716da1: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716da6: mov    rdi,rbx
    0x2716da9: call   27175f0 <GameCore::Cache::City::EventStream::PublishCityCacheCreate(GameCore::Player::ComponentID)>
    0x2716dae: add    rsp,0x10
    0x2716db2: pop    rbx
    0x2716db3: ret
    */
    PublishCityCacheCreate(data->kCity1);
}

// Linux XP2 RVA 0x2716dc0
void Manager::OnCityFocusChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e00
void Manager::OnCityWorkerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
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

// Linux XP2 RVA 0x2716e90
void Manager::OnCityPopulationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716ec0
void Manager::OnReligionChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716ef0
void Manager::OnReligionFollowersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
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

// Linux XP2 RVA 0x2717090
void Manager::OnCapitalCityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27170c0
void Manager::OnCityCommandStarted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27174d0
void Manager::OnCityPowerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716df0
void Manager::OnCityRemovedFromMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDestroy(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f80
void Manager::OnImprovementChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    const auto* plot = owners->map.GetPlot(location);
    const auto& attributes = plot->GetCityAttributes();
    if (!attributes.purchased) return;
    const auto& key = *attributes.purchased;
    const GameCore::Player::CityID id(PlayerTypes{attributes.GetPlayer()}, key.id);
    if (const auto* city = City::Manager::GetCity(id, owners->players))
        PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2717020
void Manager::OnDistrictChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    using Cities = GameCore::City::CManager;
    if (const auto* city = Cities{owners->live}.GetCityAt(Cities::Core::live, location))
        PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x27170f0
void Manager::OnTradeRouteActivityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
    PublishCityCacheUpdate(event, data->kCity2);
}

// Linux XP2 RVA 0x2717140
void Manager::OnWarDeclared(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData2});
}

// Linux XP2 RVA 0x2717160
void Manager::OnPeaceMade(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData2});
}

// Linux XP2 RVA 0x2717180
void Manager::OnResearchCompleted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27171f0
void Manager::OnAiAdvisorUpdated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27173a0
void Manager::OnGovernorChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27173b0
void Manager::OnGovernorPromoted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x2717480
void Manager::OnPlayerAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x2717490
void Manager::OnPlayerDarkAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27174a0
void Manager::OnEmergencyUpdate(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x2717580
void Manager::OnPlayerTurnEnd(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x2717190
void Manager::OnPolicyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0xd559f80d))
        PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27171d0
void Manager::OnGreatPersonActivated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, PlayerTypes{data->kUnit1.GetOwner()});
}

// Linux XP2 RVA 0x2717200
void Manager::OnGoodyHutReward(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717240
void Manager::OnCityOccupationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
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

// Linux XP2 RVA 0x2717280
void Manager::OnPlayerResourceChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0x1153df52))
        PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27172c0
void Manager::OnCityTransfered(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!data->kCity1.IsValid()) return;
    for (PlayerTypes player : owners->alive) PublishPlayerCityCacheUpdate(event, player);
}

// Linux XP2 RVA 0x2717320
void Manager::OnGovernorAssigned(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x2717360
void Manager::OnGovernorEstablished(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, PlayerTypes{data->iData1});
}

// Linux XP2 RVA 0x27174b0
void Manager::OnRandomEvent(unsigned event, const Events::EventData1*, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, owners->localPlayer);
}

// Linux XP2 RVA 0x2717500
void Manager::OnGreatWorkChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
    if (data->kCity2.IsValid()) PublishCityCacheUpdate(event, data->kCity2);
}

} // namespace GameCore::Cache::City::EventStream
