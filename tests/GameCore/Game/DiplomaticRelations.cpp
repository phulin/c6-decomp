#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "DiplomaticSubjects.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/City/Districts.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GovernorEffectFixture.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Effects/DiplomaticRelations.hpp"
#include "GameCore/Definition/Terrain.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <type_traits>

namespace {
using namespace Simulation::Diplomacy;
using enum RelationSignal;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    GameCore::Game::DiplomaticRelations game{4};
    GameCore::Player::Diplomacy p[4];
    std::vector<std::tuple<RelationSignal, Int, Int, Int>> signals;
    std::vector<std::tuple<Id, Int, Int, Int>> reports;
    std::vector<std::tuple<Id, Int, Int>> notices;
    std::vector<std::tuple<Int, Int, bool>> visibility;
    Fixture() {
        for (Int i = 0; i < 4; ++i) {
            p[i].player = i;
            game.players[i] = &p[i];
        }
        game.level_two = 10;
        game.level_three = 25;
        game.effects.signal = [&](RelationSignal s, Int a, Int b, Int value) {
            signals.emplace_back(s, a, b, value);
        };
        game.effects.report = [&](Id id, Int a, Int b, Int value) {
            reports.emplace_back(id, a, b, value);
        };
        game.effects.notify = [&](Id id, Int recipient, Int other) {
            notices.emplace_back(id, recipient, other);
        };
        game.effects.visibility = [&](Int a, Int b, bool value) { visibility.emplace_back(a, b, value); };
    }
};

void TestRelationComponent() {
    namespace component = Simulation::Components;
    struct Reports final : Simulation::SkipTurn::Effects {
        std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
        void Send(int, Simulation::Movement::Id, Simulation::SkipTurn::Event) override {}
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(int) override {}
    } reports;
    Simulation::Test::ConstructionFixture f;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Simulation::Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    Simulation::Builder::Planting planting{terrain};
    Simulation::DistrictConstruction::World sites{f.world, {}};
    GameCore::Unit::Manager units{f.cities};
    component::Context context;
    GameCore::XP2::Game::Instance world{context, [](auto group, auto) -> component::Factory {
        if (group == component::Group::rule) return {};
        return [] { return std::make_unique<component::Component>(); };
    }};
    world.rules->world = {&planting, &sites, &units, &reports, &f.yields};
    world.resolve_game = Simulation::Test::GameFactory;
    world.RegisterComponents();
    check(world.relations_index == 14 &&
          world.relations_hash == GameCore::Utilities::MakeHash("DiplomaticRelations") &&
          !GameCore::Game::DiplomaticRelations::Get(world) && !GameCore::Game::DiplomaticRelations::Edit(world),
          "XP2 registers the relations position and hash before creation");
    GameCore::Game::DiplomaticRelations::RegisterComponent(world, "DiplomaticRelations", [] { return GameCore::Game::DiplomaticRelations::CreateComponent().release(); });
    check(world.relations_index == 14 && world.m_kComponentRegistry.size() == 34, "replace relation factory in place");
    world.resolve_map = Simulation::Test::MapFactory;
    world.CreateComponents();
    auto* live = GameCore::Game::DiplomaticRelations::Edit(world);
    check(live && GameCore::Game::DiplomaticRelations::Get(world) == live && world.GetComponentByIndex(14) == live &&
          !live->player_count && live->pairs.empty(), "factory defers table initialization");
    GameCore::Game::DiplomaticRelations empty;
    check(!empty.player_count && empty.grievance_log.empty() && empty.permanent.empty() &&
          !empty.GetAlliesShareVisFlag(), "blank relation store");
    auto fresh = GameCore::Game::DiplomaticRelations::CreateComponent();
    check(fresh && fresh.get() != live && fresh->pairs.empty(), "factory creates independent storage");
    check(!GameCore::Rules::Diplomacy::Instance::Get(*world.rules), "registration alone creates no diplomacy rules");
    f.game.components = &world;
    check(f.game.InitializeGame() && live->archive_id == 0x6ffff && live->pairs.size() == 2016 &&
          live->rules && live->rules == GameCore::Rules::Diplomacy::Instance::Get(*world.rules) &&
          live->rules == world.rules->GetRules(GameCore::Utilities::MakeHash("DIPLOMACY")),
          "startup connects registered game and rule components");
    check(world.rules->entries.size() == 20, "all XP2 rule services registered");
    for (const auto& entry : world.rules->entries)
        check(dynamic_cast<GameCore::Rules::IInstance*>(entry.GetInstance()), "native rule factory at startup");
    auto* placement = GameCore::Rules::Placement::Instance::Get(*world.rules);
    check(placement && &placement->lifetime == &units && f.cities.appeal &&
          GameCore::Rules::Cities::Get(*world.rules) && !f.game.GetSignals().plot_city_ownership_changed.Empty(),
          "startup installs live placement, appeal and construction rules");
    Simulation::Initialization::RuleStream stream;
    std::stringstream bytes;
    stream.Write(bytes);
    stream.Read(bytes, &world);
    world.rules->InitializePostLoad();
    check(placement->last_read_version == 1 && !stream.placement_version, "read placement version into live service");
    live->EditWarChangedTurn(3, 1) = 12;
    live->Uninitialize();
    check(live->archive_id == UINT32_MAX && GameCore::Game::DiplomaticRelations::Get(world)->GetWarChangedTurn(1, 3) == 12,
          "detach archive without clearing pair data");
    auto* diplomacy = GameCore::Rules::Diplomacy::Instance::Get(*world.rules);
    auto slot = std::make_shared<component::RuleSlot>();
    auto* other = GameCore::Rules::Diplomacy::Create(slot);
    check(other != diplomacy && GameCore::Rules::Diplomacy::Create(slot) == other &&
          other->GetID() == 0xfc731e25 && diplomacy->IsKindOf(0) && !diplomacy->IsFinalKindOf(0) &&
          diplomacy->IsKindOf(other->GetID()) && diplomacy->IsFinalKindOf(other->GetID()) &&
          !diplomacy->IsKindOf(1) && !diplomacy->IsFinalKindOf(1), "diplomacy service identity");
    live->rules = nullptr;
    diplomacy->Uninitialize();
    check(!GameCore::Rules::Diplomacy::Instance::Get(*world.rules) && other == slot->instance.get(),
          "diplomacy rule releases only its registry slot");
    world.rules->Uninitialize();
    check(!f.cities.appeal && !f.cities.expel && f.game.GetSignals().plot_city_ownership_changed.Empty(),
          "rule shutdown detaches live world hooks");
}

