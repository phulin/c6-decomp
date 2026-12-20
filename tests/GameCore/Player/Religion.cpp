#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "PlayerArchiveFixture.hpp"
#include "Simulation/Requirements/Signal.hpp"
#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Player/Processor.hpp"
#include "ConstructionFixture.hpp"
#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

#include "Serialization/Array.hpp"
#include "Serialization/Stream.hpp"
#include <sstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

void CheckReligionInCity();
void CheckReligiousAiAndContracts();

namespace {

using namespace Simulation::Religion;
using List = GameCore::City::ReligionInCityList;
constexpr Q8 unit = 256;

GameCore::City::ReligionInCity city_row(Id type, int followers = 0, Q8 pressure = 0,
                                        Q8 remainder = 0, bool initiated = false) {
    GameCore::City::ReligionInCity result(GameCore::ReligionTypes(type), followers,
                                         GameCore::FixedPoint::FromRaw(pressure), initiated);
    result.m_xRemainder.SetRaw(remainder);
    return result;
}

const GameCore::Game::ReligionData religions[] = {
    {1, 4, {2, 2}, true}, {2, 5, {9, 9}}, {0, 6, {7, 7}}
};

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Recorder : Effects {
    std::string events;
    Id sender = none, recipient = none, previous = none, current = none;
    Id responsible = none, owner = none;
    bool before = false, after = false;
    int turns_on_report = 0;
    std::vector<const GameCore::City::Religion*> reports{};
    bool alliance = false;
    Q8 outgoing = 0, reverse = 0;
    mutable std::string queries;
    mutable Id first = none, second = none;

    void GiveFreeTokenToPlayer(Id from, Id to) override {
        events += 'E';
        sender = from;
        recipient = to;
    }
    void CityChangedReligion(GameCore::City::Religion& city, Id old, Id type) override {
        events += 'C';
        previous = old;
        current = type;
        before = city.HasBeenInitiated(type);
        check(city.majority == type, "majority written before signal");
    }
    void ReportReligion(const GameCore::City::Religion& city, Id type) override {
        events += 'R';
        reports.push_back(&city);
        after = city.HasBeenInitiated(type);
        check(type == current, "report carries new majority");
    }
    void PlayerSignal(Id actor, Id player, Id type) override {
        events += 'P';
        responsible = actor;
        owner = player;
        check(type == current, "player signal carries new majority");
    }
    void SetHasCityConvertedBy(Id player, Id actor, const GameCore::City::Religion&) override {
        events += 'D';
        check(player == owner && actor == responsible, "conversion direction");
    }
    void ReportFollowers(const GameCore::City::Religion& city) override {
        events += 'F';
        turns_on_report = city.turns;
    }
    bool ReligiousAlliance(Id a, Id b) const override {
        queries += 'A';
        first = a;
        second = b;
        return alliance;
    }
    Q8 TradePressure(const GameCore::City::Religion& source, const GameCore::City::Religion&, Id type, bool back) const override {
        check(source.majority == type, "only matching religion can travel via trade");
        queries += back ? 'B' : 'O';
        return back ? reverse : outgoing;
    }
};

struct Fixture {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    Recorder record;
    GameCore::Player::Religion owner{5};
    Simulation::City city{3, 0};
    CityView view{city, owner, {3, 2}};
    GameCore::City::Religion state{&view};
    GameCore::City::Religion* cities[1]{&state};
    GameCore::Game::Religion game{map, record, {}, religions, cities, cities};
};

struct FaithFixture : Fixture, PantheonEffects {
    Simulation::World::Religion world{};
    FaithInputs in{world};
    std::string events, queries;
    Q8 projected = 0, current = 0;
    Id quote = 25, last_formation = none;
    bool alter_on_signal = false;
    Q8 before_payment = 0;
    std::vector<const GameCore::City::Religion*> city_signals{};

    void BeliefAdded(Id player, Id religion, Id belief) override {
        events += 'A';
        check(player == owner.id && religion == 0 && world.players.at(player).GetPantheon() == belief,
              "belief signal sees updated pantheon");
        before_payment = world.players.at(player).GetFaithBalance();
    }
    void CityPantheonChanged(GameCore::City::Religion& target, Id previous, Id belief) override {
        events += 'Y';
        check(previous == none && belief == target.GetActivePantheon(world), "city pantheon payload");
        city_signals.push_back(&target);
    }
    void ReportPantheon(Id player, Id belief) override {
        events += 'H';
        check(player == owner.id && belief == state.GetActivePantheon(world), "pantheon report");
    }
    void PantheonFounded(Id player, Id belief) override {
        events += 'X';
        check(player == owner.id && belief == state.GetActivePantheon(world) && record.reports.empty(),
              "final signal before city reports");
    }

