#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/City/Transfer.hpp"
#include <EASTL/list.h>

namespace {
namespace stream = GameCore::Cache::City::EventStream;
namespace reporting = GameCore::Reporting::Event;
using stream::Command;
using stream::Manager;
using stream::ms_aEventInstances;
using GameCore::Cache::Dispatcher;
using GameCore::PlayerTypes;
constexpr unsigned cityType = 0xe431107f;
constexpr unsigned cityID = 0x10009;
constexpr PlayerTypes owner{2};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Services : GameCore::Context::Globals {
    using Globals::ms_pkEngineUtility;
};

struct Registration : Manager {
    using Manager::UnregisterEvents;
};

struct Engine final : GameCore::Interfaces::IEngineUtility1 {
    std::vector<GameCore::Events::CacheEventData> sent;
    std::vector<unsigned> blocks;
    void SendCacheEvent(unsigned event, GameCore::Events::CacheEventStreamID key) override {
        sent.push_back({event, 0, key});
    }
    void BeginEventBlock(unsigned event) override {
        check(reporting::IsInBlock(event), "block pushed before host call");
        blocks.push_back(event);
    }
    void EndEventBlock(unsigned event) override {
        check(!reporting::IsInBlock(event), "block popped before host call");
        blocks.push_back(event);
    }
    bool HasGameCoreLock() override { throw std::logic_error("unexpected lock query"); }
    void ReleaseGameCoreLock() override { throw std::logic_error("unexpected lock release"); }
    void GetGameCoreLock() override { throw std::logic_error("unexpected lock acquisition"); }
};

unsigned enqueue(Command command, int population) {
    const unsigned id = ms_aEventInstances.Alloc();
    auto& event = ms_aEventInstances[id].data;
    event.m_kCommon.m_eCommand = command;
    auto& values = event.m_kCommon.m_kValues;
    values.m_kConstants = {cityID, {1, 2}, owner, true};
    values.m_kVariants = {owner, owner, population, "Persepolis", false, false, false, false};
    event.m_kProperties.SetVariant(17, population);
    event.m_kDistricts.m_eCommand = Command::UPDATE;
    event.m_kDistricts.m_kValues.m_kVariants = {population, 12};
    return id;
}

void city_events() {
    Fixture f;
    GameCore::Cache::Map::Instance map(nullptr);
    map.Initialize(&f.world, false);
    map.EditCityPlots().Initialize();
    GameCore::Cache::Player::Instance player(owner);
    GameCore::Cache::Player::Instance* players[] = {nullptr, nullptr, &player};
    const PlayerTypes alive[] = {owner};
    Simulation::PowerRules power;
    Simulation::BorderExpansion border{f.map, f.gameplay};
    Simulation::CityTransfer::World transfers{f.cities};
    GameCore::Trade::Manager trade{f.map};
    Engine engine;
    Services::ms_pkEngineUtility = &engine;
    Manager::Initialize({f.world, map, players, alive, owner, power, border, transfers, trade, 3});
    Registration::UnregisterEvents();
    auto& cities = player.EditCities();
    check(Manager::Add(Command::CREATE, nullptr, false) == UINT32_MAX, "null city sentinel");
    char name[] = "First";
    Dispatcher::RegisterEntryType(81, name);
    name[0] = 'W';
    Dispatcher::RegisterEntryType(81, "Replaced");
    Dispatcher::RegisterEntryType(82, nullptr);
    Dispatcher::RegisterEntryType(82, "");
    Dispatcher::RegisterEntryType(nullptr);
    Dispatcher::RegisterEntryType("");
    check(std::string_view(Dispatcher::GetEntryTypeName(81)) == "First" &&
          std::string_view(Dispatcher::GetEntryTypeName(82)).empty() &&
          std::string_view(Dispatcher::GetEntryTypeName(cityType)) == "CITY", "owned names and first binding");

    const auto create = enqueue(Command::CREATE, 5);
    const auto update = enqueue(Command::UPDATE, 6);
    Manager manager;
    GameCore::Cache::System::EventStream::EntryStatusList status;
    manager.GetStatus(status);
    const auto& first = status.back();
    check(first.m_hType == cityType && first.m_uiAllocated == 2 && first.m_uiReserved == 16 &&
          first.m_uiMaxAllocated == 2 && first.m_uiMaxReserved == 0 && first.m_uiNodeSize == 1344,
          "keyed stream status and native reserve accounting");
    Dispatcher::Receive({0, 0, {cityType, create}});
    Dispatcher::Receive({0xfa5b1159, 0, {1, create}});
    Dispatcher::Receive({0xfa5b1159, 0, {cityType, 90}});
    check(ms_aEventInstances.size() == 2 && !cities.Find(cityID), "event, stream and key rejection");
    Dispatcher::EnableUpdates(false);
    Dispatcher::Receive({0xfa5b1159, 3, {cityType, create}});
    Dispatcher::EnableUpdates(true);
    auto* city = cities.Find(cityID);
    using Lookup = GameCore::Cache::City::Manager;
    check(Lookup::GetCity({GameCore::PlayerTypes(2), cityID, GameCore::Player::ComponentID::CITY}, players) == city &&
          !Lookup::GetCity({GameCore::PlayerTypes(1), cityID, GameCore::Player::ComponentID::CITY}, players) && !Lookup::GetCity({GameCore::PlayerTypes(64), cityID, GameCore::Player::ComponentID::CITY}, players) &&
          !Lookup::GetCity({}, players), "cache city lookup rejects absent players and invalid IDs");
    const auto& attributes = map.GetPlot(1, 2)->GetCityAttributes();
    check(city && city->GetPopulation() == 5 && city->GetDistricts().GetNumZonedDistrictsRequiringPopulation() == 5 &&
          city->GetOwner() == owner &&
          city->GetProperties().at(17).AsInt() == 5 && attributes.GetPlayer() == 2 &&
          attributes.purchased && attributes.purchased->id == cityID &&
          !ms_aEventInstances.is_element_valid(create), "create delivers while send is disabled");
    Dispatcher::Receive({0x10419f1f, 0, {cityType, update}});
    check(city == cities.Find(cityID) && city->GetPopulation() == 6 &&
          city->GetProperties().at(17).AsInt() == 6, "in-place update survives entry destruction");
    Manager::Process(update);
    Manager::Destroy(update);
    manager.GetStatus(status);
    check(status.size() == 2 && !status.back().m_uiAllocated && status.back().m_uiMaxAllocated == 2,
          "duplicate process and release do nothing");

    // Every registered hash dispatches the cache half, including alternate event IDs.
    constexpr unsigned events[] = {
        0xe66012a7, 0x7c83dae, 0xe074eef4, 0xfa5b1159, 0x2b1ba0f8, 0x53f22816, 0xe808a01e,
        0xc2f385c0, 0xd4820ab3, 0x30fbf8d2, 0x10419f1f, 0x51c84cba, 0x99e85ec6, 0x418bc436,
        0xef1e2348, 0xe5b20b82, 0x30ae2a3d, 0xb1a27578, 0xc3183902, 0x7bbbe6e0, 0x1d103404,
        0x5d706996, 0x14deda5a, 0x7dddaff1, 0x41d2c9c0, 0xf621c5ac, 0x44855c91, 0xd127ff37,
        0xd559f80d, 0x379681d, 0xa235ddf7, 0xc08fc0f9, 0xde2d2813, 0x1153df52, 0xe05ec908,
        0xcf9c73f1, 0xdb0807b6, 0xcb6c9e05, 0x8c6b2399, 0x89de2474, 0x242e68c, 0x312df0f6,
        0x2c333ac8, 0xa7e78c7a, 0x5a1081ff, 0xe0e14d36, 0x697de853, 0xe869c8ff, 0xd210fbfb,
        0x1a71e9f0, 0x9648f000, 0x6e63a083, 0xf16721cf,
    };
    for (unsigned event : events) {
        const auto key = enqueue(Command::UPDATE, 7);
        Dispatcher::Receive({event, 0, {cityType, key}});
        check(!ms_aEventInstances.is_element_valid(key), "registered cache receiver");
        if (event != 0xfa5b1159) Dispatcher::Send(event, nullptr);
    }
    check(engine.sent.size() == 1 && engine.sent.front().hType == 0x53f22816 &&
          engine.sent.front().kStreamID.hType == cityType && engine.sent.front().kStreamID.uiID == UINT32_MAX,
          "missing destroy publishes the sentinel, missing updates do not");
    reporting::BeginBlock(0xe05ec908);
    reporting::BeginBlock(0xd559f80d);
    Dispatcher::Send(0x44855c91, nullptr);
    Dispatcher::Send(0xe66012a7, nullptr);
    reporting::EndBlock(0xd559f80d);
    check(reporting::IsInBlock(0xe05ec908), "outer block retained");
    reporting::EndBlock(0xe05ec908);
    reporting::EndBlock(0);
    check(engine.blocks == std::vector<unsigned>{0xe05ec908, 0xd559f80d, 0xd559f80d, 0xe05ec908},
          "nested block dispatch and empty end");
    // Bind a live city to its real district, yield and identity owners.
    GameCore::Player::Religion religion{2};
    Simulation::PlotYield::Player mapped;
    f.yields.players.slots[2] = {0, &mapped};
    f.defs.yields.resize(6);
    GameCore::Player::Districts production{};
    GameCore::City::Districts districts{production, f.yields, {}};
    auto& live = f.cities.players[2].cities.try_emplace(cityID, WorkerCityID{2, cityID}, religion).first->second;
    check(!live.HasCityBuildAI(), "standalone city has no borrowed city AI");
    live.identity.location = live.view.location = {1, 2};
    live.identity.always_loyal = 1;
    live.city.population = 11;
    live.city.growth.food_q8 = 303;
    live.queue.effects.districts = &districts;
    live.yields.emplace(Simulation::CityYields{live.city, live.citizens, live.queue, f.yields, live.plot_state});
    live.EditDynamicProperties().SetVariant(17, 99);
    f.faith.players[2].pantheon = 3;
    GameCore::Player::CulturalIdentity identityPlayers[] = {{2}};
    const GameCore::City::CulturalIdentity* identities[] = {&live.identity};
    transfers.pressure.map = &f.map;
    transfers.pressure.alive = identityPlayers;
    transfers.pressure.cities = identities;
    Data::TypedVariantMap data;
    reporting::AddID(live.GetComponentID(), data);
    engine.sent.clear();
    Dispatcher::Send(0x10419f1f, &data);
    check(engine.sent.size() == 1 && engine.sent[0].hType == 0x10419f1f &&
          engine.sent[0].kStreamID.hType == cityType && !live.HasCityBuildAI(), "live city update publication");
    const auto liveKey = engine.sent[0].kStreamID.uiID;
    const auto& snapshot = ms_aEventInstances[liveKey].data;
    check(snapshot.m_kCommon.m_eCommand == Command::UPDATE && snapshot.m_kCityAi.m_eCommand == Command::INVALID &&
          snapshot.m_kPower.m_eCommand == Command::UPDATE && snapshot.m_kTrade.m_eCommand == Command::UPDATE,
          "unconditional children and absent AI");
    live.city.population = 19;
    live.EditDynamicProperties().SetVariant(17, 77);
    Dispatcher::Receive(engine.sent[0]);
    check(city->GetPopulation() == 11 && city->GetProperties().at(17).AsInt() == 99 &&
          city->GetGrowth().GetFood().raw == 303 && !ms_aEventInstances.size(), "queued snapshot isolated from live changes");

    engine.sent.clear();
    reporting::AddIDs(live.GetComponentID(), live.GetComponentID(), data);
    data.SetVariant(0xd6fcf3e4, 2);
    data.SetVariant(0xa1fbc372, 2);
    data.SetVariant(0xd6ee6f87, 2);
    reporting::AddLocation(live.identity.location, data);
    f.defs.districts = {{py::city_center}};
    py::DistrictState center{0};
    auto& tile = f.yields.plots[f.map.GetPlotIndex(live.identity.location)];
    tile.district = &center;
    tile.owner = 2;
    tile.city_id = cityID;
    for (unsigned event : events) {
        // Placement and destruction have separate checks.
        if (event == 0xfa5b1159 || event == 0x53f22816) continue;
        const bool paired = event == 0x5d706996 || event == 0x14deda5a || event == 0x7dddaff1 ||
                            event == 0x41d2c9c0 || event == 0x1a71e9f0 || event == 0x9648f000;
        Dispatcher::Send(event, &data);
        check(engine.sent.size() == (paired ? 2u : 1u), "one publication per matching target");
        for (const auto& sent : engine.sent) {
            check(sent.hType == event && ms_aEventInstances.is_element_valid(sent.kStreamID.uiID),
                  "original hash and a distinct snapshot per target");
            Dispatcher::Receive(sent);
        }
        engine.sent.clear();
        check(!ms_aEventInstances.size() && city->GetPopulation() == 19, "playback releases every key");
    }
    reporting::BeginBlock(0xe05ec908);
    Dispatcher::Send(0xe66012a7, &data);
    Dispatcher::Send(0x44855c91, &data);
    Dispatcher::Send(0x1153df52, &data);
    reporting::EndBlock(0xe05ec908);
    check(engine.sent.empty(), "transfer block suppresses building, policy and resource updates");
    Dispatcher::Send(0x53f22816, &data);
    check(engine.sent.size() == 1 && engine.sent[0].kStreamID.uiID != UINT32_MAX, "live destroy publication");
    Dispatcher::Receive(engine.sent[0]);
    const auto recreate = Manager::Add(Command::CREATE, &live, true);
    Dispatcher::Receive({0xfa5b1159, 0, {cityType, recreate}});
    check(cities.Find(cityID) && cities.Find(cityID)->GetPopulation() == 19, "live create snapshot");
    Manager::Process(Manager::Add(Command::DESTROY, &live, false));
    live.queue.effects.districts = nullptr;

    Manager::Process(enqueue(Command::UPDATE, 9));
    Manager::Process(enqueue(Command::INVALID, 10));
    check(!cities.Find(cityID) && !ms_aEventInstances.size(), "destroy, missing update and invalid command");
    enqueue(Command::CREATE, 4);
    Manager::Clear();
    check(!ms_aEventInstances.capacity() && !enqueue(Command::UPDATE, 2), "clear resets storage and keys");
    Manager::Clear();
    // Exercise World::Create with empty streams and a registered player roster.
    f.cities.players.at(2).cities.clear();
    tile.district = nullptr;
    tile.city_id = UINT32_MAX;
    f.game.players[2].id = 2;
    f.game.visibility = nullptr;
    f.culture.definitions.push_back({20});
    f.culture.nodes.emplace_back(GameCore::CivicTypes{0}, true, -1);
    Simulation::CityTransfer::Player foundingPlayer{transfers, 2};
    Simulation::CityTransfer::Roster roster{foundingPlayer};
    roster.grants.culture.lifetime_culture_q8 = 751;
    roster.grants.culture.queue = {0};
    roster.grants.culture.progress_q8.at(0) = 514;
    roster.grants.treasury.ChangeGoldBalance(1301);
    roster.grants.policies.slots.push_back({0, -1});
    const PlotCoord site{3, 1};
    const int centerIndex = f.map.GetPlotIndex(site);
    f.defs.districts = {{PlotYield::city_center}};
    f.cities.center_district = 0;
    const ZoningDefinition zones[] = {{}};
    production.definitions = zones;
    production.costs.resize(1);
    f.cities.workers = [](GameCore::City::Instance&) {
        WorkerInputs inputs;
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    PlotYield::DistrictState state{0};
    DistrictWork district{state, centerIndex};
    districts.set_district_type = [&](int type, int plot) {
        check(type == 0 && plot == centerIndex, "placement district");
        districts.districts.push_back(&district);
        return true;
    };
    f.cities.create_city_build_ai = [](auto&, bool) { return std::nullopt; };
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance* record, auto*, int) {
        if (step != FoundCity::Step::initialized) return;
        record->queue.effects.districts = &districts;
        record->identity.always_loyal = 1;
        identities[0] = &record->identity;
    };
    namespace queue = GameCore::Cache::CityBuildQueue::EventStream;
    namespace citizens = GameCore::Cache::CityCitizens::EventStream;
    namespace culture = GameCore::Cache::PlayerCulture::EventStream;
    namespace treasury = GameCore::Cache::PlayerTreasury::EventStream;
    treasury::Manager::Initialize();
    engine.sent.clear();
    queue::Manager::PublishUpdate(1, {});
    citizens::Manager::PublishUpdate(2, {});
    culture::Manager::PublishUpdate(3, PlayerTypes{-1});
    check(engine.sent.empty(), "missing component rejection");
    const auto* founded = f.cities.Create(2, {}, site, false);
    check(founded && !founded->HasCityBuildAI() && founded->city.population == 1, "non-AI placement");
    constexpr unsigned expected[][2] = {
        {0xfa5b1159, cityType}, {0x2842ce14, 0x5253e6ee}, {0xe808a01e, 0x878f03af},
        {0xe5999d60, 0x3afc843a}, {0x20f2116e, 0xcdf04e2f}, {0xfa5b1159, 0xcdf04e2f}
    };
    check(engine.sent.size() == std::size(expected), "create and treasury listener");
    for (unsigned i = 0; i < std::size(expected); ++i)
        check(engine.sent[i].hType == expected[i][0] && engine.sent[i].kStreamID.hType == expected[i][1],
              "native create publish order");
    const auto& build = queue::ms_aEventInstances[engine.sent[1].kStreamID.uiID].data;
    const auto& workers = citizens::ms_aEventInstances[engine.sent[2].kStreamID.uiID].data;
    const auto& civic = culture::ms_aEventInstances[engine.sent[3].kStreamID.uiID].data;
    const auto& money = treasury::ms_aEventInstances[engine.sent[4].kStreamID.uiID].data;
    check(build.m_ePlayer == owner && build.m_id == founded->GetID() && workers.m_ePlayer == owner &&
          workers.m_id == founded->GetID() && workers.m_kValues.m_abFavoredYields.size() == 6 &&
          build.m_kValues.m_iCurrentProductionPercentComplete == 100, "queue and citizen snapshots");
    check(civic.m_ePlayer == owner && civic.m_kValues.m_Variants.m_xLifetimeCulture.GetRaw() == 751 &&
          civic.m_kValues.m_axCulturalProgress.data()[0].GetRaw() == 514 && civic.m_TurnsLeftForCivic.size() == 1 &&
          civic.m_kValues.m_aActivePolicies.size() == 1 && money.m_ePlayer == owner &&
          money.m_kVariants.m_xGoldBalance.GetRaw() == 1301 &&
          engine.sent[4].kStreamID.uiID != engine.sent[5].kStreamID.uiID, "player records");
    Dispatcher::Receive(engine.sent[0]);
    check(cities.Find(founded->GetID())->GetPopulation() == 0, "snapshot before starting population");
    roster.grants.treasury.ChangeGoldBalance(256);
    Dispatcher::Receive(engine.sent[5]);
    Dispatcher::Receive(engine.sent[5]);
    check(player.GetTreasury().GetGoldBalance().GetRaw() == 1301 && treasury::ms_aEventInstances.size() == 1,
          "independent treasury record replayed once");
    reporting::BeginBlock(0xe05ec908);
    reporting::Send(0xfa5b1159, founded->GetComponentID(), site);
    reporting::EndBlock(0xe05ec908);
    check(engine.sent.size() == 11 && engine.sent.back().hType == 0x20f2116e,
          "transfer suppresses the independent listener only");
    Manager::Clear();
    queue::ms_aEventInstances.clear();
    citizens::ms_aEventInstances.clear();
    culture::ms_aEventInstances.clear();
    treasury::ms_aEventInstances.clear();
    Manager::Uninitialize();
    Services::ms_pkEngineUtility = nullptr;
    check(!ms_aEventInstances.capacity() && !f.gameplay.calls && !f.map_rng.calls, "teardown without RNG");
}
} // namespace

int main() {
    city_events();
}
