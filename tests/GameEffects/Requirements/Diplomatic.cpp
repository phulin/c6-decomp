#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Diplomatic.hpp"
#include "GameEffects/Requirements/CityEvent.hpp"
#include "GameCore/Player/Stats.hpp"
#include "ConstructionFixture.hpp"
#include "GameEffects/Requirements/Treaty.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    Test::ConstructionFixture map;
    GameCore::Game::DiplomaticRelations game{3};
    GameCore::Player::Diplomacy states[3];
    GameCore::Player::Instance players[3];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]};
    const PlayerView* views[3]{&a, &b, &c};
    int turn = 20;
    int majors[3]{0, 1, 2};
    bool alive[3]{true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<int> { if (o) return o->GetInstanceId(); return {}; },
        [this](int id) { return id >= 0 && id < 3 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](int id) { return alive[id]; }};
    Deals::Treaties treaties{game, {}, {}, majors};
    Deals::Context context;
    GameCore::Diplomacy::Deal::Manager manager{context};
    Diplomacy::WarContext war{context};
    Diplomacy::ProposalEffects promises{war};
    TreatySignals trade{q, r, manager, promises};
    Congress::EmergencyStore emergencies;
    CityEventSignals conversions{q, r, promises, emergencies, {}};
    GameCore::Player::Congress owner;
    GameCore::Player::Stats counters{map.grants.State(0).treasury, owner};
    DiplomaticArguments args;
    std::vector<PlotCoord> camps;
    std::vector<KnownUnitType> units;
    DiplomaticConditions events{conversions, trade, map.cities, map.yields,
        [this](int id) -> const GameCore::Player::Stats& {
            check(id == 0, "statistics observer");
            return counters;
        },
        [this](int id) -> std::span<const PlotCoord> {
            check(id == 0, "camp observer");
            return camps;
        },
        [this](int id, int other) -> std::span<const KnownUnitType> {
            check(id == 0 && other == 1, "unit observation direction");
            return units;
        }};

    Fixture() {
        map.grants.State(1);
        events.arguments = [&](const Parameters&) { return args; };
        context.treaties = &treaties;
        context.turn = turn;
        for (int i : majors) {
            players[i].id = states[i].player = i;
            states[i].borders_closed_turn.fill(-1);
            game.players[i] = &states[i];
        }
    }

    template<class T> void registration(std::string_view name) {
        GameEffects::RequirementSystem system;
        check(name == T::GetTypeName() && events.Register(system, 9, name), "leaf name");
        auto leaf = system.leaf_types.at(9).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "registered leaf type");
    }
};

void registration() {
    Fixture f;
    f.registration<GameEffects::Requirements::PlayerCivilized>("REQUIREMENT_PLAYER_CIVILIZED");
    f.registration<GameEffects::Requirements::PlayerIsNotWarmonger>("REQUIREMENT_PLAYER_IS_NOT_WARMONGER");
    f.registration<GameEffects::Requirements::NearCultureBorder>("REQUIREMENT_NEAR_CULTURE_BORDER");
    f.registration<GameEffects::Requirements::PlayerIsSameReligion>("REQUIREMENT_PLAYER_IS_SAME_RELIGION");
    f.registration<GameEffects::Requirements::PlayerIsSharingInfo>("REQUIREMENT_PLAYER_IS_SHARING_INFO");
    check(f.r.started.Empty() && f.trade.borders.Empty() && f.trade.embassy.Empty() &&
          f.trade.friendship.Empty() && f.trade.delegation.Empty() && f.conversions.converted.Empty() &&
          f.events.friendship_ended.Empty(), "release listeners");
}

void camps() {
    Fixture f;
    GameEffects::Requirements::PlayerCivilized leaf(f.events);
    f.counters.history.observations.camps[1] = 3;
    f.args.cleared_camp_q8 = 2 * 256 + 255;
    f.args.threshold_q8 = 6 * 256;
    f.args.city_distance_q8 = 256;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "strict score threshold");
    f.counters.history.observations.camps[1] = 4;
    f.r.started.Emit(&f.b);
    check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met, "subject turn ignored");
    f.r.started.Emit(&f.a);
    check(leaf.IsMet(), "context turn retest");
    auto& cities = f.map.cities.players[1].cities;
    auto add = [&](unsigned id, PlotCoord location) {
        auto& city = cities.try_emplace(id, WorkerCityID{1, id}, f.map.grants.State(1).religion).first->second;
        city.identity.location = location;
    };
    add(0, {0, 2});
    f.camps = {{15, 2}};
    f.args.below_threshold = true;
    f.args.threshold_q8 = -2 * 256;
    f.args.ignored_camp_q8 = 2 * 256;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "one ignored camp at wrapped edge");
    add(1, {14, 2});
    check(leaf.Test() == GameEffects::RequirementState::Met, "same camp counts per city and supersedes cleared score");
    f.params.subject = f.params.context;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "ignore self");
}

void grievances() {
    Fixture f;
    auto leaf = std::make_shared<GameEffects::Requirements::PlayerIsNotWarmonger>(f.events);
    auto& pair = f.game.pairs[f.game.index(2,1)];
    pair.holder = 2;
    pair.grievance = 7;
    check(leaf->Initialize(f.params) && leaf->IsMet(), "unmet major");
    f.game.SetHasMet(0, 2, f.turn);
    f.r.started.Emit(&f.a);
    check(leaf->IsMet() && leaf->Test() == GameEffects::RequirementState::NotMet, "context turn ignored");
    f.r.started.Emit(&f.b);
    check(!leaf->IsMet(), "subject turn refreshes known grievance");
    pair.holder = 1;
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "negative modifier also fails");
    f.alive[2] = false;
    check(leaf->Test() == GameEffects::RequirementState::Met, "exclude dead majors");
    int notifications = 0;
    leaf->GetOnStateChanged().Subscribe([&](auto*, auto, auto) { ++notifications; });
    f.r.started.Emit(nullptr);
    f.r.started.Emit(&f.b);
    f.r.started.Emit(&f.b);
    check(leaf->IsMet() && notifications == 1, "only subject transition notifies");
    leaf.reset();
    check(f.r.started.Empty(), "weak listener releases");
}