    bool CanTrain(std::uint32_t city_id, Id type) override {
        queries += "u" + std::to_string(type) + std::to_string(city_id);
        return city_id != 9;
    }
    bool CanConstruct(std::uint32_t city_id, Id type) override {
        queries += "b" + std::to_string(type) + std::to_string(city_id);
        return city_id != 3;
    }
    Id PurchaseCost(std::uint32_t city_id, FaithItem kind, Id type, Id formation) override {
        last_formation = formation;
        queries += kind == FaithItem::unit ? 'U' : kind == FaithItem::building ? 'B' : 'D';
        if (type == 2 && city_id == 3) return quote - 1;
        if (type == 1 && city_id == 9) return quote + 1;
        return quote;
    }
    void NotifyPurchase(Id player, FaithItem kind, Id type) override {
        check(player == owner.id, "purchase recipient");
        events += kind == FaithItem::unit ? 'U' : 'B';
        events += std::to_string(type);
    }
    void Notify(Id player, FaithNotice notice) override {
        check(player == owner.id, "choice recipient");
        check(state.turns != -1, "forecast refreshed before choice notifications");
        switch (notice) {
        case FaithNotice::choose_pantheon: events += 'P'; break;
        case FaithNotice::choose_religion: events += 'R'; break;
        case FaithNotice::choose_belief: events += 'B'; break;
        default: throw std::runtime_error("unexpected faith notice");
        }
    }
    void PurchaseSignal(Id player, Q8 next, Q8 old) override {
        check(player == owner.id && old == world.players.at(player).GetFaithBalance(),
              "purchase signal reads live balance");
        events += 'S';
        projected = next;
        current = old;
        if (alter_on_signal) {
            world.players.at(player).faith_q8 += 5;
            owner.Values().faith_rate_change = 300;
        }
    }
    void BalanceSignal(Id player, Q8 value) override {
        check(player == owner.id && world.players.at(player).GetFaithBalance() == value,
              "write before balance signal");
        events += 'C';
    }
    void Report(Id player, FaithReport report) override {
        check(player == owner.id, "report owner");
        events += report == FaithReport::rate ? 'T' : 'F';
    }
};

void faith_state() {
    FaithFixture f;
    auto& p = f.owner;
    auto& state = f.world.players.at(p.id);
    constexpr auto low = std::numeric_limits<Q8>::min();
    constexpr auto high = std::numeric_limits<Q8>::max();
    p.SetFaithBalance(-1, f.world, f);
    p.SetFaithBalance(-1, f.world, f);
    p.ChangeFaithBalance(low, f.world, f);
    p.ChangeFaithBalance(-1, f.world, f);
    check(state.GetFaithBalance() == low && f.events == "CFCF", "signed saturation and no-op");
    p.ChangeFaithBalance(high, f.world, f);
    check(state.GetFaithBalance() == -1, "opposite signs");
    p.SetFaithBalance(1, f.world, f);
    p.ChangeFaithBalance(high, f.world, f);
    check(state.GetFaithBalance() == high && f.events == "CFCFCFCFCF", "maximum faith");
    f.events.clear();
    p.SetFaithRateChange(high, f);
    p.SetFaithRateChange(high, f);
    p.ChangeFaithRateChange(1, f);
    check(p.GetFaithRateChange() == low && f.events == "TT", "rate wraps and only reports changes");
}

void pantheon_eligibility() {
    FaithFixture f;
    auto& p = f.owner;
    p.id = 1;
    f.world.pantheon_player = 1;
    p.SetFaithBalance(6399, f.world, f);
    check(!p.CanCreatePantheon(true, f.game, f.world) &&
          p.CanCreatePantheon(false, f.game, f.world), "skip cost only");
    // native-major-npc-pantheon-3/action/setup/faith.json
    p.SetFaithBalance(6400, f.world, f);
    check(f.world.CanFoundPantheonThisTurn(1) && p.CanCreatePantheon(true, f.game, f.world),
          "archived NPC eligibility at threshold");
    f.world.pantheon_player = 0;
    check(!p.CanCreatePantheon(false, f.game, f.world), "wrong turn even without cost");
    p.id = 0;
    // native-small-pantheon-1/action/pantheon-{setup,result}.json
    p.SetFaithBalance(6400, f.world, f);
    check(f.game.GetMinimumFaithNextPantheon() == 25 && p.CanCreatePantheon(true, f.game, f.world),
          "threshold from archived player zero setup");
    p.SetPantheon(15, f.world);
    check(f.state.GetActivePantheon(f.world) == 15 && !p.CanCreatePantheon(false, f.game, f.world) &&
          !p.CanCreatePantheon(true, f.game, f.world), "archived pantheon and repeat rejection");
    p.SetPantheon(none, f.world);
    f.game.rules.found_pantheons = false;
    check(!p.CanCreatePantheon(true, f.game, f.world), "disabled capability");
    f.game.rules.found_pantheons = true;
    p.id = f.world.pantheon_player = 5;
    check(!p.CanCreatePantheon(false, f.game, f.world), "founded religion");
    p.id = f.world.pantheon_player = 6;
    check(p.CanCreatePantheon(false, f.game, f.world), "type zero does not block");
    GameCore::AI::Religious ai;
    ai.ChoosePantheon();
    check(ai.pantheonPending() && f.state.GetActivePantheon(f.world) == none, "queue AI choice only");
}

void found_pantheon() {
    FaithFixture f;
    auto& game = f.game;
    auto& p = f.owner;
    p.id = 0;
    constexpr std::uint32_t initiation = 2186833651u;
    std::uint32_t hashes[16]{};
    hashes[1] = 0x7ff;
    hashes[2] = 0x800;
    hashes[15] = initiation;
    game.beliefs.hashes = hashes;
    check(game.beliefs.GetTypeIndex(0x7ff) == none && game.beliefs.GetTypeIndex(0x800) == 2 &&
          game.beliefs.GetTypeIndex(1) == 1 && game.beliefs.GetIndex(initiation) == 15 &&
          game.beliefs.GetIndex(16) == none && game.beliefs.GetIndex(0x801) == none,
          "direct indices, unsigned hash threshold and missing definitions");
    const Id roster[]{0, 1, 2, 3};
    game.ever_alive_players = roster;
    GameCore::Player::Religion other{1};
    CityView foreign_view{f.city, other, {4, 2}};
    CityView owned_view{f.city, p, {5, 2}};
    GameCore::City::Religion foreign{&foreign_view}, owned{&owned_view};
    GameCore::City::Religion* cities[]{&f.state, &foreign, &owned};
    game.ever_alive_cities = cities;
    f.record.current = 0;
    game.UpdatePlayerCities(1);
    check(f.record.reports == std::vector<const GameCore::City::Religion*>{&foreign}, "ordered owner reports");
    f.record.reports.clear();

    auto& state = f.world.players.at(0);
    f.world.players.at(2).pantheon = 1;
    state.faith_q8 = 6400;
    check(game.IsInSomePantheon(1, f.world) && !game.IsInSomePantheon(none, f.world) &&
          !game.IsInSomePantheon(15, f.world), "includes cityless former players, excludes none");
    game.FoundPantheon(p, 1, f.world, f);
    game.FoundPantheon(p, 9999, f.world, f);
    GameCore::Player::Religion invalid{none};
    game.FoundPantheon(invalid, initiation, f.world, f);
    check(f.events.empty() && state.GetFaithBalance() == 6400 && !state.HasCreatedPantheon(),
          "duplicate belief and invalid inputs do nothing");
    // native-small-pantheon-1/action streams at byte 35887.
    f.world.pantheon_player = 0;
    game.FoundPantheon(p, initiation, f.world, f);
    check(f.events == "ACFYYHX" && f.before_payment == 6400 && state.GetFaithBalance() == 0 &&
          state.GetPantheon() == 15 && f.record.reports == f.city_signals &&
          f.city_signals == std::vector<const GameCore::City::Religion*>{&f.state, &owned},
          "archived balance and belief, synthetic ordered propagation");
    game.FoundPantheon(p, 2, f.world, f);
    game.FoundPantheon(other, initiation, f.world, f);
    check(f.events == "ACFYYHX" && state.GetPantheon() == 15 && !f.world.players.at(1).HasCreatedPantheon(),
          "already founded and already used rejected independently");
    f.record.reports.clear();
    f.events.clear();
    f.city_signals.clear();
    f.world.pantheon_player = 0;
    f.owner.id = 3;
    game.FoundPantheon(p, 2, f.world, f);
    check(f.world.players.at(3).GetFaithBalance() == -6400 && f.events == "ACFYYHX",
          "low-level founding does not recheck threshold or rotation");
}

void tobacco_faith() {
    // linux-plantation-luxury/native-1/action owner 0 streams. Supply the
    // single Tobacco yield explicitly across the observed endpoint interval.
    FaithFixture f;
    f.owner.id = 0;
    f.in.is_human = true;
    f.in.accepts_notifications = true;
    const FaithCity cities[]{{65536, 0}, {131073, unit}};
    f.in.cities = cities;
    f.owner.DoReligion(f.game, f.in, f);
    const auto& state = f.world.players.at(0);
    check(f.current == 0 && f.projected == 256 && state.GetFaithBalance() == 256 &&
          f.owner.GetFaithRateChange() == 0 && state.GetPantheon() == none, "Tobacco interval fields");
}

void holy_city_strength() {
    using namespace Simulation::Combat;
    Fixture f;
    GameCore::Player::Religion rival{4}, displaced{7}, missing{9};
    const GameCore::Player::Religion* players[]{&rival, &f.owner, &displaced, &missing};
    CityView captured{f.city, rival, {5, 2}};
    GameCore::City::Religion other{&captured};
    GameCore::City::Religion* cities[]{&f.state, &other};
    f.game.ever_alive_cities = cities;
    f.owner.Values().holy_city = f.view.location;
    displaced.Values().holy_city = captured.location;
    rival.Values().holy_city = {6, 2};
    f.state.majority = 2;
    other.majority = 1;
    ReligionStats stats{f.owner, f.game};
    check(GetNumHolySitesFollowingReligion(stats, true, players) == 1 &&
          GetNumHolySitesFollowingReligion({rival, f.game}, true, players) == 1 &&
          !GetNumHolySitesFollowingReligion({missing, f.game}, false, players),
          "track holy city coordinates per player regardless of current ownership");
    MeleeUnit actor{.owner = 5}, opponent{.owner = 4}, invalid{.owner = -1};
    actor.ChangeNumberHolyCitiesCombatModifier(-3);
    check(!GetNumberHolyCitiesCombatBonus(nullptr, f.game, players) &&
          !GetNumberHolyCitiesCombatBonus(&invalid, f.game, players) &&
          GetNumberHolyCitiesCombatBonus(&actor, f.game, players) == -3 * unit,
          "live combat query requires a unit and a founded religion");
    MeleeContext context;
    context.bonus = [&](Bonus kind, const MeleeUnit& current, const MeleeUnit&, CombatType, bool) {
        return kind == Bonus::holy_cities ? GetNumberHolyCitiesCombatBonus(&current, f.game, players) : 0;
    };
    other.majority = 2;
    check(GetNumHolySitesFollowingReligion(stats, true, players) == 2 &&
          GetAttackStrengthModifier(actor, opponent, context) == -6 * unit,
          "converted captured holy city affects the next combat immediately");
    f.game.religions = {};
    check(GetNumHolySitesFollowingReligion(stats, false, players) == 2 &&
          !GetNumHolySitesFollowingReligion(stats, true, players) &&
          !GetNumberHolyCitiesCombatBonus(&actor, f.game, players),
          "majority fallback is available for stats and disabled for combat");
}

void belief_yields() {
    Fixture f;
    auto& p = f.owner;
    GameCore::Player::Religion other{9};
    CityView other_view{f.city, other, {4, 2}};
    CityView third_view{f.city, other, {5, 2}};
    GameCore::City::Religion second{&other_view}, third{&third_view};
    GameCore::City::Religion* cities[]{&f.state, &second, &third};
    f.game.ever_alive_cities = cities;
    const Id districts[]{1, 3};
    f.view.district_counts = districts;
    third_view.district_counts = districts;
    other_view.has_wonder = third_view.has_wonder = true;
    f.state.majority = second.majority = 2;
    f.state.entries = {city_row(2, 2, 200)};
    second.entries = {city_row(2, 3, 300)};
    third.majority = 1;
    third.entries = {city_row(1, 2, 200), city_row(2, 1, 100)};
    ReligionStats stats{p, f.game};
    check(stats.GetNumCitiesFollowingReligion(true) == 2 &&
          stats.GetNumForeignCitiesFollowingReligion(true) == 1, "world and foreign majorities");
    check(stats.GetNumFollowers(true, false) == 5 && stats.GetNumFollowers(true, true) == 6 &&
          stats.GetNumForeignFollowers(true) == 4, "foreign count includes minorities");
    check(stats.GetNumDistrictsFollowingReligion(1, true) == 3 &&
          stats.GetNumDistrictsFollowingReligion(2, true) == 0 &&
          stats.GetNumCitiesFollowingReligionWithWonder(true) == 1, "only majority cities qualify");

    p.id = 8;
    check(p.GetReligionInMajorityOfCities(f.game) == 2 && stats.GetNumCitiesFollowingReligion(false) == 2 &&
          !stats.GetNumCitiesFollowingReligion(true) && !stats.GetNumForeignCitiesFollowingReligion(true) &&
          !stats.GetNumFollowers(true, true) && !stats.GetNumForeignFollowers(true) &&
          !stats.GetNumDistrictsFollowingReligion(1, true) &&
          !stats.GetNumCitiesFollowingReligionWithWonder(true), "fallback disabled for founded-only");
    CityView fourth_view{f.city, p, {6, 2}};
    GameCore::City::Religion fourth{&fourth_view};
    GameCore::City::Religion* tied[]{&f.state, &fourth};
    f.game.ever_alive_cities = tied;
    check(p.GetReligionInMajorityOfCities(f.game) == none, "exactly half of cities insufficient");
    fourth.majority = f.state.majority = 0;
    check(p.GetReligionInMajorityOfCities(f.game) == none, "zero excluded from majority");
    f.state.majority = 2;
    f.game.ever_alive_cities = cities;

    for (Id kind = 0; kind < 6; ++kind) p.AddBeliefYield(BeliefYieldType(kind), kind, 1, 1, 1);
    check(p.Values().belief_yields.size() == 6 && p.Values().belief_yields[4].district == 1, "ordered belief append");
    const Id expected[]{2, 6, 1, 4, 3, 1};
    for (Id kind = 0; kind < 6; ++kind) {
        check(p.GetYieldFromBeliefs(kind, f.game) == expected[kind] * unit, "belief dispatch table");
    }
    p.AddBeliefYield(BeliefYieldType::cities, 0, -1, 3);
    p.AddBeliefYield(BeliefYieldType::cities, 0, -1, 3);
    p.AddBeliefYield(BeliefYieldType::cities, 0, 5, 0);
    p.AddBeliefYield(BeliefYieldType::cities, 0, 5, -2);
    p.AddBeliefYield(BeliefYieldType(7), 0, 5, 1);
    check(p.GetYieldFromBeliefs(0, f.game) == 172, "divide each signed contribution before summing");
}

void faith_yield() {
    FaithFixture f;
    auto& p = f.owner;
    auto& in = f.in;
    MajorDiplomacy majors[]{{5, false, false}, {4, false, false}, {6, true, false}, {8, true, false}};
    in.alive_majors = majors;
    p.ChangeFaithPerPeacefulReligionFounder(-1);
    check(p.GetFaithFromPeacefulReligionFounders(f.game, majors) == -1, "nonpositive rate returned raw");
    p.ChangeFaithPerPeacefulReligionFounder(3);
    check(p.GetFaithFromPeacefulReligionFounders(f.game, majors) == 2, "self bypasses contact");
    majors[1].met = true;
    check(p.GetFaithFromPeacefulReligionFounders(f.game, majors) == 4, "met founder at peace");
    majors[1].at_war_with_any_major = true;
    check(p.GetFaithFromPeacefulReligionFounders(f.game, majors) == 2, "war excludes founder");

    f.state.majority = 2;
    p.AddBeliefYield(BeliefYieldType::cities, 5, 1, 2);
    p.SetFaithRateChange(-20, f);
    const FaithCity cities[]{{7, 100}, {2, 200}};
    in.cities = cities;
    in.tokens = 37;
    in.tributaries = 60;
    in.delegations = 1;
    in.embassies = 2;
    in.alliances = 15;
    in.unused_great_people_points = 1;
    in.tributaries_percent = 20 * unit;
    in.great_people_percent = -7 * unit - 128;
    const auto yield = p.CalculateFaithYield(f.game, in);
    check(yield.base == 1801 && yield.modifier_percent == 3200 &&
          p.GetFaithYield(f.game, in) == 2026, "base, combined percentage and truncation");
    in.in_anarchy = true;
    const auto zero = p.CalculateFaithYield(f.game, in);
    check(!zero.base && !zero.modifier_percent && !p.GetFaithYield(f.game, in), "anarchy suppresses all");
    FaithInputs empty{f.world};
    empty.great_people_percent = 3200;
    p.Values().belief_yields.clear();
    check(p.GetFaithYield(f.game, empty) == -22, "no cities, negative percentage product toward zero");
}

void faith_purchases() {
    FaithFixture f;
    auto& p = f.owner;
    auto& state = f.world.players.at(p.id);
    const FaithCity cities[]{{9, 0}, {3, 0}, {8, 0}};
    const FaithUnit units[]{{0, false}, {1, false}, {-1, true}};
    const bool buildings[]{false, true, true};
    f.in.cities = cities;
    f.in.units = units;
    f.in.buildings_enabled_by_religion = buildings;
    state.faith_q8 = 6399;
    p.CheckNewPurchases(1, f.in, f);
    check(f.queries.empty() && f.events.empty(), "purchase scan and signal gated together");
    f.in.accepts_notifications = true;
    p.CheckNewPurchases(1, f.in, f);
    check(f.events == "U1U2B1B2S" && f.projected == 6400 && f.current == 6399 &&
          state.GetFaithBalance() == 6399, "newly affordable definitions in order, one each");
    check(f.queries == "u19u13Uu29u23Uu28Ub19Bb13b18Bb29B" && !f.last_formation,
          "eligibility before cost, skip already affordable and expensive quotes");
    f.events.clear();
    p.CheckNewPurchases(0, f.in, f);
    p.CheckNewPurchases(-1, f.in, f);
    check(f.events == "SS", "equal and lower projected balance still dispatch");
    f.queries.clear();
    check(!p.CanAffordUnit(0, 1, 2, f.in, f) && !p.CanAffordBuilding(0, 1, f.in, f) &&
          !p.CanAffordDistrict(0, 1, f.in, f) && f.queries.empty(), "missing cities never quote");
    check(!p.CanAffordUnit(8, 1, 2, f.in, f) && f.last_formation == 2 &&
          !p.CanAffordBuilding(8, 1, f.in, f) && !p.CanAffordDistrict(8, 1, f.in, f),
          "fraction short and requested formation forwarded");
    state.faith_q8 = 6400;
    check(p.CanAffordUnit(8, 1, 1, f.in, f) && p.CanAffordBuilding(8, 1, f.in, f) &&
          p.CanAffordDistrict(8, 1, f.in, f) && f.queries == "UBDUBD", "exact cost");
    Simulation::PlotCoord plot{9, 4};
    check(!p.CanAffordPlot(8, plot) && plot == Simulation::PlotCoord{9, 4}, "plot never affordable");
    state.faith_q8 = -1;
    f.quote = 0;
    check(!p.CanAffordDistrict(8, 0, f.in, f), "negative Q8 floors below zero");
    f.in.units = {};
    f.in.buildings_enabled_by_religion = {};
    p.CheckNewPurchases(std::numeric_limits<Q8>::min(), f.in, f);
    check(f.projected == std::numeric_limits<Q8>::min(), "saturation also applies to scan");
}

void faith_notifications() {
    FaithFixture f;
    f.owner.CheckNotifications(f.game, f);
    f.game.rules.found_pantheons = false;
    f.owner.CheckNotifications(f.game, f);
    f.game.rules.found_religions = false;
    f.owner.CheckNotifications(f.game, f);
    f.game.rules.found_pantheons = true;
    f.owner.CheckNotifications(f.game, f);
    check(f.events == "PRBRBP", "independent capability gates, no prior eligibility filter");
}

void turn_spread() {
    Fixture f;
    GameCore::Player::Religion foreign{9};
    foreign.Values().spread_distance = 0;
    f.owner.Values().spread_distance = 1;
    f.city.population = 1;
    f.state.entries = {city_row(2, 1, 100)};
    f.state.majority = 2;
    CityView near_view{f.city, foreign, {4, 2}};
    CityView far_view{f.city, foreign, {5, 2}};
    GameCore::City::Religion near{&near_view}, far{&far_view};
    near.entries = far.entries = {city_row(none, 1, 100)};
    GameCore::City::Religion* all[]{&f.state, &near, &far};
    f.game.ever_alive_cities = all;
    f.game.alive_cities = {};
    auto& p = f.owner;
    p.SpreadReligionFromOneCity(2, nullptr, f.game);
    check(f.record.queries.empty(), "null source");
    f.record.reverse = -unit;
    p.SpreadReligionFromOneCity(2, &f.state, f.game);
    check(!near.turns && !far.turns && near.entries.size() == 1 && f.record.queries == "OBOB",
          "skip self, zero and negative net pressure");
    f.record.reverse = 0;
    p.SpreadReligionFromOneCity(2, &f.state, f.game);
    check(near.majority == 2 && near.entries.back().m_xPressure.raw == unit &&
          near.turns == -1 && !far.turns && f.record.responsible == none &&
          f.record.turns_on_report == 0, "positive pressure applied before explicit invalidation");
    near.turns = 0;
    p.SpreadReligionFromOneCity(2, &f.state, f.game);
    check(near.entries.back().m_xPressure.raw == 2 * unit && near.turns == -1,
          "target stays dirty when no followers change");
    near.entries = {city_row(none, 1, 100)};
    near.majority = none;
    f.record.queries.clear();
    foreign.SpreadMyReligion(f.game);
    check(f.record.queries.empty(), "unfounded player does no work");
    p.SpreadMyReligion(f.game);
    check(far.majority == 2 && near.entries.back().m_xPressure.raw == 2 * unit &&
          f.state.entries[0].m_xPressure.raw == 100 + unit && far.turns == -1,
          "newly converted foreign cities spread immediately using founder range");
    f.game.alive_cities = std::span(all).first(2);
    f.game.UpdateNextReligionForCities();
    check(!f.state.turns && !near.turns && far.turns == -1, "refresh only living cities");
    near.majority = 0;
    p.id = 6;
    p.SpreadMyReligion(f.game);
    check(far.entries.back().m_eReligion == GameCore::ReligionTypes(0), "created type zero still spreads");
}

void religious_ai() {
    using namespace GameCore;
    using Priority = AI::Control::ControlPriority;
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto& game = context.game;
    AI::Control::Manager control;
    AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    Fixture f;
    Simulation::World::Religion world;
    active.components.religion_index = active.components.GetComponentCount();
    auto religion = GameCore::Game::Religion::CreateComponent(f.map, f.record, world);
    religion->religions = religions;
    religion->alive_cities = religion->ever_alive_cities = f.cities;
    active.components.AddComponent(std::move(religion), "GameReligion");
    for (int id : {63, 4, 1, 62}) {
        auto& player = game.players[id];
        player.id = id;
        player.game = &game;
        player.ever_alive = true;
        context.processor.players[id].valid = true;
        auto& slot = context.config.slots[id];
        slot.SetAsAI();
        slot.level = id == 63 ? Simulation::Initialization::barbarian :
                     id == 62 ? Simulation::Initialization::free_cities :
                     id == 4 ? minor_level : Simulation::Initialization::major;
    }
    game.lists.majors = {1};
    game.lists.minors = {4};
    game.lists.free = {62};
    game.lists.barbarians = {63};
    auto& minor = game.players[4];
    minor.ai_control = &control;
    control.owner = &minor;
    control.players = game.player_view.storage;
    auto& manager = active.game.GetGlobalAi().GetReligiousManager();
    const auto before = game.gameplay;
    const auto sync = active.game.gameplay;
    global.InitializeAiSystems();
    auto& ai = minor.GetReligiousAI();
    const auto& readonly = std::as_const(minor);
    check(ai.GetOwner() == PlayerTypes{4} && &readonly.GetReligiousAI() == &ai &&
          &std::as_const(manager).GetReligiousAi(PlayerTypes{4}) == &ai &&
          manager.GetReligiousAi(PlayerTypes{-1}).GetOwner() == PlayerTypes{1} &&
          std::as_const(manager).GetReligiousAi(PlayerTypes{60}).GetOwner() == PlayerTypes{1} &&
          game.players[62].GetReligiousAI().GetOwner() == PlayerTypes{62} &&
          game.players[63].GetReligiousAI().GetOwner() == PlayerTypes{63},
          "all owner groups, both player overloads and the native first-entry fallback");
    check(ai.GetAutoArchive().GetID() == Player::ComponentID{GameCore::PlayerTypes(4), 0, Player::ComponentID::AI_RELIGION}.GetBits() &&
          !ai.IsReligionComplete() && ai.GetFavoredReligion() == ReligionTypes{-1} &&
          minor.GetSignals().do_turn.size() == 1 && control.update.size() == 1,
          "participant archive and single player and control subscriptions");
    auto& signals = minor.GetSignals();
    auto& founded = Game::Religion::Edit(active.components)->religion_founded;
    check(ai.GetAutoArchive().debug_full_payload_delta_union &&
          signals.start_new_turn.GetSubscriptionCount() == 2 && signals.start_new_turn.Dispatch(Priority{0}) &&
          signals.received_new_contract.GetSubscriptionCount() == 1 && signals.needs_unit_efficiency.GetSubscriptionCount() == 1 &&
          !signals.needs_unit_efficiency.Dispatch(UnitTypes{-1}), "NPC reset and efficiency subscriptions");
    founded.Emit(1, 7);
    check(ai.GetFavoredReligion() == ReligionTypes{-1}, "another founder leaves the favored religion intact");
    founded.Emit(4, 8);
    check(ai.GetFavoredReligion() == ReligionTypes{8}, "founding signal updates the owner's favored religion");
    {
        AI::Religious loaded;
        loaded.Initialize(&game.players[1]);
        const auto id = loaded.GetAutoArchive().GetID();
        loaded.PostAutoArchiveCreate(&minor);
        check(loaded.player() == &minor && loaded.GetAutoArchive().GetID() == id, "archive binds before owner replacement");
    }
    std::unique_ptr<Platform::Job> job = std::make_unique<AI::BeliefAnalysisJob>();
    auto& analyzer = static_cast<AI::BeliefAnalysisJob&>(*job);
    analyzer.Initialize(ai.beliefAnalyzers());
    analyzer.ResetTurn();
    job.reset();
    manager.OnPlayerIntroduced(PlayerTypes{-1});
    manager.OnPlayerIntroduced(PlayerTypes{4});
    check(&ai == &minor.GetReligiousAI() && control.update.size() == 1, "duplicate introduction keeps the original object");
    control.InitializePostLoad();
    control.InitializePostLoad();
    check(control.listeners.size() == 2 && control.update.size() == 1 && control.finish.empty(),
          "one cached religious activation and poll plus the espionage activation");
    ai.SetFavoredReligion(ReligionTypes{9});
    ai.yieldPriorityBoosts()[5].raw = 35;
    ai.yieldPriorityBoosts()[1].raw = -24;
    ai.DoTurnActivate(Priority{1}, true);
    control.DoTurnActivate(false, game.gameplay);
    check(!ai.IsReligionComplete() && ai.GetFavoredReligion() == ReligionTypes{9} &&
          ai.DoTurn(Priority{1}) && ai.YieldBonus(YieldTypes{5}).raw == 35,
          "priority mismatch and resumed activation leave state intact");
    control.DoTurnActivate(true, game.gameplay);
    check(ai.IsReligionComplete() && ai.GetFavoredReligion() == ReligionTypes{1} &&
          ai.YieldBonus(YieldTypes{5}).raw == 35, "first activation sees an empty belief list and the registered founder");
    control.DoTurn(true, game.gameplay);
    check(control.IsDoneTurn() && !ai.YieldBonus(YieldTypes{5}).raw && ai.YieldBonus(YieldTypes{1}).raw == -24,
          "control poll clears only faith on the minor path");
    auto& tribe = game.players[63].GetReligiousAI();
    tribe.yieldPriorityBoosts()[5].raw = -100;
    check(tribe.DoTurn(Priority{2}) && !tribe.YieldBonus(YieldTypes{5}).raw, "barbarian ends before major orders");
    auto poll = control.update.front();
    manager.Destroy();
    check(!signals.received_new_contract.GetSubscriptionCount() && !signals.needs_unit_efficiency.GetSubscriptionCount() && founded.Empty(),
          "religious teardown disconnects contracts, hero requests and founding");
    check(manager.empty() && control.update.empty() && minor.GetSignals().do_turn.empty() && poll(2) &&
          !minor.GetSignals().turn_activate.Empty() && minor.GetSignals().start_new_turn.GetSubscriptionCount() == 1,
          "religious teardown revokes its cached slots while leaving espionage connected");
    control.BeginTurn();
    check(control.HasOutOfTurnProcessing(), "espionage start callback reports work after religious teardown");
    global.GetEspionageManager().Destroy();
    check(minor.GetSignals().turn_activate.Empty() && !minor.GetSignals().start_new_turn.GetSubscriptionCount(),
          "espionage teardown releases the remaining player slots");
    auto& rows = const_cast<Definition::BeliefCollection&>(context.context.m_pkDefinitions->GetBeliefDefinitions());
    Definition::BeliefClass type;
    type.SetCollectionIndex(3);
    auto row = std::make_unique<Definition::Belief>();
    row->SetCollectionIndex(0);
    row->SetBeliefClassTypeReference(&type);
    rows.push_back(std::move(row));
    AI::BeliefAnalysis analysis;
    analysis.Initialize(BeliefTypes{0}, &minor);
    AI::BeliefAnalysis moved(std::move(analysis));
    check(moved.GetBelief() == BeliefTypes{0} && moved.GetBeliefClass() == BeliefClassTypes{3} &&
          moved.GetBonus().raw == -256 && !moved.IsTaken() && analysis.GetBelief() == BeliefTypes{-1},
          "belief owner initialization and move retain class, default bonus and availability");
    moved.setTaken(true);
    moved.setBonus(FixedPoint::FromRaw(1025));
    AI::BeliefAnalysis copied;
    check(&(copied = moved) == &copied, "belief assignment returns the destination");
    moved.setBonus(FixedPoint{0});
    moved.setTaken(false);
    const auto& same = copied;
    copied = same;
    std::stringstream bytes;
    AI::ValueManager values;
    Serialization::OStream output{bytes, values, {}};
    output << copied;
    int version, playerId;
    Simulation::MessageStream::Read(bytes, version);
    Simulation::MessageStream::Read(bytes, playerId);
    check(version == 1 && playerId == 4 && copied.GetBelief() == BeliefTypes{0} &&
          copied.GetBeliefClass() == BeliefClassTypes{3} && copied.GetBonus().raw == 1025 && copied.IsTaken(),
          "assigned belief retains the borrowed player and independent availability and exact bonus");
    const auto cursor = bytes.tellg();
    check(Serialization::ReadIndexHashArrayVersioned(bytes, &copied, rows, 0, 1, AI::BeliefAnalysis{},
              [](std::istream&, AI::BeliefAnalysis&) { throw std::runtime_error("unexpected belief read"); }) &&
          bytes.tellg() == cursor && copied.GetBelief() == BeliefTypes{-1} &&
          copied.GetBeliefClass() == BeliefClassTypes{-1} && !copied.IsTaken() && copied.GetBonus().raw == -256,
          "version fallback assigns the empty analysis without consuming an element");
    global.OnPlayerIntroduced(&minor, PlayerIntroductionTypes{0});
    control.InitializePostLoad();
    control.DoTurnActivate(true, game.gameplay);
    check(!minor.GetReligiousAI().IsReligionComplete() && poll(2) && control.update.size() == 1,
          "available belief keeps the reintroduced owner incomplete");
    manager.Destroy();
    check(game.gameplay.GetSeed() == before.GetSeed() && game.gameplay.GetCallCount() == before.GetCallCount() &&
          active.game.gameplay.GetSeed() == sync.GetSeed() && active.game.gameplay.GetCallCount() == sync.GetCallCount(),
          "owner registration, activation and polling consume no gameplay RNG");
}

void religion_activation() {
    FaithFixture f;
    Simulation::Test::DefinitionContext context;
    GameCore::AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    auto& player = context.game.players[1];
    player.id = 1;
    player.game = &context.game;
    context.processor.players[1].valid = true;
    context.game.lists.majors = {1};
    global.InitializeAiSystems();
    f.owner.parent = &player;
    auto& p = f.owner;
    p.id = 1;
    auto& state = f.world.players.at(p.id);
    state.faith_q8 = 6399;
    const Id order[]{0, 1};
    f.world.DoTurn(order);
    check(f.world.pantheon_player == 1, "world selected highest faith");
    const FaithCity cities[]{{8, 1}};
    const FaithUnit units[]{{1, false}};
    f.in.cities = cities;
    f.in.units = units;
    f.in.accepts_notifications = true;
    f.state.SetNextReligionDirty();
    p.DoReligion(f.game, f.in, f);
    check(f.events == "U0SCFPRB" && state.GetFaithBalance() == 6400 &&
          player.GetReligiousAI().pantheonPending() && !state.HasCreatedPantheon() && !f.state.turns,
          "preview, write, pending choice, unconditional forecast and notifications");
    f.events.clear();
    global.GetReligiousManager().Destroy();
    global.InitializeAiSystems();
    f.in.is_human = true;
    f.alter_on_signal = true;
    p.DoReligion(f.game, f.in, f);
    check(!player.GetReligiousAI().pantheonPending() && state.GetFaithBalance() == 6406 &&
          f.projected == 6401 && f.events == "SCFPRB",
          "single yield evaluation, live balance after callback, no human AI");
    f.world.DoTurn(order);
    check(f.world.pantheon_player == 0, "world reuses same balance and previous selection");
    f.in.is_human = false;
    f.in.accepts_notifications = false;
    f.in.in_anarchy = true;
    f.events.clear();
    p.DoReligion(f.game, f.in, f);
    check(!player.GetReligiousAI().pantheonPending() && f.events == "PRB", "no rotation eligibility, still checks choices");

    f.world.pantheon_player = p.id;
    state.pantheon = 15;
    p.DoReligion(f.game, f.in, f);
    check(!player.GetReligiousAI().pantheonPending(), "existing pantheon prevents AI request");

    p.id = 5;
    f.state.majority = 2;
    f.state.entries = {city_row(2, 3, 300)};
    CityView other_view{f.city, p, {4, 2}};
    GameCore::City::Religion other{&other_view};
    other.entries = {city_row(none, 3, 3000)};
    GameCore::City::Religion* both[]{&f.state, &other};
    f.game.ever_alive_cities = f.game.alive_cities = both;
    p.DoReligion(f.game, f.in, f);
    check(other.entries.back().m_xPressure.raw == unit && other.next == 2 && other.turns == 11,
          "founder spread precedes refresh even in anarchy");
}

void construction() {
    const GameCore::Player::BeliefYield belief;
    check(belief.m_eBeliefYield == GameCore::BeliefYieldTypes(-1) && belief.m_eYield == GameCore::YieldTypes(-1) &&
          belief.m_iAmount == 0 && belief.m_iPerXItems == 1 && belief.m_eDistrict == GameCore::DistrictTypes(-1),
          "belief default divisor and absent keys");
    const GameCore::Player::ReligionBuildingYieldModifier building;
    check(building.m_eYield == GameCore::YieldTypes(-1) && building.m_iMultiplier == 0 && building.m_bFounderOnly,
          "building yield modifier starts founder-only");
    auto empty = GameCore::Game::ReligionData::Default();
    check(empty.type == none && empty.founder == none && empty.founded_turn == none &&
          empty.holy_city == Simulation::PlotCoord::Default() && empty.custom_name.IsEmpty() &&
          empty.beliefs.empty() && empty.enabled_buildings.empty() && empty.enabled_units.empty() &&
          !empty.awards_envoy && !empty.auto_spreads && !empty.condemn_prohibited &&
          !empty.anyone_condemns_favor && !empty.envoy_pressure, "empty religion record");
    auto row = GameCore::Game::ReligionData::Founded(2, 4, true, 17);
    check(row.type == 2 && row.founder == 4 && row.founded_turn == 17 &&
          row.holy_city == Simulation::PlotCoord::Default() && !row.awards_envoy, "founding uses current turn");
    row.custom_name = "One";
    row.holy_city = {2, 3};
    row.beliefs = {GameCore::BeliefTypes{8}, GameCore::BeliefTypes{7}};
    row.enabled_buildings = {GameCore::BuildingTypes{2}};
    row.enabled_units = {GameCore::UnitTypes{9}, GameCore::UnitTypes{9}};
    row.awards_envoy = row.condemn_prohibited = row.auto_spreads = true;
    row.envoy_pressure = -2;
    row.anyone_condemns_favor = 5;
    auto copy = GameCore::Game::ReligionData::Copy(row);
    row = {};
    const auto intact = [](const GameCore::Game::ReligionData& r) {
        return r.type == 2 && r.founder == 4 && r.founded_turn == 17 &&
               r.holy_city == Simulation::PlotCoord{2, 3} && r.custom_name == "One" &&
               r.beliefs == GameCore::Game::BeliefList{GameCore::BeliefTypes{8}, GameCore::BeliefTypes{7}} && r.enabled_buildings == GameCore::Game::ReligiousBuildingList{GameCore::BuildingTypes{2}} &&
               r.enabled_units == GameCore::Game::ReligiousUnitList{GameCore::UnitTypes{9}, GameCore::UnitTypes{9}} && r.awards_envoy && r.condemn_prohibited &&
               r.auto_spreads && r.envoy_pressure == -2 && r.anyone_condemns_favor == 5;
    };
    check(intact(copy), "independent religion copy");
    empty.custom_name = "Old";
    check(&(empty = copy) == &empty && intact(empty) &&
          empty.custom_name.c_str() != copy.custom_name.c_str() && empty.beliefs.data() != copy.beliefs.data() &&
          empty.enabled_buildings.data() != copy.enabled_buildings.data() && empty.enabled_units.data() != copy.enabled_units.data(),
          "copy assignment duplicates every owned buffer");
    row.custom_name = "Replaced";
    const auto* units = empty.enabled_units.data();
    check(&(row = std::move(empty)) == &row && intact(row) && row.enabled_units.data() == units &&
          empty.custom_name == "Replaced" && empty.type == 2, "move assignment transfers lists and exchanges names");
    row = {};
    check(row.custom_name.IsEmpty() && row.beliefs.empty(), "reset releases prior values");
    auto moved = GameCore::Game::ReligionData::Move(std::move(copy));
    check(intact(moved) && copy.type == 2 && copy.founded_turn == 17, "move retains source scalars");

    Simulation::Test::ConstructionFixture f;
    f.faith.pantheon_player = 4;
    auto instance = GameCore::Game::Religion::CreateComponent(f.map, f, f.faith);
    auto& game = *instance;
    check(game.GetMinimumFaithNextPantheon() == INT32_MAX && game.GetReligions().empty() &&
          game.archive_id == 0x9ffff && f.faith.pantheon_player == none, "before religion initialization");
    game.Initialize(f.faith);
    check(game.GetMinimumFaithNextPantheon() == 25, "initialization applies pantheon rules");
    Simulation::Components::Context context;
    Simulation::Components::Game registry(context, {});
    check(!GameCore::Game::Religion::Get(registry), "missing religion component");
    registry.AddComponent(std::make_unique<Simulation::Test::GameComponent>(), "Other");
    registry.AddComponent(std::move(instance), "GameReligion");
    registry.religion_index = 1;
    check(GameCore::Game::Religion::Get(registry) == &game, "registered religion component");

    f.game.players[1].id = 1;
    f.game.players[1].game = &f.game;
    f.game.grants = &f.grants;
    f.faith.players[1] = {7, 982};
    f.processor.players[0].valid = f.processor.players[1].valid = true;
    auto owner = GameCore::Player::Religion::Construct(&f.game.players[1]);
    check(&owner.GetPlayer() == &f.game.players[1] && owner.id == 1 && owner.archive_id == UINT32_MAX &&
          !owner.m_kGreatPersonActivatedHandle.get() &&
          owner.Values().strength_by_religion.empty() &&
          owner.Values().belief_yields.empty() &&
          owner.Values().worship_modifiers.empty() &&
          !owner.Values().spread_distance &&
          !owner.Values().spread_tech &&
          !owner.Values().great_person_founder && !owner.Values().start_inquisition_charges &&
          !f.faith.players[1].pantheon && !f.faith.players[1].faith_q8,
          "construction zeroes archive fields before registration, subscription and reset");
    check(GameCore::Player::Religion::Construct(nullptr).id == none, "unbound religion player");
    CityView view{f.city.city, owner, {1, 2}};
    auto city = GameCore::City::Religion::Default();
    check(!city.parent && city.entries.empty() && city.majority == none && city.next == none &&
          city.GetLastRealReligion() == none && !city.turns && !city.pressure_modifier &&
          !city.ignore_combat && !city.ignore_pressure && !city.extra_promotions &&
          !city.religious_combat_bonus && !city.extra_religious_heal, "empty city religion");
    city.Initialize(view);
    check(&city.EditPlayer(f.game) == &f.game.players[1], "city resolves owner through manager");
    owner.id = 0;
    check(&city.EditPlayer(f.game) == &f.game.players[0], "city uses current owner");
    for (int i = 0; i < 9; ++i) city.entries.push_back(city_row(2, 3, 17, 6, true));
    city.SetMajorityReligion(2);
    city.SetMajorityReligion(none);
    city.turns = 7;
    city.ignore_combat = true;
    city.extra_promotions = 2;
    auto snapshot = GameCore::City::Religion::Copy(city);
    {
        GameCore::City::Religion assigned;
        assigned.entries.push_back(city_row(3));
        check(&(assigned = city) == &assigned && assigned.entries == city.entries &&
              assigned.entries.data() != city.entries.data() && assigned.parent == city.parent &&
              assigned.majority == none && assigned.previous_majority == 2 && assigned.turns == 7 &&
              assigned.ignore_combat && assigned.extra_promotions == 2, "assign city and replace inline rows");
        auto* saved = assigned.entries.data();
        auto& same = assigned;
        assigned = same;
        check(assigned.entries.data() == saved && assigned.entries == snapshot.entries, "self-assignment");
        assigned.entries[0].m_xRemainder = 0;
        check(city.entries[0].m_xRemainder.raw == 6, "independent allocation state");
    }
    city.entries.clear();
    check(snapshot.parent == &view && snapshot.entries.size() == 9 && snapshot.entries.back().m_bInitiationBonusPaid &&
          snapshot.GetLastRealReligion() == 2 && snapshot.majority == none && snapshot.turns == 7 &&
          snapshot.ignore_combat && snapshot.extra_promotions == 2, "city copy retains history and independent rows");
}

void game_lifecycle() {
    FaithFixture f;
    auto& game = f.game;
    f.world.players[5] = {2, 1234};
    f.world.pantheon_player = 4;
    game.rules.speed_percent = 67;
    game.Initialize(f.world);
    check(game.world == &f.world && game.GetReligions().empty() &&
          game.GetMinimumFaithNextPantheon() == 16 && f.world.pantheon_player == none &&
          f.world.players[5].GetPantheon() == 2 && f.world.players[5].GetFaithBalance() == 1234,
          "game initialization drops borrowed records and scales minimum without a player reset");

    game.religions.Edit().push_back(religions[0]);
    game.rules.speed_percent = 150;
    game.rules.pantheon_min_faith = 31;
    f.world.pantheon_player = 5;
    game.Reset();
    check(game.GetReligions().empty() && game.GetMinimumFaithNextPantheon() == 46 &&
          f.world.pantheon_player == none && game.alive_cities.front() == &f.state,
          "reset clears owned religions and reads current parameters");

    f.world.pantheon_player = 6;
    game.religions = religions;
    game.Uninitialize();
    check(game.GetReligions().empty() && game.GetMinimumFaithNextPantheon() == INT32_MAX &&
          game.world == &f.world && f.world.pantheon_player == none &&
          f.world.players[5].GetFaithBalance() == 1234 && f.events.empty() && f.record.events.empty(),
          "shutdown retains binding and disables the threshold without callbacks");
}

void lookup_and_state() {
    Fixture f;
    auto& s = f.state;
    check(f.game.GetReligion(1) == religions && !f.game.GetReligion(none), "religion by type");
    check(f.game.GetReligionCreatedByPlayer(5) == religions + 1 &&
          !f.game.GetReligionCreatedByPlayer(3), "religion by founder");
    check(f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == 2,
          "founder");
    f.owner.id = 6;
    check(!f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == 0,
          "type zero has a record but does not qualify");
    f.owner.id = 7;
    check(!f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == none,
          "no record");

    check(&s.GetCity() == &f.view && &s.GetPlayer() == &f.owner, "live city and owner");
    s.entries = {city_row(1, 3, 99)};
    s.SetMajorityReligion(1);
    s.SetMajorityReligion(none);
    check(s.GetMajorityReligion() == none && s.previous_majority == 1, "save previous majority");
    s.SetMajorityReligion(2);
    check(s.GetMajorityReligion() == 2 && s.previous_majority == 1, "retain previous nonempty");
    s.SetMajorityReligion(2);
    check(s.previous_majority == 2, "same value still updates previous majority");
    GameCore::Player::Religion other{1};
    const CityView replacement{f.city, other, {0, 0}};
    s.Initialize(replacement);
    check(s.entries.empty() && &s.GetCity() == &replacement && &s.GetPlayer() == &other &&
          s.majority == 2, "rebind owner and clear rows on init");
    s.entries = {city_row(1, 2, 4), city_row(1, 7, 9)};
    check(s.GetNumFollowers(1) == 2 && !s.GetNumFollowers(3), "first match");
    s.SetInitiated(1, true);
    s.SetInitiated(4, true);
    check(s.HasBeenInitiated(1) && !s.HasBeenInitiated(4) && !s.entries[1].m_bInitiationBonusPaid &&
          s.entries.size() == 2, "initiation first match and absent");
    s.SetInitiated(1, false);
    check(!s.HasBeenInitiated(1), "clear initiation");
    check(GameCore::City::Religion::MatchesInitiationQuery(1, s.entries[0]) &&
          !GameCore::City::Religion::MatchesInitiationQuery(4, s.entries[0]) &&
          GameCore::City::Religion::MatchesInitiationUpdate(1, s.entries[1]) &&
          !GameCore::City::Religion::MatchesInitiationUpdate(none, s.entries[1]),
          "both initiation predicates compare only religion type");
    s.ChangeNumExtraPromotions(INT32_MAX);
    s.ChangeNumExtraPromotions(1);
    s.Uninitialize();
    check(s.GetNumExtraPromotions() == INT32_MIN && &s.GetCity() == &replacement &&
          s.entries.size() == 2 && s.majority == 2, "promotion wrap and empty city teardown");
}

void granary_and_population() {
    Fixture f;
    auto& s = f.state;
    // Archived Granary game, player 0 city, from before-player-0-0.bin.
    f.owner.id = 0;
    f.game.religions = {};
    f.city.population = 1;
    s.entries = {city_row(none, 1, 12800, 0, true)};
    s.DoPopulationChange(0, f.game);
    check(f.record.events.empty() && !s.turns && s.entries[0].m_xPressure.raw == 12800, "no delta");
    f.city.population = 2;
    s.DoPopulationChange(1, f.game);
    check(s.entries == List{city_row(none, 2, 25600, 0, true)} && s.majority == none &&
          s.previous_majority == none && s.next == none && s.turns == -1, "Granary round one");
    check(f.record.events == "CRPF" && f.record.before && f.record.responsible == none &&
          f.record.turns_on_report == -1, "count change without conversion");
    s.RecomputeNextReligion(f.game);
    check(s.next == none && s.turns == 0 && s.entries[0].m_xPressure.raw == 25600, "Granary round two");

    s.majority = 2;
    s.entries = {city_row(2, 2, 25600)};
    f.city.population = 4;
    s.DoPopulationChange(2, f.game);
    check(s.entries == List{city_row(2, 4, 51200, 0, true)}, "growth adds to existing majority");
    f.city.population = 1;
    s.DoPopulationChange(-3, f.game);
    check(s.entries == List{city_row(2, 1, 51200, 0, true)}, "loss preserves pressure");
}

void allocation() {
    Fixture f;
    auto& s = f.state;
    f.city.population = 5;
    List list{city_row(1, 0, 512), city_row(2, 0, 512), city_row(3, 0, 512)};
    s.RecomputeFollowersForList(list);
    check(list == List{city_row(1, 1, 512, 205), city_row(2, 2, 512), city_row(3, 2, 512)},
          "307 Q8 quota, later remainders win ties and reset");
    s.entries = list;
    s.RecomputeFollowers(none, none, f.game);
    check(s.entries == list && s.majority == none && f.record.events.empty(), "no majority change");
    f.city.population = 3;
    list = {city_row(1, 0, 5)};
    s.RecomputeFollowersForList(list);
    check(list[0].m_iFollowers == 5, "truncated quota can overallocate");
    list = {city_row(1, 1, -1), city_row(2, 1, 1)};
    const auto copy = list;
    s.RecomputeFollowersForList(list);
    check(list == copy, "nonpositive preview preserves rows");
    s.entries = copy;
    s.RecomputeFollowers(1, none, f.game);
    check(s.entries == List{city_row(none, 3, 12800, 2, true)}, "live fallback is one pressure allotment");
    f.city.population = 0;
    s.entries = {city_row(1, 7, 200)};
    s.RecomputeFollowers(1, none, f.game);
    s.RecomputeFollowersForList(s.entries);
    check(s.entries == List{city_row(1, 7, 200)}, "empty population stops both paths");
    f.city.population = 201;
    try {
        s.RecomputeFollowersForList(s.entries);
        check(false, "zero quota must fail");
    } catch (const std::domain_error&) {}
}

void majority_and_conquest() {
    Fixture f;
    auto& s = f.state;
    check(s.ComputeReligiousMajority(f.game) == none, "empty");
    s.entries = {city_row(1, 2, 900), city_row(2, 2, 900)};
    check(s.ComputeReligiousMajority(f.game) == 2, "equal half and pressure chooses last");
    List list{city_row(1, 1, 900), city_row(2, 3, 800)};
    check(s.ComputeReligiousMajority(f.game, &list) == none, "both comparisons required");
    list[1].m_xPressure.SetRaw(901);
    check(s.ComputeReligiousMajority(f.game, &list) == 2, "explicit list");
    f.owner.suzerain = 4;
    s.OnPlayerGaveInfluenceToken(f.game);
    check(s.CanConvert(f.game) && s.majority == none, "no adoption effect");
    f.owner.Values().adopts_ally_religions = true;
    s.OnPlayerGaveInfluenceToken(f.game);
    check(!s.CanConvert(f.game) && s.majority == none, "major skips token recompute");
    f.owner.is_major = false;
    s.entries = {city_row(2, 3, 300)};
    s.OnPlayerGaveInfluenceToken(f.game);
    check(s.majority == 1 && !s.HasBeenInitiated(1) && !s.GetNumFollowers(1),
          "suzerain override without a row");
    f.owner.suzerain = 6;
    check(s.CanConvert(f.game) && s.ComputeReligiousMajority(f.game) == 2, "type zero cannot force");
    f.owner.suzerain = none;
    check(s.CanConvert(f.game), "no suzerain");

    GameCore::Player::Religion new_owner{8};
    Simulation::City conquered{2, 0};
    CityView replacement{conquered, new_owner, {3, 2}};
    s.DoConquest(1, 8, replacement, f.game);
    check(s.parent == &replacement && s.majority == 2 && s.previous_majority == 1 &&
          s.GetNumFollowers(2) == 2 && f.record.owner == 8 && f.record.previous == 1,
          "conquest rebinds before recomputation");
}

void change_effects() {
    Fixture f;
    auto& s = f.state;
    f.owner.id = 8;
    f.owner.level = minor_level;
    f.owner.is_major = false;
    s.entries = {city_row(none, 3, 300)};
    s.AddReligiousPressure(1, 600, 4, f.game);
    check(f.record.events == "ECRPF" && f.record.previous == none && f.record.current == 1 &&
          f.record.sender == 4 && f.record.recipient == 8 && !f.record.before && f.record.after &&
          f.record.responsible == 4 && s.GetNumFollowers(1) == 2, "first conversion envoy order");
    f.record.events.clear();
    s.RecomputeFollowers(1, 4, f.game);
    check(f.record.events.empty() && s.previous_majority == 1, "unchanged count suppresses effects");
    f.city.population = 6;
    s.RecomputeFollowers(1, 4, f.game);
    check(f.record.events == "CRPF" && f.record.before, "already initiated");
    f.owner.id = 5;
    f.owner.level = 0;
    for (auto actor : {none, 5, 4}) {
        f.record.events.clear();
        s.entries[1].m_iFollowers = 0;
        s.RecomputeFollowers(1, actor, f.game);
        check(f.record.events == (actor == 4 ? "CRPDF" : "CRPF"), "foreign conversion condition");
    }
    f.record.events.clear();
    s.AddReligiousPressure(2, 10000, 4, f.game);
    check(s.majority == 2 && f.record.events == "CRPF", "own founded religion excludes diplomacy");
}

void change_pressure() {
    Fixture f;
    auto& s = f.state;
    List rows{city_row(none, 1, 300), city_row(1, 1, 501, 33, true), city_row(2, 1, 501)};
    s.AddReligiousPressureToList(1, -30, rows);
    s.AddReligiousPressureToList(3, 0, rows);
    check(rows[1] == city_row(1, 1, 471, 33, true) && rows.back() == city_row(3),
          "preserve fields and append zero");
    s.RemoveOtherReligionsFromList(1, 50, rows);
    check(rows == List{city_row(none, 1, 300), city_row(1, 1, 471, 33, true), city_row(2, 1, 250), city_row(3)},
          "scale other rows with truncation");
    s.entries = rows;
    Id projected = none;
    std::int32_t followers = -1;
    s.SimulateSpreadReligion(3, 100, 600, projected, followers, f.game);
    check(projected == 3 && followers == 2 && rows == s.entries &&
          s.majority == none && f.record.events.empty(), "copy before preview");
    s.SimulateSpreadReligion(3, 100, 1, projected, followers, f.game);
    check(projected == none && followers == 0, "return target count separately");
    s.RemoveOtherReligions(1, 100);
    check(s.entries == List{city_row(none, 1, 300), city_row(1, 1, 471, 33, true)} && f.record.events.empty(),
          "removal preserves unaffiliated and delays recompute");
    s.entries.push_back(city_row(3));
    s.RemovePressureOneReligion(1, 171, 4, f.game);
    check(s.entries == List{city_row(none, 1, 300, 100), city_row(1, 2, 300, 0, true)} && s.majority == 1 &&
          f.record.responsible == 4, "positive rows only and recompute");
    s.RemovePressureOneReligion(1, 300, 4, f.game);
    check(s.entries.size() == 1 && s.entries.front().m_iFollowers == 3 && s.majority == none,
          "exact removal");

    s.entries = {city_row(1, 2, 600), city_row(2, 1, 300)};
    check(s.PressureNeededForMajority(2) == 1156, "odd population rounds up");
    f.city.population = 4;
    check(s.PressureNeededForMajority(1) == 556, "even population");
    f.city.population = 0;
    check(!s.PressureNeededForMajority(1), "empty population");
    f.city.population = 3;
    s.entries = {city_row(none, 2, 300), city_row(1, 1, 600)};
    f.game.rules.holy_city_per_pop = 0;
    s.DoReligionFounded(2, f.game);
    check(s.entries.size() == 2 && s.entries[1].m_xPressure.raw == 656 && s.majority == 2,
          "founding removes competitors before required pressure");
    f.game.rules.holy_city_per_pop = 200;
    s.DoReligionFounded(1, f.game);
    check(s.entries.size() == 2 && s.entries[1].m_xPressure.raw == 600 * unit, "holy city amount wins");
}

void spread_across_inline_limit() {
    Fixture f;
    auto& city = f.state;
    f.city.population = 8;
    for (Id i = 1; i <= 7; ++i) city.entries.push_back(city_row(i, 1, unit, i, true));
    const auto before = city.entries;
    Id majority = 0, followers = -1;
    city.SimulateSpreadReligion(8, 0, unit, majority, followers, f.game);
    check(majority == none && followers == 1 && city.entries == before &&
          city.entries.capacity() == 7 && f.record.events.empty(), "preview grows its own list only");
    city.AddReligiousPressure(8, unit, none, f.game);
    check(city.entries.capacity() == 14 && city.entries.back() == city_row(8, 1, unit) &&
          city.entries[6] == city_row(7, 1, unit, 0, true) && f.record.events.empty(),
          "live eighth row preserves prior initiation and resets remainders");

    f.city.population = 0;
    city.entries.push_back(city_row(8, 3, 2 * unit, 99, true));
    city.RemovePressureOneReligion(8, unit, none, f.game);
    check(city.entries.size() == 8 && city.entries.back() == city_row(8, 3, unit, 99, true),
          "filter all matches in order before zero-population early return");
    city.SetAllCityToReligion(2, f.game);
    check(city.entries == List{city_row(2)} && f.record.events.empty(),
          "replace stale initiation before zero-population recompute");
}

void force_followers() {
    Fixture f;
    auto& s = f.state;
    f.city.population = 4;
    s.entries = {city_row(1, 1, 50 * unit), city_row(2, 3, 150 * unit)};
    s.majority = 2;
    s.AddOneFollower(1, f.game);
    check(s.entries[0].m_xPressure.raw == 100 * unit && s.entries[1].m_xPressure.raw == 150 * unit - 1023,
          "subtract product of separate Q8 quotients");
    s.AddOneFollower(3, f.game);
    check(s.entries.size() == 2 && s.entries[0].m_xPressure.raw < 100 * unit, "no missing target insertion");
    s.SetAllCityToReligion(1, f.game);
    check(s.entries == List{city_row(1, 4, 200 * unit, 0, true)} && s.majority == 1,
          "single replacement row");
    s.AddOneFollower(1, f.game);
    check(s.entries[0].m_xPressure.raw == 200 * unit, "no other pressure");
    s.entries = {city_row(1, 1, -100), city_row(2, 3, 100)};
    s.majority = 2;
    s.AddOneFollower(1, f.game);
    check(s.entries[1].m_xPressure.raw == 12900, "zero total gives pressure to previous majority");
}

void outgoing_pressure() {
    Fixture f;
    auto& s = f.state;
    auto& owner = f.owner;
    auto& rules = f.game.rules;
    check(!s.GetPressureFromCity(f.game), "no majority");
    s.majority = 3;
    check(!s.GetPressureFromCity(f.game), "missing religion record");
    s.majority = 1;
    check(s.GetPressureFromCity(f.game) == 256, "ordinary city");
    constexpr Site sites[] = {{false, true}, {true, false}, {true, true}};
    f.view.districts = std::span(sites).first(2);
    check(!s.HasHolySite(), "unbuilt or not allowed");
    f.view.buildings = sites;
    check(s.HasHolySite() && s.GetPressureFromCity(f.game) == 512, "building holy site");
    f.view.buildings = {};
    f.view.districts = sites;
    owner.Values().holy_sites_as_holy_cities = true;
    check(s.HasHolySite() && s.GetPressureFromCity(f.game) == 1024, "district treated as holy city");
    f.view.districts = {};
    owner.suzerain = 4;
    owner.Values().ally_capital_as_holy_city = true;
    check(s.GetPressureFromCity(f.game) == 1024, "suzerain founded");
    owner.suzerain = 5;
    check(s.GetPressureFromCity(f.game) == 256, "different religion");
    f.view.location = {2, 2};
    owner.Values().spread_modifier = -10;
    owner.Values().tech_modifier = 20;
    owner.has_spread_tech = true;
    check(owner.GetSpreadModifier() == -10, "no tech id");
    owner.Values().spread_tech = 10;
    check(owner.GetSpreadModifier() == 10, "tech bonus");
    owner.has_spread_tech = false;
    check(owner.GetSpreadModifier() == -10, "tech required");
    s.ChangePressureModifier(20);
    s.ChangePressureModifier(-2);
    f.view.project_modifier = 5;
    rules.speed_percent = 150;
    check(s.pressure_modifier == 18 && s.GetPressureFromCity(f.game) == 771,
          "real holy city times 113 percent, then speed");
    check(rules.AdjustForGameSpeedInverted(-257) == -171, "signed speed truncation");
    rules.speed_percent = 0;
    check(rules.AdjustForGameSpeedInverted(901) == 901, "zero speed");
    rules.speed_percent = 1;
    constexpr auto max = std::numeric_limits<Q8>::max();
    check(rules.AdjustForGameSpeedInverted(max) == max &&
          rules.AdjustForGameSpeedInverted(-max) == -max - 1, "clamp both extremes");
}

void incoming_and_forecast() {
    Fixture f;
    auto& target = f.state;
    auto& source_owner = f.owner;
    auto& game = f.game;
    auto& record = f.record;
    target.majority = 2;
    target.entries = {city_row(2, 5, 11 * unit), city_row(1, 1, 3 * unit)};
    CityView source_view{f.city, source_owner, {4, 2}};
    GameCore::City::Religion source{&source_view};
    source.majority = 1;
    GameCore::City::Religion* cities[]{&target, &source};
    game.ever_alive_cities = cities;
    game.alive_cities = cities;
    source_owner.Values().spread_distance = 1;
    record.alliance = true;
    check(!source_owner.GetAdjacentCityReligiousPressure(1, source, target, game) &&
          record.first == 4 && record.second == 5 && record.queries == "A",
          "founder alliance blocks both channels");
    record.alliance = false;
    record.queries.clear();
    target.SetReligionIgnorePressure(true);
    check(target.IsReligionIgnorePressure() && !target.GetTotalPressureOnCity(1, game) &&
          record.queries == "A", "ignore other founders");
    source.majority = 2;
    check(target.GetTotalPressureOnCity(2, game) == unit, "allow target owner's religion");
    source.majority = 1;
    source_owner.id = 8;
    check(target.GetTotalPressureOnCity(1, game) == unit, "no founded record allows pressure");
    source_owner.id = 5;
    target.SetReligionIgnorePressure(false);
    record.outgoing = 10;
    record.reverse = 20;
    record.queries.clear();
    check(target.GetTotalPressureOnCity(1, game) == 286 && record.queries == "AOB",
          "inclusive range, source excluded by location, both trade directions");
    source_owner.Values().spread_distance = 0;
    check(target.GetTotalPressureOnCity(1, game) == 30 &&
          !target.GetTotalPressureOnCity(2, game), "routes extend beyond spread range");
    record.outgoing = -30;
    check(!target.GetTotalPressureOnCity(1, game), "skip net negative sources");
    record.outgoing = record.reverse = 0;
    source_owner.Values().spread_distance = 1;

    game.rules.adjacent_distance = 1;
    source_view.location = {5, 2};
    game.MarkNearbyCitiesDirty(f.view.location);
    check(target.turns == -1 && !source.turns, "strict double range includes self");
    source_view.location = {4, 2};
    game.MarkNearbyCitiesDirty(f.view.location);
    check(source.turns == -1, "neighbor dirty");
    target.RecomputeNextReligion(game);
    check(target.next == 1 && target.turns == 9, "four pressure deficit over half per turn plus one");
    record.queries.clear();
    target.RecomputeNextReligion(game);
    check(record.queries.empty(), "clean forecast remains cached");
    target.SetNextReligionDirty();
    check(target.next == none && target.turns == -1, "invalidate both fields");
    source.majority = 2;
    target.RecomputeNextReligion(game);
    check(target.next == none && !target.turns, "already majority");
    CityView other_view{f.city, source_owner, {3, 3}};
    GameCore::City::Religion other{&other_view};
    other.majority = 1;
    GameCore::City::Religion* both[]{&other, &source};
    game.ever_alive_cities = both;
    target.SetNextReligionDirty();
    target.RecomputeNextReligion(game);
    check(target.next == none && !target.turns, "half of incoming pressure is insufficient");
}

} // namespace