void TestSymmetricDeals() {
    using Player = GameCore::PlayerTypes;
    using War = GameCore::WarTypes;
    GameCore::Game::DiplomaticRelations game(4);
    Simulation::PlotYield::Players manager;
    game.player_manager = &manager;
    for (Int i = 0; i < 4; ++i) manager.slots[i].mapping = 3 - i;

    // The order here enumerates the vector directly, independently of index().
    constexpr Int pairs[][2] = {{0, 3}, {1, 3}, {2, 3}, {0, 2}, {1, 2}, {0, 1}};
    auto exercise = [&]<class T>(T value) {
        GameCore::Game::DiplomaticRelations::Deals<T> rows(6);
        for (std::size_t i = 0; i < 6; ++i) {
            const auto a = Player(pairs[i][0]), b = Player(pairs[i][1]);
            auto& row = game.GetSymmetricDeal(a, b, rows);
            check(&row == &rows[i] && &game.GetSymmetricDeal(b, a, rows) == &row, "deal reference order");
            row.value = value;
            row.game_turn = 20 + static_cast<Int>(i);
            check(game.GetSymmetricDealValue(b, a, rows) == value, "typed reverse lookup");
            if constexpr (!std::is_same_v<T, Player> && !std::is_same_v<T, GameCore::TechTypes>) {
                check(game.GetSymmetricDealGameTurn(a, b, rows) == row.game_turn &&
                      game.GetSymmetricDealGameTurn(b, a, rows) == row.game_turn, "both turn branches");
                manager.slots[static_cast<Int>(a)].mapping = -1;
                check(game.GetSymmetricDealGameTurn(a, b, rows) == -1 &&
                      game.GetSymmetricDealGameTurn(b, a, rows) == -1 &&
                      game.GetSymmetricDealValue(a, b, rows) == value, "only turn reads validate slots");
                manager.slots[static_cast<Int>(a)].mapping = 0;
            }
        }
        check(&game.GetSymmetricDeal(Player(1), Player(-1), rows) == &rows[4], "sentinel triangular offset");
    };
    exercise(true);
    exercise(GameCore::AllianceTypes(3));
    exercise(GameCore::TechTypes(301));
    exercise(War(2));
    exercise(Player(-1));
    exercise(-123456);

    GameCore::Game::DiplomaticRelations::Deals<War> wars(6);
    game.EditSymmetricDealGameTurn(Player(1), Player(2), wars) = 41;
    check(&game.EditSymmetricDealGameTurn(Player(2), Player(1), wars) == &wars[4].game_turn &&
          wars[4].game_turn == 41, "edit aliases reverse turn");
    game.EditSymmetricDealGameTurn(Player(-1), Player(2), wars) = 17;
    check(&game.EditSymmetricDealGameTurn(Player(1), Player(4), wars) == &wars[0].game_turn &&
          wars[0].game_turn == 17 && wars[4].game_turn == 41, "invalid edit selects first record");
    wars[5].game_turn = 86;
    check(game.GetSymmetricDealGameTurn(Player(2), Player(2), wars) == 86 &&
          &game.GetSymmetricDeal(Player(2), Player(2), wars) == &wars[5], "raw diagonal offset");
}

void TestRelationSetup() {
    check(AllianceRelationship{}.game_turn == -1, "alliance constructor stamps no turn");
    Fixture f;
    auto& game = f.game;
    auto& pair = game.pairs.at(game.index(1, 2));
    game.friendships.at(game.index(1, 2)).value = pair.defensive_pact = pair.shares_suzerain = true;
    pair.game_turn = pair.grievance = pair.joint_target = 4;
    game.tensions.at(game.index(1, 2)).value = 4;
    game.war_types.front() = game.alliance_types.front() = 3;
    game.permanent.front() = true;
    game.grievance_log.push_back({0, 1, 2, 3, "", ""});
    game.SetAlliesShareVisFlag(false);
    game.EditWarChangedTurn(2, 1) = 19;
    game.Reset();
    check(game.GetWarChangedTurn(1, 2) == 19 && &game.EditWarChangedTurn(1, 2) == &pair.war_turn &&
          game.HasDeclaredFriendship(1, 2) && !game.GetAlliesShareVisFlag() && game.grievance_log.size() == 1,
          "war stamp is symmetric and Reset leaves state alone");
    game.Initialize(nullptr);
    check(game.player_count == 64 && game.pairs.size() == 2016 && game.war_types.size() == 2016 &&
          game.alliance_types.size() == 2016 && game.permanent.size() == 2016 &&
          game.index(63, 0) == 0 && game.index(1, 0) == 2015 && game.grievance_log.empty() &&
          game.GetAlliesShareVisFlag() && &game.player(0) == &f.p[0], "all slots initialized, preserve bindings");
    for (std::size_t i = 0; i < game.pairs.size(); ++i) {
        const auto& p = game.pairs[i];
        check(game.friendships[i].value == false && !p.defensive_pact && !p.shares_suzerain && !game.permanent[i] &&
              p.met_turn == -1 && game.friendships[i].game_turn == -1 && p.pact_turn == -1 && p.permanent_turn == -1 &&
              p.game_turn == -1 && p.shared_turn == -1 && p.war_turn == -1 && p.research_turn == -1 &&
              p.joint_turn == -1 && p.aggressor_turn == -1 && p.aggressor == -1 && p.joint_target == -1 &&
              game.war_types[i] == -1 && game.alliance_types[i] == -1 && p.research_tech == -1 &&
              p.modifier_type == -1 && !p.modifier_amount && !p.grievance && game.tensions[i].value == 0 && p.holder == -1 &&
              p.grievance_turn == -1 && game.tensions[i].game_turn == -1, "initial pair values and stamps");
    }

    f.p[1].SetLastTurnOfferedDeal(2, 15);
    f.p[0].SetLastTurnOfferedDeal(2, 7);
    const Int living[]{1, 2, 0};
    check(!game.GetLastTurnPlayerWasOfferedDeal(2, living) && !game.GetLastTurnPlayerWasOfferedDeal(2, {}),
          "deal query discards each turn stamp");
    GameCore::Rules::Diplomacy::Instance rules;
    check(!rules.last_read_version, "rule constructor clears version");
    rules.last_read_version = 8;
    rules.Initialize();
    check(!rules.last_read_version, "initial rule version");
    rules.last_read_version = 9;
    rules.InitializePostLoad();
    check(rules.last_read_version == 9, "post-load leaves version intact");
    game.rules = &rules;
    bool enabled = false;
    rules.game_value = [&](Id option) {
        check(option == 0x4c8f8e79, "allied visibility configuration key");
        return enabled;
    };
    check(!rules.AlliesShareVisibility(), "configured disabled despite component flag");
    game.SetPermanentAlliance(0, 1, 3);
    check(f.visibility.empty(), "permanent alliance reads configuration");
    enabled = true;
    game.allies_share_vis_flag = false;
    game.SetPermanentAlliance(1, 0, 4);
    check(f.visibility == decltype(f.visibility){{1, 0, true}, {0, 1, true}},
          "live game option independent of pair effect flag");

    rules.max_time_between_meetings = 24;
    rules.speed.cost_percent = 150;
    check(rules.GetWorldCongressTurnsBetweenSessions() == 36, "speed fallback");
    rules.speed.scaling = {{0xafc894aa, 50, {{24, 15}}}};
    Simulation::World::Congress world;
    GameCore::Congress::Manager manager;
    world.diplomacy_rules = &rules;
    world.elapsed = 11;
    check(rules.GetWorldCongressTurnsBetweenSessions() == 15 && manager.GetTurnsUntilNextNormalSession(world) == 4,
          "duration override feeds Congress forecast");
    rules.min_time_between_special_sessions = 8;
    check(rules.GetWorldCongressTurnsBetweenSpecialSessions() == 4, "special session query uses minimum time");
    rules.max_time_between_meetings = 20;
    check(!manager.GetTurnsUntilNextNormalSession(world), "updated interval clamps the forecast");
}

struct PlayerEffects : Simulation::Test::CityProductionFixture {
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    Simulation::PlayerUpkeep upkeep{techs, roster.grants.techs, roster.grants.treasury, culture,
                                    roster.grants.culture, influence, resources};
    Simulation::PlayerUpkeep other{techs, grants.State(1).techs, grants.State(1).treasury, culture,
                                   grants.State(1).culture, influence, resources};
    GameEffects::ModifierObjectReference first, second;

    explicit PlayerEffects(Fixture& f) {
        game.player_to_index[1] = game.player_to_id[1] = 1;
        processor.players[1].valid = true;
        game.players[0].id = 0;
        game.players[1].id = 1;
        roster.manager.upkeep = &upkeep;
        game.players[1].upkeep = &other;
        upkeep.diplomacy = &f.p[0];
        other.diplomacy = &f.p[1];
        first = std::make_shared<GameEffects::Objects::Player>(objects, game.GetPlayer(0), 0, 0);
        second = std::make_shared<GameEffects::Objects::Player>(objects, game.GetPlayer(1), 0, 0);
    }
};