void borders() {
    Fixture f;
    GameEffects::Requirements::NearCultureBorder leaf(f.events);
    f.args.allowed_distance_q8 = 256;
    f.args.units_q8 = 2 * 256 + 201;
    f.args.lookback_q8 = 10 * 256;
    const KnownUnit excluded[]{{0, {6, 6}}, {1, {6, 6}}};
    std::vector<KnownUnit> seen{{2, {6, 6}}, {3, {6, 6}}, {0, {12, 6}}};
    auto& domestic = f.map.yields.plots.at(f.map.map.GetPlotIndex({7, 6}));
    domestic.owner = 1;
    domestic.city_id = 1;
    seen.insert(seen.end(), 3, KnownUnit{1, {7, 6}});
    f.units = {{true, false, 0, excluded}, {false, true, 0, excluded},
               {false, false, 2, excluded}, {false, false, 0, seen}};
    auto& promise = f.states[0].promises[1][0x9c55a0d8];
    promise.turn = 2;
    check(leaf.Initialize(f.params) && !leaf.IsMet() && !promise.broken,
          "skip excluded types and stale observations, truncate three domestic units");
    seen.push_back({0, {7, 6}});
    f.units.back().observations = seen;
    f.states[0].AddIncursionData(1, 0x626c7a34, 10);
    f.r.started.Emit(&f.a);
    check(!leaf.IsMet() && !promise.broken, "ignore observer turn");
    f.r.started.Emit(&f.b);
    check(leaf.IsMet() && promise.broken, "four domestic units and one foreign, strict lookback");
    f.states[0].AddIncursionData(1, 0x626c7a34, 11);
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "recent liberator");
    f.params.subject = f.params.context;
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NeverMet, "same player");
    f.params.subject.reset();
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "missing subject");
}

void religion_match() {
    Fixture f;
    GameEffects::Requirements::PlayerIsSameReligion leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "two absent religions");
    auto& game = f.map.religions;
    game.religions.Edit().push_back({3, 1, {1, 1}});
    f.map.city.faith.majority = 3;
    GameCore::City::Religion* cities[]{&f.map.city.faith};
    game.ever_alive_cities = cities;
    f.conversions.converted.Emit(f.a, f.c, f.map.city.key);
    check(!leaf.IsMet() && leaf.ArePlayersFollowingSameReligion(0, 1), "only recipient matters");
    f.conversions.converted.Emit(f.b, f.a, f.map.city.key);
    check(leaf.IsMet(), "context majority matches subject founder");
    game.religions.Edit().push_back({4, 0, {2, 2}});
    f.conversions.converted.Emit(f.c, f.b, f.map.city.key);
    check(!leaf.IsMet(), "founded overrides majority and subject recipient invalidates");
}

void exchanges() {
    Fixture f;
    GameEffects::Requirements::PlayerIsSharingInfo well(f.events), poorly(f.events);
    check(well.Initialize(f.params), "default sharing");
    f.args.sharing_well = false;
    check(poorly.Initialize(f.params) && poorly.IsMet(), "no sharing");
    f.states[1].open_borders_from[0] = 1;
    f.states[0].delegation[1] = true;
    f.trade.delegation.Emit(f.a, f.b);
    check(poorly.IsMet(), "reverse borders ignored");
    f.states[0].open_borders_from[1] = 1;
    f.trade.borders.Emit(f.b, f.c);
    check(poorly.IsMet(), "wrong pair ignored");
    f.trade.borders.Emit(f.b, f.a);
    check(!well.IsMet() && !poorly.IsMet(), "two signals meet neither threshold");
    f.states[1].embassy[0] = true;
    f.trade.embassy.Emit(f.a, f.b);
    check(well.IsMet(), "third signal from reverse embassy");
    f.states[1].embassy[0] = false;
    f.trade.embassy_ended.Emit(f.b, f.a);
    check(!well.IsMet(), "ended embassy");
    f.game.SetHasDeclaredFriendship(0, 1, true, f.turn);
    f.trade.friendship.Emit(f.b, f.a);
    check(well.IsMet(), "friendship counts");
    f.game.SetHasDeclaredFriendship(0, 1, false, f.turn);
    f.events.friendship_ended.Emit(f.a, f.b);
    check(!well.IsMet(), "friendship ended");
    f.states[0].delegation[1] = false;
    f.trade.delegation_ended.Emit(f.a, f.b);
    check(poorly.IsMet(), "delegation ended");
    f.states[0].open_borders_from[1] = 0;
    f.states[1].delegation[0] = true;
    f.states[0].embassy[1] = true;
    f.trade.borders_ended.Emit(f.a, f.b);
    check(!poorly.IsMet(), "opposite delegations and embassies");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlayerCivilized(f.events));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsNotWarmonger(f.events));
    CheckFreshRequirement(GameEffects::Requirements::NearCultureBorder(f.events));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsSameReligion(f.events));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsSharingInfo(f.events));
}

} // namespace

int main() {
    try {
        test_constructors();
        registration();
        camps();
        grievances();
        borders();
        religion_match();
        exchanges();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