static void archive_lifetime() {
    Simulation::Test::PlayerArchiveFixture sync;
    Simulation::Religion::GreatPersonActivated activated;
    {
        GameCore::Player::Religion faith(1, 0, true, &sync);
        faith.m_kGreatPersonActivatedHandle = activated.SubscribeHandle([](auto*, int) {}, &faith.activation_endpoint);
        faith.ChangeEnableWallAttackWholeGameSameReligion(2);
        check(sync.active->owner == &faith && sync.active->header.m_typeName == "PlayerReligion" &&
              sync.fields.size() == 33 && sync.fields.front().name == "m_xFaithBalance" &&
              sync.fields.back().name == "m_aUnitsReligionStrengthByReligion" &&
              sync.value<int>("m_aiEnableWallAttackWholeGameSameReligion") == 2 && !activated.Empty(),
              "religion owns listener and archived wall count");
    }
    check(activated.Empty() && sync.valid && sync.detached && sync.released == 33 && sync.ids.empty(),
          "religion releases listener without resetting archive ID");
}

int main() {
    archive_lifetime();
    static_assert(sizeof(GameCore::City::Religion) == 232);
    try {
        CheckReligionInCity();
        CheckReligiousAiAndContracts();
        construction();
        game_lifecycle();
        lookup_and_state();
        faith_state();
        pantheon_eligibility();
        found_pantheon();
        tobacco_faith();
        holy_city_strength();
        belief_yields();
        faith_yield();
        faith_purchases();
        faith_notifications();
        turn_spread();
        religious_ai();
        religion_activation();
        granary_and_population();
        allocation();
        majority_and_conquest();
        change_effects();
        change_pressure();
        spread_across_inline_limit();
        force_followers();
        outgoing_pressure();
        incoming_and_forecast();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