void TestDiplomaticFavor() {
    Fixture f;
    PlayerEffects live{f};
    auto& g = f.game;
    auto& a = f.p[0];
    GameCore::Congress::Manager m;
    m.alive_majors = {2, 0, 1};
    m.relations = &g;
    m.rules.alliance = 1;
    m.rules.grievances = {10, -10, 10};
    auto& owner = m.players[0];
    owner.id = 0;
    owner.alliances = owner.embassy = owner.delegation = -1;
    g.ChangeGrievanceScore(1, 0, 29, 5);
    g.ChangeGrievanceScore(0, 2, 9, 5);
    g.ChangeGrievanceScore(3, 0, 100, 5);
    check(m.CalculateGrievancesFavor(0) == -2, "other living majors' signed grievances");

    // Self, outgoing and absent players do not supply missions.
    a.embassy[0] = a.delegation[0] = a.embassy[2] = true;
    f.p[1].delegation[0] = f.p[2].delegation[0] = f.p[1].embassy[0] = true;
    f.p[3].delegation[0] = f.p[3].embassy[0] = true;
    a.ChangeFavorPerDelegation(-1);
    a.ChangeFavorPerEmbassy(-2);
    const Int missing[]{5};
    check(a.GetFavorPerDelegation() == -1 && a.GetFavorPerEmbassy() == -2 &&
          !a.CalculateFavorPerDelegation(g, missing) && !a.CalculateFavorPerEmbassy(g, missing),
          "nonpositive rates skip traversal");
    auto delegation = Simulation::Test::CreateAmount<GameEffects::Effects::PlayerAdjustFavorFromDelegations>(live, "4.99609375");
    auto embassy = Simulation::Test::CreateAmount<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>(live, "7.00390625");
    check(delegation->Apply(live.first, 0) && a.GetFavorPerDelegation() == 3 &&
          a.CalculateFavorPerDelegation(g, m.alive_majors) == 6, "only incoming delegations");
    check(embassy->Apply(live.first, 0) && a.GetFavorPerEmbassy() == 5 &&
          a.CalculateFavorPerEmbassy(g, m.alive_majors) == 5, "only incoming embassies");

    g.SetIsAllied(0, 1, 0, 4);
    g.SetIsAllied(0, 2, 1, 5);
    g.SetIsAllied(0, 3, 2, 6);
    a.ChangeAlliancePointsWithPlayer(2, 25);
    owner.ChangeAllianceFavorMultiplier(10);
    owner.ChangeAllianceFavorMultiplier(40);
    check(owner.GetAllianceFavorMultiplier() == 50 &&
          a.CalcFavorPerTurnFromAlliances(g, m.alive_majors, owner, 1) == 6,
          "sum levels one and three before rounding");
    const auto rate = owner.GetDiplomaticFavorPerTurn(m, true);
    using Simulation::Congress::Source;
    check(rate.value_q8 == 15 * 256 && rate.steps_q8.at(10) == std::pair{Source::alliances, 6 * 256} &&
          rate.steps_q8.at(11) == std::pair{Source::delegation, 6 * 256} &&
          rate.steps_q8.at(12) == std::pair{Source::embassy, 5 * 256}, "live diplomacy in favor order");
    owner.ChangeAllianceFavorMultiplier(-40);
    check(owner.GetAllianceFavorMultiplier() == 10 &&
          delegation->Remove(live.first, 0) && a.GetFavorPerDelegation() == -1 &&
          embassy->Remove(live.first, 0) && a.GetFavorPerEmbassy() == -2, "restore original modifiers");
    g.SetIsAllied(0, 2, -1, 7);
    m.rules.alliance = 3;
    check(owner.GetDiplomaticFavorPerTurn(m, false).value_q8 == 256, "refresh live treaties and rates");
    check(a.CalcFavorPerTurnFromAlliances(g, m.alive_majors, owner, -1) == 42949671,
          "alliance division uses unsigned low product");
    a.ChangeFavorPerEmbassy(INT32_MAX);
    check(a.CalculateFavorPerEmbassy(g, m.alive_majors) == INT32_MAX - 2, "single mission at high rate");
    f.p[2].embassy[0] = true;
    check(a.CalculateFavorPerEmbassy(g, m.alive_majors) == -6, "mission product wraps at 32 bits");
}

void TestWearinessDistribution() {
    Fixture f;
    auto& player = f.p[0];
    auto& source = f.game.sources[0];
    Simulation::FoundCity::Player cities;
    GameCore::Player::Religion religion{0};
    source.cities = &cities;
    const auto city = [&](Id id, Int original, Int population) {
        auto& record = cities.cities.try_emplace(id, Simulation::WorkerCityID{0, id}, religion).first->second;
        record.identity.original_owner = original;
        record.city.population = population;
    };
    city(10, 0, 5);
    city(11, 2, 2);
    city(12, 2, 6);
    city(13, 1, 1);
    city(14, 3, 30);
    city(15, 4, 3);
    city(16, 5, 0);
    city(17, 0, 5);
    player.alive_majors = {0, 1, 2, 3};
    player.at_war[2] = true;
    player.weariness[0] = 10000;
    player.weariness[1] = 89;
    player.weariness[2] = 109;
    player.weariness[3] = 9;
    WearinessDistribution distribution;
    for (auto higher : {distribution.HigherEnemyWeariness, distribution.HigherPeacefulWeariness}) {
        check(higher(player, 2, 1) && !higher(player, 1, 2) && !higher(player, 1, 1),
              "strict descending player scores");
        player.weariness[2] = -10;
        check(!higher(player, 2, 1), "signed live points");
        player.weariness[2] = 109;
    }
    for (auto larger : {distribution.LargerEnemyCity, distribution.LargerPeacefulCity,
                        distribution.LargerForeignCity, distribution.LargerFoundedCity}) {
        check(larger(source, 12, 11) && !larger(source, 11, 12) && !larger(source, 10, 17),
              "strict descending population, no ID tiebreak");
        cities.cities.at(11).city.population = 8;
        check(larger(source, 11, 12), "lookup uses live population");
        cities.cities.at(11).city.population = 2;
    }
    auto& rows = player.EditAllocatedWeariness();
    rows.push_back({99, 4});
    distribution.ApplyWarWeariness(player, source);
    check(rows.empty(), "nonpositive conversion clears old assignments");
    distribution.points_per_loss = 10;
    distribution.extra_at_war = 2;
    distribution.extra_nonfounded = 1;
    distribution.extra_founded = 0;
    distribution.ApplyWarWeariness(player, source);
    const auto matches = [&](Id i, Id city, Int amount) {
        return rows.at(i).m_cityID == city && rows.at(i).m_iAmenitiesLost == amount;
    };
    check(rows.size() == 6 && matches(0, 12, 5) && matches(1, 11, 3) && matches(2, 13, 2) &&
          matches(3, 15, 3) && matches(4, 10, 3) && matches(5, 17, 2),
          "enemy, peaceful, unrelated foreign, founded. Larger cities first, then roster order");
    check(!player.GetCityWarWeariness(14) && !player.GetCityWarWeariness(16) &&
          player.weariness[2] == 109, "subthreshold founder excluded from pool, no cost for zero population");
    Simulation::AmenitySources amenities;
    amenities.city_id = 12;
    amenities.diplomacy = &player;
    check(GameCore::City::Growth::GetAmenitiesLostFromWarWeariness(amenities) == 5, "growth reads the distribution");

    player.at_war[1] = true;
    player.met[1] = player.met[2] = true;
    player.decay_war = 70;
    player.apply_weariness = [&] { distribution.ApplyWarWeariness(player, source); };
    player.DoTurn(1);
    check(rows.size() == 2 && matches(0, 12, 3) && matches(1, 13, 1) &&
          GameCore::City::Growth::GetAmenitiesLostFromWarWeariness(amenities) == 3,
          "upkeep decays before descending opponent order and clears the previous rows");
    distribution.economic = Simulation::Economic{100, false};
    distribution.ApplyWarWeariness(player, source);
    check(rows.empty(), "disabled amenities skip all cities");
}

void TestCultureBombCounts() {
    GameCore::Player::Diplomacy p;
    p.ChangeNumTilesCultureBombed(63, 7);
    p.ChangeNumTilesCultureBombed(63, -9);
    p.ChangeNumTilesCultureBombed(0, INT32_MAX);
    p.ChangeNumTilesCultureBombed(0, 1);
    check(p.GetNumTilesCultureBombed(0) == INT32_MIN && p.GetNumTilesCultureBombed(1) == 0 &&
          p.GetNumTilesCultureBombed(63) == -2, "culture bomb counts are signed, separate and unclamped");
}

void TestAllianceModifiers() {
    Fixture f;
    PlayerEffects live{f};
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.SetAlliancesProvideSharedVis(true);
    g.SetIsAllied(0, 1, 2, 5);
    check(a.IsAlliancesProvideSharedVis() && !b.IsAlliancesProvideSharedVis() && f.visibility.size() == 2,
          "either player grants visibility");
    a.ChangeAlliancePointsModifier(2);
    b.ChangeAlliancePointsForCommonEnemyModifier(-3);
    b.ChangeAlliancePointsForTradeModifier(5);
    auto flat = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>(live, "1.00390625");
    auto enemy = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>(live, "4");
    auto trade = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>(live, "-0.00390625");
    check(flat->Apply(live.first, 0) && a.GetAlliancePointsModifier() == 3 &&
          enemy->Apply(live.second, 0) &&
          b.GetAlliancePointsForCommonEnemyModifier() == 1 && trade->Apply(live.second, 0) && b.GetAlliancePointsForTradeModifier() == 4, "three separate effect amounts");
    g.war_types.at(g.index(0, 2)) = g.war_types.at(g.index(1, 2)) = 1;
    const Int living[]{0, 1, 2};
    check(g.GetAlliancePointsPerTurn(0, 1, living) == 4 && flat->Remove(live.first, 0) && enemy->Remove(live.second, 0) &&
          trade->Remove(live.second, 0) && g.GetAlliancePointsPerTurn(0, 1, living) == -1 &&
          b.GetAlliancePointsForTradeModifier() == 5, "effect removal feeds turn calculation");

    check(g.GetAllianceModifierType(0, 1) == -1 && g.GetAllianceModifierAmount(1, 0) == 0, "pair defaults");
    g.SetAllianceModifierAmount(1, 0, 3, -8);
    check(g.GetAllianceModifierType(0, 1) == 3 && g.GetAllianceModifierAmount(0, 1) == -8 &&
          g.GetAllianceModifierType(0, 0) == -1 && !g.GetAllianceModifierAmount(1, 1) &&
          a.GetAllianceType(1, g) == 2, "symmetric modifier record independent of alliance kind");
    g.alliance_limit = 10;
    g.speed.cost_percent = 150;
    check(b.GetAllianceTurnsUntilEnd(0, g, 21) == -1 && a.GetAllianceTurnsUntilEnd(3, g, 3) == 11,
          "scaled duration without clamping or testing alliance status");
    a.SetPermanentAlliance(3, g, 12);
    check(f.p[3].HasPermanentAlliance(0, g) && a.HasDeclaredFriendship(3, g) &&
          a.GetDeclaredFriendshipTurn(3, g) == 12 && !a.HasPermanentAlliance(1, g), "permanent friend");
    a.SetHasDefensivePact(3, true, g, 13);
    a.SetResearchAgreementTech(3, 6, g, 14);
    check(g.IsInDefensivePact(3, 0) && f.p[3].GetResearchAgreementTech(0, g) == 6 &&
          g.pairs[g.index(3, 0)].research_turn == 14, "pact and research writes");
    a.SetFightingJointWar(2, 3, g, 16);
    a.alive_majors = {0, 1, 2};
    g.war_types[g.index(0, 3)] = 1;
    check(g.GetJointWarTarget(3, 0) == 2 && g.pairs[g.index(0, 3)].joint_turn == 16 &&
          a.NumMajorCivWars(g) == 1, "joint war takes target first and war count uses living majors");
}

void TestGrievanceModifiers() {
    Fixture f;
    PlayerEffects live{f};
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.ChangeGrievanceGenerationModifier(5);
    b.ChangeGrievanceGenerationModifier(-10);
    auto generation = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustGrievanceGeneration>(live, "30.05859375");
    check(generation->SupportsRemove() && generation->Apply(live.first, 0) && a.GetGrievanceGenerationModifier() == 35, "generation effect");
    a.ApplyGrievancesFromPlayer(1, 0, g, 3, "ignored");
    check(g.grievance_log.empty() && f.reports.empty(), "zero input returns before applying");
    g.effects.report = [&](Id event, Int first, Int second, Int) {
        check(event == 0x7989583f && first == 0 && second == 1 && g.GetGrievanceScore(0, 1) == 13 &&
              g.GetTensionScore(0, 1) == 13 && g.grievance_log.empty(), "report before log");
    };
    a.ApplyGrievancesFromPlayer(1, 11, g, 4, "promise", "broken", true);
    g.effects.report = {};
    const auto& first = g.grievance_log.at(0);
    check(first.player == 0 && first.other == 1 && first.turn == 4 && first.amount == 13 &&
          first.reason == "promise" && first.detail == "broken" && b.GetWarmongerModifierWith(0, g) == -13,
          "both generation rates contribute before truncation");
    g.grievance_decay_rate = 4;
    a.ChangeGrievanceDecayModifier(5);
    auto decay = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustGrievanceDecay>(live, "45");
    Simulation::Test::CheckBoolean<GameEffects::Effects::DisableGrievanceDecay>(
        live, live.second, "Disable", true, [&] { return b.IsGrievanceDecayDisabled(); });
    auto stop = Simulation::Test::CreateAmount<GameEffects::Effects::DisableGrievanceDecay>(live, nullptr);
    check(decay->SupportsRemove() && decay->Apply(live.first, 0) &&
          a.GetGrievanceDecayModifier() == 50 && g.ComputeGrievanceChangePerTurn(0, 1, 5) == -6,
          "holder decay modifier");
    b.SetGrievanceDecayDisabled(false);
    check(stop->Apply(live.second, 0) && b.IsGrievanceDecayDisabled() &&
          !g.ComputeGrievanceChangePerTurn(0, 1, 5) && stop->Remove(live.second, 0) &&
          !b.IsGrievanceDecayDisabled(), "disable defaults true and removes by inversion");
    check(decay->Remove(live.first, 0) && a.GetGrievanceDecayModifier() == 5, "remove decay");
    b.ForgiveGrievancesFromPlayer(0, 100, g, 6, "reverse");
    a.ForgiveGrievancesFromPlayer(1, 4, g, 7, "reduce");
    check(g.grievance_log.size() == 2 && g.grievance_log.back().amount == -5 &&
          g.grievance_log.back().detail.IsEmpty() && g.GetGrievanceScore(0, 1) == 8, "forgiveness sign and direction");
    a.ForgiveGrievancesFromPlayer(1, 100, g, 8, "end");
    check(g.GetGrievanceScore(0, 1) == 0 && g.GetTensionScore(0, 1) == 13 &&
          g.grievance_log.back().amount == -8 && generation->Remove(live.first, 0) && a.GetGrievanceGenerationModifier() == 5,
          "forgiveness limited to held grievances and leaves tension alone");
    a.ApplyGrievancesFromPlayer(1, 1, g, 10, "round");
    check(!g.grievance_log.back().amount && g.pairs.at(g.index(0, 1)).grievance_turn == 10,
          "nonzero input logs even after scaling to zero");
    using Entry = GameCore::Game::GrievanceLogItem;
    static_assert(sizeof(Entry) == 32);
    Entry retained{1, 3, 11, 8, "reason", "detail"};
    {
        Entry owned(retained);
        check(owned.reason.c_str() != retained.reason.c_str() &&
              owned.detail.c_str() != retained.detail.c_str(), "both keys own separate buffers");
        Entry moved(std::move(owned));
        check(owned.reason.IsEmpty() && owned.detail.IsEmpty() &&
              moved.reason == "reason" && moved.detail == "detail", "both key buffers transfer");
    }
    check(retained.reason == "reason" && retained.detail == "detail", "destroying copies preserves original keys");
    GameCore::Game::GrievanceLogItem blank;
    check(blank.reason.IsEmpty() && blank.detail.IsEmpty(), "empty grievance keys");
    GameCore::Game::GrievanceLogItem item{1, 3, 11, 8, "test", "value"};
    GameCore::Game::GrievanceLogItem copy(item);
    copy.reason = "test copy";
    GameCore::Game::GrievanceLogItem moved(std::move(copy));
    check(moved.player == 1 && moved.other == 3 && moved.turn == 11 && moved.amount == 8 &&
          moved.reason == "test copy" && moved.detail == "value" && item.reason == "test" &&
          copy.amount == 8, "copy and move both grievance keys and event fields");
    g.AddGrievanceLogEntry(item, false);
    item.detail.Empty();
    check(g.grievance_log.back().detail == "value", "log owns its strings");
    const Int count = g.GetNumGrievanceLogEntries();
    check(count == 5 && g.GetGrievanceLogEntryByIndex(count - 1) == &g.grievance_log.back() &&
          !g.GetGrievanceLogEntryByIndex(count), "live log entry and past-end rejection");
}

void TestAllianceYields() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    auto& c = f.p[2];
    auto& d = f.p[3];
    a.alive_majors = {0, 3, 2, 1};
    const Id types[]{0x40c39831, 0xd22c5d65, 0xd71225de};
    Simulation::Deals::Treaties terms{g, {}, types};
    Simulation::Test::CityProductionFixture fx;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Contact::Manager contacts{fx.game, g, sessions, 4};
    Simulation::Deals::Context deals;
    WarContext wars{deals};
    ProposalEffects proposals{wars};
    DiplomacyState state{contacts, proposals};
    fx.game.player_lifecycle.diplomacy = &state;
    for (int i = 0; i < 4; ++i) {
        fx.processor.players[i].valid = true;
        fx.game.players[i].game = &fx.game;
        fx.game.players[i].id = fx.game.player_to_index[i] = fx.game.player_to_id[i] = i;
        f.p[i].state = &state;
    }
    auto pair = [](int other) {
        return std::make_shared<Simulation::Test::AllianceSubject>(47,
            Simulation::Modifiers::Collections::AllianceReference{0, other, 1});
    };
    auto ab = pair(1), ac = pair(2), ad = pair(3);
    const auto count = fx.owner.use_count();
    auto create = [&]<class Product>(const char* value) {
        const auto before = fx.owner.use_count();
        auto result = Simulation::Test::CreateAmount<Product>(fx, value);
        check(fx.owner.use_count() == before + 1, "retained alliance owner");
        fx.definition->arguments.clear();
        return result;
    };
    g.speed.cost_percent = 150;
    auto period = create.operator()<GameEffects::Effects::AlliancePlayerResearchAgreement>("10.99609375");
    g.speed.cost_percent = 100;
    fx.processor.players[1].valid = false;
    check(!period->Apply(ab, 1) && !period->Remove(ab, 1), "reject deallocated partner");
    fx.processor.players[1].valid = true;
    a.SetAllianceResearchTurns(3);
    check(period->Apply(ab, 1) && a.GetAllianceResearchTurns() == 15 && b.GetAllianceResearchTurns() == 15 &&
          period->Remove(ab, 1) && !a.GetAllianceResearchTurns() && !b.GetAllianceResearchTurns(),
          "research period scales after conversion and removes to zero");
    period.reset();
    check(fx.owner.use_count() == count, "release shared owner after product destruction");

    GameCore::Game::Techs graph;
    Simulation::Test::SetResearchNodes(graph, {{0}, {1}});
    graph.definitions = {{100}, {100}};
    graph.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
    GameCore::Player::Techs self{graph}, partner{graph};
    g.technologies = &graph;
    g.sources[0].techs = &self;
    g.sources[1].techs = &partner;
    a.SetAllianceScienceMultiplier(1);
    auto science = create.operator()<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>("20.00390625");
    check(science->Apply(ab, 1) &&
          b.alliance_science == 20 && !a.GetScienceMultiplierFromAlliances(terms), "no research ally");
    g.SetIsAllied(0, 1, 1, 4);
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256, "both queues empty count as equal");
    self.queue = {1};
    partner.queue = {0};
    check(!a.GetScienceMultiplierFromAlliances(terms), "unrelated research");
    self.acquired[0] = true;
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256, "owner knows partner technology");
    self.acquired[0] = false;
    partner.acquired[1] = true;
    check(a.GetScienceMultiplierFromAlliances(terms) == 20 * 256 && science->Remove(ab, 1) &&
          !a.GetScienceMultiplierFromAlliances(terms) && !b.alliance_science, "ally knows owner technology");

    g.SetIsAllied(0, 2, 0, 4);
    Simulation::Test::ConstructionFixture live;
    auto& ally = live.cities.players[2];
    for (Id id : {5, 6}) ally.cities.try_emplace(id, Simulation::WorkerCityID{2, id}, live.grants.State(2).religion);
    g.sources[2].cities = &ally;
    std::vector<Id> visits;
    g.sources[2].culture_yield_q8 = [&](Id id) { visits.push_back(id); return 259; };
    auto culture = create.operator()<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>("33.49609375");
    a.SetAllianceCultureMultiplier(-1);
    check(culture->Apply(ac, 1) &&
          c.alliance_culture == 33 && a.GetCultureFromAlliances(terms) == 168 &&
          visits == std::vector<Id>{5, 6} && culture->Remove(ac, 1) && !c.alliance_culture &&
          !a.GetCultureFromAlliances(terms), "percentage and each city truncate separately");
    Simulation::Tourism::Player tourist{0}, other{2};
    state.tourism[0] = &tourist;
    state.tourism[2] = &other;
    auto tourism = create.operator()<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>("2.99609375");
    check(tourism->Apply(ac, 1) &&
          a.AllianceTourismMultiplier() == 2 && c.AllianceTourismMultiplier() == 2 && tourism->Remove(ac, 1) &&
          !a.AllianceTourismMultiplier() && !c.AllianceTourismMultiplier(), "tourism writes to existing player components");
    auto envoys = create.operator()<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>("-0.00390625");
    a.SetAllianceEnvoysIncrease(8);
    check(envoys->Apply(ac, 1) &&
          a.alliance_envoys == -1 && c.alliance_envoys == -1 && envoys->Remove(ac, 1) &&
          !a.alliance_envoys && !c.alliance_envoys, "envoy points use assignment");

    g.SetIsAllied(0, 3, 2, 4);
    g.sources[0].cities = &live.cities.players[0];
    auto faith = create.operator()<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>("2.00390625");
    auto pressure = create.operator()<GameEffects::Effects::AlliancePlayerReligiousPressure>("30");
    a.SetAllianceFaithFromCitizens(1);
    a.SetAllianceReligiousPressureIncrease(1);
    check(faith->Apply(ad, 1) && d.alliance_faith == 2 &&
          pressure->Apply(ad, 1) &&
          d.alliance_pressure == 30 && !a.GetFaithBonusFromAlliances(terms, live.religions) &&
          !a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions),
          "no religion founded by partner");
    live.religions.religions.Edit().push_back({7, 3, {}});
    live.city.faith.entries = {{GameCore::ReligionTypes(2), 5, GameCore::FixedPoint::FromRaw(100), false}};
    check(a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions) == 76,
          "pressure only where there are no followers");
    live.city.faith.entries.push_back({GameCore::ReligionTypes(7), 3, GameCore::FixedPoint::FromRaw(100), false});
    check(a.GetFaithBonusFromAlliances(terms, live.religions) == 6 * 256 &&
          !a.GetReligiousPressureIncreaseFromAlliances(live.city.faith, terms, live.religions) &&
          pressure->Remove(ad, 1) && faith->Remove(ad, 1) && !a.alliance_pressure && !d.alliance_pressure &&
          !a.alliance_faith && !d.alliance_faith, "only followers of the ally's faith contribute");
}

void TestRelationships() {
    Fixture f;
    auto& g = f.game;
    check(g.HasMet(0, 0) && !g.HasMet(0, 2) && g.GetMetTurn(1, 1) == -1, "self and new contact");
    g.SetHasMet(2, 0, 7);
    g.SetHasMet(0, 2, 8);
    check(g.GetMetTurn(2, 0) == 8 && g.HasMet(0, 2) && f.p[2].met[0] && f.p[0].met[2],
          "repeat contact writes turn and both player views");
    g.SetHasDeclaredFriendship(3, 1, true, 4);
    g.SetHasDeclaredFriendship(3, 1, true, 5);
    check(g.HasDeclaredFriendship(1, 3) && g.GetDeclaredFriendshipTurn(1, 3) == 5 &&
          !g.HasDeclaredFriendship(3, 3) && g.GetDeclaredFriendshipTurn(1, 4) == -1 &&
          f.signals.size() == 2 && f.reports.back() == std::tuple{0x8654469fu, 3, 1, 1},
          "friendship stamps and signals even a repeated declaration");
    g.SetIsInDefensivePact(3, 0, true, 2);
    check(g.IsInDefensivePact(0, 3) && !g.IsInDefensivePact(0, 0) && g.pairs[0].pact_turn == 2,
          "symmetric defensive pact");
    g.allies_share_visibility = true;
    g.SetPermanentAlliance(2, 3, 9);
    check(g.IsPermanentlyAllied(3, 2) && !g.IsAllied(2, 3) && g.HasDeclaredFriendship(2, 3) &&
          !g.IsInDefensivePact(2, 3) && f.signals.back() == std::tuple{alliance_started, 2, 3, -1} &&
          f.visibility == decltype(f.visibility){{2, 3, true}, {3, 2, true}}, "permanent grants");

    f.visibility.clear();
    f.p[1].shared_visibility = true;
    g.SetIsAllied(1, 3, 0, 6);
    const auto count = f.signals.size();
    g.SetIsAllied(3, 1, 0, 6);
    check(g.GetAllianceType(3, 1) == 0 && g.GetAllianceType(1, 1) == -1 &&
          g.IsInDefensivePact(3, 1) && f.signals.size() == count && f.visibility.size() == 2 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 1, 3, 0}, "enum zero and same-turn duplicate");
    g.SetIsAllied(1, 3, 0, 7);
    g.ResetAllianceDuration(3, 1, 8);
    check(g.GetDeclaredAllianceTurn(1, 3) == 8 && g.GetDeclaredAllianceTurn(-1, 1) == -1 &&
          f.signals.size() == count + 2 && f.visibility.size() == 2, "renew and reset");
    g.SetIsAllied(3, 1, -1, 10);
    g.ResetAllianceDuration(1, 3, 11);
    check(!g.IsInDefensivePact(1, 3) && g.GetDeclaredAllianceTurn(3, 1) == 10 &&
          f.reports.back() == std::tuple{0x450c5ddeu, 3, 1, 1} &&
          f.reports[f.reports.size()-2] == std::tuple{0x068c17efu, 3, 1, 0} &&
          f.visibility.back() == std::tuple{1, 3, false}, "removal effects and ignored reset");
}

void TestPlayerAlliance() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    auto& b = f.p[1];
    a.IndividualSetHasAllied(6, 0, g, 1);
    check(f.signals.empty(), "invalid player");
    GameCore::Player::Religion religion{0};
    Simulation::FoundCity::Player cities[2];
    for (Int i : {0, 1}) {
        cities[i].cities.try_emplace(3, Simulation::WorkerCityID{i, 3}, religion);
        g.sources[i].cities = &cities[i];
    }
    GameCore::Player::Instance roster;
    roster.city_order = {3, 1};
    cities[0].cities.try_emplace(1, Simulation::WorkerCityID{0, 1}, religion);
    g.sources[0].roster = &roster;
    std::vector<Int> order;
    g.effects.displace_spies = [&](Simulation::WorkerCityID key, Int other) {
        check(key.owner == 1 - other, "spy visitor");
        order.push_back(key.id == 1 ? 2 : key.owner);
    };
    g.effects.expel = [&](Int owner, Int) { order.push_back(10 + owner); };
    g.effects.recheck_visibility = [&](Int first, Int) { order.push_back(20 + first); };
    a.SetHasOpenBordersFrom(1, true, g, 1);
    a.SetHasAllied(1, 2, g, 2);
    b.IndividualSetHasAllied(0, 2, g, 3);
    check(a.allied[1] && b.allied[0] && a.open_borders_from[1] == 2 && b.open_borders_from[0] == 1 &&
          order == std::vector<Int>{0, 2, 1, 20}, "grant both borders and displace in city order once");
    a.IndividualSetHasAllied(1, 3, g, 4);
    check(a.open_borders_from[1] == 2 && order.size() == 8, "type switch keeps border count");
    order.clear();
    b.SetHasAllied(0, -1, g, 5);
    check(!a.allied[1] && !b.allied[0] && a.open_borders_from[1] == 1 && b.borders_closed_turn[0] == 5 &&
          order == std::vector<Int>{11, 1, 0, 2, 21}, "last border closes before spy checks");
    b.SetHasOpenBordersFrom(0, false, g, 6);
    check(b.open_borders_from[0] == 0 && b.borders_closed_turn[0] == 6 && order.back() == 11 &&
          f.signals.back() == std::tuple{borders, 1, 0, 0}, "already closed still expels");
    g.SetPermanentAlliance(0, 1, 6);
    a.SetHasAllied(1, 2, g, 7);
    check(a.open_borders_from[1] == 1 && !b.open_borders_from[0], "permanent skips border grants");
}

void TestPoints() {
    Fixture f;
    auto& g = f.game;
    auto& a = f.p[0];
    a.alliance_points.resize(2);
    a.ChangeAlliancePointsWithPlayer(2, 8);
    a.ChangeAlliancePointsWithPlayer(-1, 8);
    check(!a.GetAlliancePointsWithPlayer(-1) && !a.GetAlliancePointsWithPlayer(2), "invalid indices");
    a.ChangeAlliancePointsWithPlayer(1, -1);
    check(!a.GetAllianceLevelWithPlayer(1, g), "negative points");
    g.speed.cost_percent = 150;
    a.ChangeAlliancePointsWithPlayer(1, 15);
    check(a.GetAllianceLevelWithPlayer(1, g) == 1 && a.GetAlliancePointsWithPlayer(1) == 14,
          "game speed threshold");
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAllianceLevelWithPlayer(1, g) == 2, "inclusive threshold");
    a.alliance_points[1] = std::numeric_limits<Int>::max();
    a.ChangeAlliancePointsWithPlayer(1, 1);
    check(a.GetAlliancePointsWithPlayer(1) == std::numeric_limits<Int>::min(), "signed wrap");
    g.points_multiplier = 10;
    g.points_trade = 4;
    g.points_society = 7;
    a.trade_modifier = 2;
    f.p[1].trade_modifier = -1;
    a.common_enemy_modifier = 3;
    f.p[1].common_enemy_modifier = 2;
    a.alliance_modifier = -2;
    f.p[1].alliance_modifier = 3;
    g.effects.same_society = [](Int a, Int b) { return a == 0 && b == 1 ? 0 : -1; };
    for (Int enemy : {2, 3}) for (Int owner : {0, 1}) g.war_types[g.index(enemy, owner)] = 0;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Trade::Manager trade{map};
    const Simulation::WorkerCityID one{0, 1}, two{0, 2}, three{1, 3};
    trade.cities = {{one}, {two}, {three}};
    auto route = [&](auto from, auto to) {
        trade.graph.AddPath(from, to, {1, 2});
        trade.graph.AddRoute(from, to, {});
    };
    route(one, three);
    route(two, three);
    g.trade = &trade;
    check(CountOutgoingRoutesTo(trade, 0, 1) == 2 && !CountOutgoingRoutesTo(trade, 1, 0) &&
          g.GetAlliancePointsPerTurn(0, 1, {}) == 23, "one bonus per direction independent of count");
    route(three, one);
    const Int living[]{3, 1, 2, 0};
    check(g.GetAlliancePointsPerTurn(0, 1, living) == 33, "two directions, one common enemy bonus");
}

void TestScores() {
    Fixture f;
    auto& g = f.game;
    auto& pair = g.pairs.at(g.index(1, 2));
    g.ChangeGrievanceAndTension(1, 2, -12, 4);
    check(g.GetGrievanceScore(2, 1) == 12 && g.GetGrievanceScore(1, 2) == -12 &&
          g.GetTensionScore(1, 2) == 12 && g.GetLastTensionIncreaseTurn(2, 1) == 4,
          "negative grievance assigns other holder and positive tension");
    g.ChangeGrievanceScore(1, 2, 15, 5);
    g.ChangeTensionScore(2, 1, -13, 5);
    check(pair.holder == 1 && pair.grievance == 3 && pair.grievance_turn == 5 &&
          !g.GetTensionScore(2, 1) && g.GetLastTensionIncreaseTurn(1, 2) == 4, "crossover and floor");
    g.ChangeGrievanceScore(2, 1, 3, 6);
    check(!g.GetGrievanceScore(1, 2) && pair.holder == 1, "exact cancellation retains holder");
    g.DecayGrievanceScore(1, 2, 7);
    check(pair.holder == -1 && pair.grievance_turn == 6 && !g.GetGrievanceScore(1, 2) &&
          !g.GetTensionScore(1, 1) && !g.GetGrievanceScore(1, 1) &&
          g.GetLastTensionIncreaseTurn(-1, 2) == -1, "decay clears holder without restamping");
    g.ChangeGrievanceAndTension(1, 2, 19, 7);
    g.grievance_decay_rate = 5;
    f.p[1].grievance_decay_disabled = true;
    f.p[1].grievance_decay_modifier = 50;
    check(g.ComputeGrievanceChangePerTurn(1, 2, 8) == -7 &&
          g.GetGrievanceChangePerTurn(2, 1, 8) == -7, "holder percent truncates toward zero");
    f.p[2].grievance_decay_disabled = true;
    check(!g.ComputeGrievanceChangePerTurn(1, 2, 8), "other player disables decay");
    f.p[2].grievance_decay_disabled = false;
    f.p[1].grievance_decay_modifier = -30;
    g.war_types[g.index(1, 2)] = 0;
    check(!g.ComputeGrievanceChangePerTurn(2, 1, 8), "wartime freeze");
    g.war_types[g.index(1, 2)] = -1;
    g.DecayGrievanceScore(2, 1, 9);
    check(g.GetGrievanceScore(1, 2) == 14 && g.GetTensionScore(2, 1) == 19,
          "negative modifier ignored, tension unaffected");
}

void TestOccupation() {
    Fixture f;
    auto& g = f.game;
    g.grievance_decay_rate = 6;
    g.possess_capital = 12;
    g.possess_city = 3;
    GameCore::AI::Diplomatic occ[2];
    occ[0].occupying[1] = occ[1].occupying[0] = true;
    g.sources[0].occupation = &occ[0];
    g.sources[1].occupation = &occ[1];
    GameCore::Player::Religion religion{1};
    Simulation::FoundCity::Player cities;
    auto& city = cities.cities.try_emplace(7, Simulation::WorkerCityID{1, 7}, religion).first->second;
    city.original_capital = true;
    city.identity.original_owner = 0;
    g.sources[1].cities = &cities;
    check(g.sources[1].IsOccupyingOriginalCapital(0) && !g.sources[1].IsOccupyingOriginalCapital(1),
          "original capital checks original owner");
    g.DecayGrievanceScore(0, 1, 1);
    auto& pair = g.pairs[g.index(0, 1)];
    check(pair.grievance == 9 && pair.holder == -1 && g.GetGrievanceScore(0, 1) == 0,
          "occupation without a holder changes the raw amount only");
    g.ChangeGrievanceScore(0, 1, 1, 2);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 2) == 3 && g.ComputeGrievanceChangePerTurn(1, 0, 2) == 3,
          "occupation signs and capital precedence");
    GameCore::Player::CulturalIdentity player{1};
    Simulation::Identity::Context world{};
    Simulation::Governors::Rules rules;
    Simulation::City capital{1, 0};
    GameCore::City::CulturalIdentity host{capital, 0, {21, 12}};
    host.capital = true;
    Simulation::Governors::Site site{7, host};
    GameCore::Player::Governors governors{player, world, rules, {&site, 1}};
    auto& governor = governors.instances[2];
    governor.id = 0x20002;
    governor.assigned = site.key();
    g.sources[1].governors = &governors;
    governor.owner = 1;
    Simulation::Test::GovernorEffectFixture effects(governors, governor);
    auto points = effects.Create<GameEffects::Effects::AdjustGovernorAlliancePoints>("5");
    auto score = effects.CreateWith<GameEffects::Effects::AdjustGovernorGrievenceScore>({{"Score", "7"}, {"Turns", "2"}});
    points->Apply(effects.subject, 6);
    score->Apply(effects.subject, 6);
    governor.AddModifiedGrievancePoints(-1, 3);
    check(governor.GetModifiedGrievancePointsCalculated(6) == 6 &&
          !governor.GetModifiedGrievancePointsCalculated(5),
          "governor intervals");
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "assignment alone has no effect");
    governor.established = true;
    check(g.ComputeGrievanceChangePerTurn(1, 0, 6) == -3 && g.GetAlliancePointsPerTurn(0, 1, {}) == 5,
          "established governor at holder capital");
    points->Remove(effects.subject, 6);
    score->Remove(effects.subject, 6);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 4 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "live removal leaves the independent negative score");
    host.capital = false;
    governor.ChangeAlliancePoints(-2);
    check(g.ComputeGrievanceChangePerTurn(0, 1, 6) == 3 && !g.GetAlliancePointsPerTurn(0, 1, {}),
          "non-capital and nonpositive governor points");
}

void TestTurn() {
    Fixture f;
    auto& g = f.game;
    const Int living[]{2, 0, 1};
    g.ever_alive_majors = {3, 1, 2, 0};
    g.points_multiplier = 5;
    g.friendship_limit = 10;
    g.alliance_limit = 20;
    g.speed.scaling = {{0xafc894aa, 100, {{10, 4}, {20, 3}}}};
    g.grievance_decay_rate = 4;
    g.SetHasMet(0, 3, 0);
    g.SetHasMet(1, 3, 0);
    g.war_types[g.index(1, 3)] = 0;
    for (Int i : {0, 1, 2}) g.ChangeGrievanceScore(i, 3, 9, 1);
    f.p[0].SetHasAllied(2, 1, g, 1);
    g.SetHasDeclaredFriendship(0, 2, true, 1);
    g.SetHasDeclaredFriendship(1, 2, true, 1);
    g.SetPermanentAlliance(0, 1, 1);
    f.p[0].SetHasAllied(1, 1, g, 0);
    f.p[2].alliance_points[0] = 9;
    f.signals.clear();
    g.DoTurn(4, living);
    check(f.notices.empty() && f.signals.empty() && g.IsAllied(1, 0) &&
          f.p[2].alliance_points[0] == 14 && f.p[0].alliance_points[2] == 5,
          "cutoff gate, lower ID level drives signal");
    check(g.GetGrievanceScore(0, 3) == 5 && g.GetGrievanceScore(1, 3) == 9 &&
          g.GetGrievanceScore(2, 3) == 9, "ever-alive decay skips wars and unmet");
    g.DoTurn(5, living);
    check(!g.IsAllied(0, 2) && !g.HasDeclaredFriendship(2, 0) && g.HasDeclaredFriendship(1, 2) &&
          g.HasDeclaredFriendship(1, 0) && !g.IsAllied(0, 1) && g.IsPermanentlyAllied(1, 0) &&
          g.GetDeclaredFriendshipTurn(0, 2) == 5 && g.GetGrievanceScore(0, 3) == 1,
          "expiry and permanent friendship exception");
    check(f.signals.at(0) == std::tuple{alliance_level, 0, 2, 2} &&
          f.signals.at(1) == std::tuple{alliance_level, 0, 1, 2} &&
          f.signals.at(2) == std::tuple{alliance_ended, 2, 0, 1},
          "points pass precedes roster-ordered expiration");
    check(f.notices == decltype(f.notices){{0x26f5feecu, 2, 0}, {0x26f5feecu, 0, 2},
          {0x26f5feecu, 1, 0}, {0x26f5feecu, 0, 1}, {0xff0932c7u, 0, 2},
          {0xff0932c7u, 2, 0}, {0xff0932c7u, 1, 0}, {0xff0932c7u, 0, 1}},
          "notifications second party first, once per pair");
    f.notices.clear();
    g.DoTurn(6, living);
    check(!g.HasDeclaredFriendship(1, 2) && !g.GetGrievanceScore(0, 3) &&
          f.notices == decltype(f.notices){{0x8090125au, 1, 2}, {0x8090125au, 2, 1}},
          "strictly older friendship expires");
}

void TestResearch() {
    Fixture f;
    auto& g = f.game;
    GameCore::Game::Techs graph;
    for (Int i = 0; i < 5; ++i) {
        graph.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        graph.definitions.push_back({100});
        graph.boosts.push_back({i, 40});
    }
    graph.definitions[4].repeatable = true;
    graph.iteration = {GameCore::TechTypes{2}, GameCore::TechTypes{-1}, GameCore::TechTypes{1}, GameCore::TechTypes{0}, GameCore::TechTypes{3}, GameCore::TechTypes{4}};
    GameCore::Player::Techs a{graph}, b{graph};
    a.acquired[0] = true;
    b.acquired[2] = b.acquired[3] = b.acquired[4] = true;
    b.boost_triggered[1] = true;
    g.technologies = &graph;
    g.sources[0].techs = &a;
    g.sources[1].techs = &b;
    check(g.FindBestTechtoStealFromPlayer(0, -1) == -1 &&
          g.FindBestTechtoStealFromPlayer(0, 1) == 3, "last nonrepeatable technology");
    g.critical_techs = {2, 1, 4};
    check(g.FindBestTechtoStealFromPlayer(0, 1) == 1 && g.FindBestTechtoStealFromPlayer(1, 0) == 0,
          "critical takes priority, partner boost qualifies");
    graph.definitions[1].present = false;
    check(g.FindBestTechtoStealFromPlayer(0, 1) == 2, "skip missing technology rows");
    graph.definitions[1].present = true;
    g.SetIsAllied(0, 1, 3, 2);
    g.research_alliance = 3;
    g.friendship_limit = 4;
    g.alliance_limit = 6;
    f.p[0].alliance_research_turns = 2;
    check(f.p[0].GetAllianceResearchTurns() == 2, "research period");
    std::vector<Int> awards;
    for (Int owner : {0, 1}) {
        g.sources[owner].research_effects.boost = [&, owner](auto type, Int tech, Int, Int source) {
            if (type != Simulation::Research::BoostReport::triggered) return;
            check(source == 5 && (!owner || a.boost_triggered[1]), "ordered boosts with source five");
            awards.push_back(tech);
        };
    }
    const Int living[]{1, 0};
    g.DoTurn(4, living);
    g.DoTurn(5, living);
    check(awards.empty(), "friendship gate and partial period");
    g.DoTurn(6, living);
    check(awards == std::vector<Int>{1, 0} && a.progress_q8[1] > 0 && b.progress_q8[0] > 0 &&
          g.FindBestTechtoStealFromPlayer(1, 0) == -1, "two directed boosts");
    g.DoTurn(8, living);
    check(awards == std::vector<Int>{1, 0, 2} && g.IsAllied(0, 1), "exact alliance cutoff");
    g.DoTurn(10, living);
    check(!g.IsAllied(0, 1) && !a.boost_triggered[3], "expiry occurs before research");
}
} // namespace

int main() {
    try {
        TestRelationComponent();
        TestSymmetricDeals();
        TestRelationSetup();
        TestDiplomaticFavor();
        TestWearinessDistribution();
        TestCultureBombCounts();
        TestAllianceModifiers();
        TestGrievanceModifiers();
        TestAllianceYields();
        TestRelationships();
        TestPlayerAlliance();
        TestPoints();
        TestScores();
        TestOccupation();
        TestTurn();
        TestResearch();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x29820f0 DiplomaticRelations::LogAllianceMade
// XP2 test 0x2982190 DiplomaticRelations::LogAllianceEnded
// XP2 test 0x2982250 DiplomaticRelations::LogDeal
// XP2 test 0x2983d30 DiplomaticRelations::LogDiplomaticEvent
// XP2 test 0x2984c20 DiplomaticRelations::GetWarTypeString
// XP2 test 0x2985c20 DiplomaticRelations::GetGrievanceChangeTooltip
// XP2 test 0x2985c70 DiplomaticRelations::LogGaveInfluence
// XP2 test 0x2985d10 DiplomaticRelations::LogDenouncement
// XP2 test 0x2985db0 DiplomaticRelations::LogCityConquered
// XP2 test 0x2985e40 DiplomaticRelations::LogDelegation
// XP2 test 0x2985ee0 DiplomaticRelations::LogEmbassy
// XP2 test 0x2985f80 DiplomaticRelations::LogPromiseMade
// XP2 test 0x2986070 DiplomaticRelations::LogPromiseRefused
// XP2 test 0x2986160 DiplomaticRelations::LogPromiseKept
// XP2 test 0x2986250 DiplomaticRelations::LogPromiseBroken
// XP2 test 0x29863a0 DiplomaticRelations::LogTeamWarDeclaration
// XP2 test 0x2986500 DiplomaticRelations::GetAllianceTypeLevelEffectText

// XP2 test 0x2988a30 GrievanceLogItem::toString
