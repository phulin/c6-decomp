#include "GameCore/City/Growth.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Identity;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    Simulation::City local{3, 0}, other{4, 0}, third{4, 0};
    GameCore::City::CulturalIdentity a{local, 0, {20, 12}, 0};
    GameCore::City::CulturalIdentity b{other, 1, {25, 12}, 1};
    GameCore::City::CulturalIdentity c{third, 2, {15, 12}, 2};
    GameCore::Player::CulturalIdentity players[5]{{0}, {1}, {2}, {60}, {62}};
    Fixture() {
        players[0].met = {1, 2, 62};
        players[1].met = {0, 2, 62};
        players[2].met = {0, 1, 62};
        players[3].major = players[4].major = false;
        players[3].minor = true;
        players[4].free_cities = true;
    }
    const GameCore::City::CulturalIdentity* cities[3]{&a, &b, nullptr};
    Context w{.map = &map, .alive = players, .cities = cities};
};

void TestConstructors() {
    struct Observer : Simulation::ArchiveSync {
        std::vector<std::string_view> names;
        bool detached = false;
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override { names.push_back(field.name); }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (!names.empty() && names.back() == field.name && field.dirty) names.pop_back();
        }
        void Detach(FAutoArchive& archive) noexcept override {
            detached = names.empty() && archive.variables.empty() && archive.GetID() == 0x2b0004;
        }
    } observer;
    GameCore::Player::Instance parent;
    parent.id = 4;
    {
        GameCore::Player::CulturalIdentity live(4, &observer);
        live.Initialize(&parent);
        live.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(-17));
        auto copy = live;
        live.Reset();
        check(observer.names.size() == 14 && copy.m_syncArchive.owner == &copy && !copy.m_syncArchive.sync &&
              copy.m_syncArchive.variables[1].value != live.m_syncArchive.variables[1].value &&
              copy.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw == -17 && &copy.GetPlayer() == &parent,
              "independent player identity snapshot");
    }
    check(observer.detached, "release fourteen player fields in reverse order before archive detach");
    GameCore::Player::CulturalIdentity base;
    check(base.m_pkPlayer.IsNULL() && base.m_syncArchive.variables.size() == 14 && !base.ExtraCapitalPressureRadius() &&
          !base.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw && !base.GetMartialLawModifier() && !base.GetPostCombatForeignLoyalty() &&
          !base.GetPostCombatLocalLoyalty() && !base.GetAdditionalGoldenAgePostCombatLoyalty() && !base.GetPostPillageForeignLoyalty() && !base.GetPostPillageLocalLoyalty() &&
          !base.SkipFreeCityCount() && !base.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw && !base.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw &&
          !base.GetForeignIdentityPerTurnFromNearbyWonders().raw && !base.GetDomesticIdentityPerTurnFromNearbyWonders().raw && !base.AlwaysLoyalCoastalHomeContinentCount(),
          "player loyalty fields are detached and zeroed");
    Simulation::City city{3, 0};
    GameCore::City::CulturalIdentity local{city, 7, {2, 3}, 1, 4, 6, 63};
    check(&local.GetCity() == &city && local.GetLoyalty() == 63 * 256 &&
          local.last_loss_notification == INT32_MIN && local.transfer_player == -1 &&
          local.martial_law_target == -1 && local.cached_level == -1 &&
          local.accumulated.empty() && !local.per_turn_q8 && !local.always_loyal,
          "city constructor initializes the supplied loyalty rule");
}

void TestPressureRecords() {
    using GameCore::City::CityIdentityPressure;
    using GameCore::City::GovernorIdentityPressure;
    using GameCore::City::GreatWorkIdentityPressure;
    using GameCore::City::PlayerIdentityPresence;
    using GameCore::City::PlayerTotalIdentityPressure;
    using GameCore::City::WonderIdentityPressure;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    const auto exercise = []<class T>(T row, auto matches) {
        T copy(row);
        T moved(std::move(row));
        T assigned{}, move_assigned{};
        check(&(assigned = copy) == &assigned && &(move_assigned = std::move(moved)) == &move_assigned,
              "record assignment returns its destination");
        for (const auto* item : {&row, &copy, &moved, &assigned, &move_assigned})
            check(matches(*item), "pressure copies and moves preserve every source and destination field");
    };

    PlayerIdentityPresence presence;
    PlayerTotalIdentityPressure total;
    CityIdentityPressure city;
    GovernorIdentityPressure governor;
    GreatWorkIdentityPressure work;
    WonderIdentityPressure wonder;
    const auto empty = [](const auto& row) { return row.kCityID.IsInvalid() && row.kCityID.GetType() == 2; };
    check(!presence.xIdentityTotal.raw && !total.xIdentityPressure.raw &&
          empty(city) && !city.GetIdentityPressureTotal().raw &&
          empty(governor) && !governor.xIdentityPressureFromGovernor.raw &&
          empty(work) && !work.xIdentityPressureFromGreatWork.raw &&
          empty(wonder) && !wonder.xIdentityPressureFromWonder.raw,
          "default records construct typed city IDs and zero fixed points");

    const GameCore::Player::CityID id(PlayerTypes(7), 0x10001);
    const auto player = PlayerTypes(2);
    const auto amount = FixedPoint::FromRaw(-513);
    exercise(PlayerIdentityPresence{player, amount, true}, [&](const auto& r) {
        return r.ePlayer == player && r.xIdentityTotal == amount && r.bRejectedCity;
    });
    exercise(PlayerTotalIdentityPressure{player, amount}, [&](const auto& r) {
        return r.ePlayer == player && r.xIdentityPressure == amount;
    });
    exercise(GovernorIdentityPressure{id, player, amount}, [&](const auto& r) {
        return r.kCityID == id && r.eGovernorOwner == player && r.xIdentityPressureFromGovernor == amount;
    });
    exercise(GreatWorkIdentityPressure{id, player, amount}, [&](const auto& r) {
        return r.kCityID == id && r.eGreatWorkOwner == player && r.xIdentityPressureFromGreatWork == amount;
    });
    exercise(WonderIdentityPressure{id, player, amount}, [&](const auto& r) {
        return r.kCityID == id && r.eWonderOwner == player && r.xIdentityPressureFromWonder == amount;
    });
    city.kCityID = id;
    city.xIdentityPressureFromOwnership.raw = -12;
    city.xIdentityPressureFromPopulation.raw = 257;
    city.xIdentityPressureFromAges.raw = -6;
    city.xIdentityPressureFromModifiers.raw = 5;
    exercise(city, [&](const auto& r) {
        return r.kCityID == id && r.xIdentityPressureFromOwnership.raw == -12 &&
               r.xIdentityPressureFromPopulation.raw == 257 && r.xIdentityPressureFromAges.raw == -6 &&
               r.xIdentityPressureFromModifiers.raw == 5 && r.GetIdentityPressureTotal().raw == 244;
    });
    city.xIdentityPressureFromOwnership.raw = INT32_MAX;
    check(city.GetIdentityPressureTotal().raw == INT32_MIN + 255, "city pressure wraps in Q8");
}

void TestIdentityArchive() {
    struct Sync : Simulation::ArchiveSync {
        std::vector<std::string_view> registered, released;
        int attachments = 0, detachments = 0;
        void Attach(FAutoArchive& a) override {
            check(a.getHeader().m_typeName == "City::CulturalIdentity" && a.owner && a.variables.empty(), "identity attachment");
            ++attachments;
        }
        void Register(FAutoArchive&, const FAutoArchive::Variable& v) override {
            check(!v.dirty, "identity fields register before initialization");
            registered.push_back(v.name);
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& v) noexcept override {
            released.push_back(v.name);
        }
        void Detach(FAutoArchive&) noexcept override { ++detachments; }
    } sync;
    Simulation::City city{2, 0};
    {
        GameCore::City::CulturalIdentity local{city, 7, {2, 3}, 1, 4, 6, 63, &sync};
        const auto& fields = local.archive.variables;
        check(sync.attachments == 1 && fields.size() == 14 && fields.front().value == &local.loyalty_q8 &&
              fields[2].value == &local.accumulated && fields[8].value == &local.transfer_player &&
              fields[12].value == &local.cached_level && fields.back().value == &local.extra_citizen_q8 &&
              std::ranges::all_of(fields, &FAutoArchive::Variable::dirty),
              "all identity variables initialized on their own archive");
        local.accumulated.push_back({GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(51), true});
        auto copy = local;
        check(copy.archive.owner == &copy && !copy.archive.sync && copy.archive.variables[2].value == &copy.accumulated &&
              copy.accumulated.size() == 1 && !sync.detachments, "standalone identity copies own their archive");
    }
    check(sync.detachments == 1 && sync.registered.size() == 14 &&
          std::equal(sync.registered.begin(), sync.registered.end(), sync.released.rbegin(), sync.released.rend()),
          "destructor unregisters all fourteen fields in reverse order before detach");
}

void TestCityLifetime() {
    Fixture f;
    auto& c = f.a;
    c.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(50), true}};
    c.transfer_player = c.martial_law_target = c.cached_level = 2;
    c.loyalty_q8 = 123;
    c.last_change_q8 = -5;
    c.age_q8 = c.governor_domestic_q8 = c.governor_foreign_q8 = c.pressure_modifier_q8 = 3;
    c.always_loyal = c.per_turn_q8 = c.extra_citizen_q8 = 1;
    c.last_loss_notification = 12;
    c.trend = Trend::falling;
    c.turns = 7;
    c.citizens_per_work = 9;
    c.Uninitialize();
    check(c.transfer_player == -1 && !c.IsMartialLaw() && c.cached_level == -1 &&
          c.loyalty_q8 == 123 && c.accumulated.size() == 1 && &c.GetCity() == &f.local,
          "uninitialize invalidates player and level fields only");
    c.transfer_player = c.martial_law_target = c.cached_level = 1;
    c.Initialize(65);
    check(&c.GetCity() == &f.local && c.GetLoyalty() == 65 * 256 && !c.last_change_q8 &&
          c.accumulated.empty() && !c.age_q8 && !c.governor_domestic_q8 && !c.governor_foreign_q8 &&
          !c.pressure_modifier_q8 && c.last_loss_notification == INT32_MIN && c.transfer_player == -1 &&
          !c.IsMartialLaw() && !c.always_loyal && !c.per_turn_q8 && c.cached_level == -1 &&
          !c.extra_citizen_q8 && c.trend == Trend::falling && c.turns == 7 && c.citizens_per_work == 9,
          "initialize archive fields, retaining trend and culture state");
}

void TestForecast() {
    Fixture f;
    auto& w = f.w;
    const auto at = f.a.location;
    const auto forecast = [&](bool assume = false) {
        return GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(w, 0, at, assume);
    };
    const auto identity = [&](Int owner, Int source) {
        return GameCore::City::CulturalIdentity::CalculateIdentityPerTurnAtLocation(w, owner, source, at);
    };
    f.a.per_turn_q8 = -1000;
    f.a.assigned_governor_pressure = 8;
    f.a.liberator = 1;
    check(forecast() == 1280 && identity(0, 0) == 0 && !identity(0, -1) && !identity(0, 4),
          "forecast omits city modifiers, assigned pressure, liberator and inactive sources");
    f.players[1].ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(31));
    f.players[1].ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(9));
    f.players[1].governors = {{&f.b, false, 0, 2}};
    f.b.great_works = 2;
    f.b.wonders = 1;
    w.rules.domestic_city = 3;
    w.rules.capital_max = 4;
    f.players[1].capital = &f.b;
    check(identity(0, 0) == 768 && identity(0, 1) == 1095 &&
          identity(60, 60) == 23 * 256 && identity(62, 62) == 13 * 256,
          "location pressure uses owner status and nearby governor, capital, works and wonders");
    w.rules.max_loyalty = 0;
    check(forecast() == 768 - 1095, "subtract foreign location contributions");
    Fixture other;
    other.a.owner = 1;
    check(GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == -5120 &&
          GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, true) == 1280,
          "hypothetical owner applies only to the pressure ratio");
    other.cities[0] = nullptr;
    other.w.starting_capital_population = 3;
    check(GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == 1280,
          "vacant plot uses starting population");
    other.players[0].ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    other.players[0].home_continent = 4;
    other.w.rules.maximum = 91;
    other.w.coastal_land = [at](Simulation::PlotCoord p) { return p == at; };
    other.w.continent = [](Simulation::PlotCoord) { return 4; };
    check(GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == 91 * 256 &&
          !other.w.at(at), "coastal home forecast returns maximum without creating a city");
}

void TestPlayer() {
    GameCore::Player::Instance owner;
    owner.id = 17;
    GameCore::Player::CulturalIdentity p;
    p.met = {1, 3};
    p.excess_score = 9;
    p.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(123));
    p.Initialize(&owner);
    check(&p.GetPlayer() == &owner && p.id == 17 && p.m_syncArchive.GetID() == 0x002b0011 &&
          p.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw == 0, "bind owner, component ID and reset");

    Rules rules;
    rules.excess_score_multiplier = 0.5f;
    check(p.GetCivWideLoyaltyPerCivilian(rules) == 256, "absent parent property reads zero");
    auto& score = owner.EditDynamicProperties()[0xdee04aee];
    score.Set(10);
    check(p.GetCivWideLoyaltyPerCivilian(rules) == 1536, "bound score property");
    score.Set(12);
    check(p.GetCivWideLoyaltyPerCivilian(rules) == 1664, "updated property uses square root");

    p.ChangeExtraCapitalPressureRadius(-12);
    p.ChangeExtraCapitalPressureRadius(1);
    p.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(128));
    p.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(-17));
    p.ChangeMartialLawModifier(-2);
    p.ChangePostCombatLocalLoyalty(3);
    p.ChangePostCombatForeignLoyalty(-4);
    p.ChangeAdditionalGoldenAgePostCombatLoyalty(5);
    p.ChangePostPillageLocalLoyalty(6);
    p.ChangePostPillageForeignLoyalty(-7);
    p.ChangeGetSkipFreeCityStep(-1);
    p.ChangeAlwaysLoyalCoastalHomeContinentCount(-2);
    p.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(11));
    p.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(-12));
    p.ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(-13));
    p.ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(14));
    check(p.ExtraCapitalPressureRadius() == -11 && p.GetCapitalPressureRadius({}) == 0 &&
          p.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw == 111 && p.GetMartialLawModifier() == -2,
          "raw signed player adjustments, radius clamped at read");
    check(p.GetPostCombatLocalLoyalty() == 3 && p.GetPostCombatForeignLoyalty() == -4 &&
          p.GetAdditionalGoldenAgePostCombatLoyalty() == 5 && p.GetPostPillageLocalLoyalty() == 6 &&
          p.GetPostPillageForeignLoyalty() == -7, "combat and pillage have independent fields");
    check(!p.GetSkipFreeCityStep() && !p.IsAlwaysLoyalCoastalHomeContinent(), "negative counts disabled");
    p.ChangeGetSkipFreeCityStep(2);
    p.ChangeAlwaysLoyalCoastalHomeContinentCount(3);
    check(p.GetSkipFreeCityStep() && p.IsAlwaysLoyalCoastalHomeContinent(), "positive counts enabled");
    check(p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw == 11 &&
          p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw == -12 &&
          p.GetForeignIdentityPerTurnFromNearbyWonders().raw == -13 &&
          p.GetDomesticIdentityPerTurnFromNearbyWonders().raw == 14, "separate signed Q8 collection rates");
    p.Reset();
    check(!p.ExtraCapitalPressureRadius() && !p.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw && !p.GetMartialLawModifier() &&
          !p.GetPostCombatForeignLoyalty() && !p.GetPostCombatLocalLoyalty() && !p.GetAdditionalGoldenAgePostCombatLoyalty() && !p.GetPostPillageForeignLoyalty() &&
          !p.GetPostPillageLocalLoyalty() && !p.SkipFreeCityCount() && !p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw && !p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw &&
          !p.GetForeignIdentityPerTurnFromNearbyWonders().raw && !p.GetDomesticIdentityPerTurnFromNearbyWonders().raw && !p.AlwaysLoyalCoastalHomeContinentCount() &&
          p.excess_score == 9 && p.met.size() == 2 && p.m_syncArchive.GetID() == 0x002b0011,
          "only the fourteen player identity variables reset");
    p.ChangeMartialLawModifier(INT32_MAX);
    p.ChangeMartialLawModifier(1);
    p.Uninitialize();
    check(p.m_syncArchive.GetID() == UINT32_MAX && &p.GetPlayer() == &owner && p.GetMartialLawModifier() == INT32_MIN,
          "wrapped modifier and parent survive uninitialization");
}

void TestLiveRoutes() {
    Fixture f;
    GameCore::Trade::Manager routes{f.map};
    GameCore::City::Trade city{{0, 23}};
    f.w.routes = &routes;
    f.a.trade_city = &city;
    f.a.outgoing_destinations = {0, 0, 0};
    f.players[0].ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(-75));
    GameCore::Trade::Route home, away, incoming;
    home.origin = away.origin = incoming.destination = city.key;
    home.destination = incoming.origin = {0, 42};
    away.destination = {1, 42};
    Int total = 4;
    f.a.VisitOutgoingRoute(home, -75, total);
    f.a.VisitOutgoingRoute(away, -75, total);
    check(total == -71, "visitor compares destination owner and adds to existing total");
    for (const auto& route : {home, away, incoming}) {
        routes.graph.AddPath(route.origin, route.destination, {1, 2});
        routes.graph.AddRoute(route.origin, route.destination, route);
    }
    check(f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == -75, "only active domestic outgoing routes");
    f.a.DoTurnActivate(f.w);
    check(f.a.GetLastLoyaltyChnage() == 1280 - 75, "live routes feed activation");
    f.players[0].ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(100));
    check(f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == 25, "next visitor captures the updated Q8 rate");
    GameCore::Trade::CityRouteInfo removed;
    check(routes.graph.RemoveRouteByCityPair(home.origin, home.destination, removed) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == 0, "removed route stops contributing");
}

void TestPopulation() {
    Fixture f;
    auto& w = f.w;
    auto& p = f.players[1];
    auto& b = f.b;
    p.capital = &f.c;
    f.c.ChangeExtraIdentityPerTurnPerCitizen(GameCore::FixedPoint::FromRaw(96));
    b.ChangeExtraIdentityPerTurnPerCitizen(GameCore::FixedPoint::FromRaw(64));
    check(f.c.GetExtraIdentityPerTurnPerCitizen() == 96, "extra per citizen");
    check(p.GetCivWideLoyaltyPerCivilian(w.rules) == 352, "capital bonus in player rate");
    check(p.GetCivWideLoyaltyPerCivilian(w.rules, false) == 256, "no player parent");
    b.project_per_citizen = 0.1f;
    check(b.GetIdentityPerTurnPerCitizen(w) == 345, "city bonus substituted before project");
    p.capital = nullptr;
    b.capital = true;
    check(b.GetIdentityPerTurnPerCitizen(w) == 537, "no capital lookup skips local bonus");
    w.rules.excess_score_multiplier = 0.5f;
    p.excess_score = 10;
    check(p.GetCivWideLoyaltyPerCivilian(w.rules) == 1536, "score linear");
    p.excess_score = 12;
    check(p.GetCivWideLoyaltyPerCivilian(w.rules) == 1664, "score square root");

    w.rules = {};
    b.capital = false;
    b.project_per_citizen.reset();
    b.great_works = 1;
    GameCore::City::Culture works;
    b.culture_citizens_per_work = &works.citizens_per_work;
    works.ChangeLoyaltyFromGreatWorksCitizen(-1);
    check(b.GetLoyaltyFromGreatWorksCitizen() == -1 &&
          b.GetIdentityPressureFromPopulation(w, b.location) == 1024, "negative work bonus ignored");
    works.ChangeLoyaltyFromGreatWorksCitizen(3);
    check(b.GetLoyaltyFromGreatWorksCitizen() == 2, "additive citizens per work");
    b.location.x = 23;
    GameCore::Game::Culture rules;
    GameCore::Player::Culture culture{rules};
    p.culture = &culture;
    culture.SetDominantOver(0, true);
    check(b.GetIdentityPressureFromPopulation(w, f.a.location) == 1342,
          "six citizens, dominance, then Q8 distance 179/256");
    w.plot_owner = [](Simulation::PlotCoord) { return -1; };
    check(b.GetIdentityPressureFromPopulation(w, f.a.location) == 1074, "unowned target");
    b.location.x = 30;
    check(b.GetIdentityPressureFromPopulation(w, f.a.location) == 0, "at radius");
    b.location.x = 31;
    check(b.GetIdentityPressureFromPopulation(w, f.a.location) == 0, "outside radius");
    w.rules.radius = 0;
    check(b.GetIdentityPressureFromPopulation(w, b.location) == 0, "zero radius");
    w.rules.radius = 10;
    f.other.population = 0;
    check(b.GetIdentityPressureFromPopulation(w, b.location) == 0, "no citizens");
    f.other.population = 4;
    b.location.x = 43;
    check(b.GetIdentityPressureFromPopulation(w, {0, 12}) == 1380, "wrap and distance truncation");
}

void TestPressure() {
    Fixture f;
    auto& w = f.w;
    auto& b = f.b;
    PressureQuery q{w, 0, f.a.location};
    std::vector<GameCore::City::CityIdentityPressure> rows;
    Int home = 0, away = 0;
    q.VisitPlot(nullptr, home, away, &rows);
    q.VisitPlot(f.map.GetPlot(b.location), home, away, &rows);
    check(home == 0 && away == 512 && rows.size() == 1 &&
          rows.front().GetIdentityPressureTotal().raw == 512, "foreign details");
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows) == 1280 &&
          rows.size() == 3 && int(rows[1].kCityID.GetOwner()) == 0 && int(rows[2].kCityID.GetOwner()) == 1, "append and ratio");
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(nullptr, true) == 256, "raw difference");
    f.local.population = 1;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == -2560, "foreign majority");
    f.other.population = 3;
    f.local.population = 2;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 840, "two Q8 divisions");
    w.rules.max_ratio = 1;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 0, "degenerate ratio");
    w.rules = {};
    f.other.population = 20;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == -5120, "pressure capped");
    f.local.population = 0;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == -5120, "only foreign");
    f.players[1].met.clear();
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 0, "no pressure before contact");
    f.local.population = 3;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "only domestic");
    f.players[1].met = {0};
    f.players[1].teammates = {0};
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "teammate");
    f.players[1].teammates.clear();
    f.players[0].cultural_ally = 1;
    check(q.CanIgnoreIdentityPressureFromPlayer(1) &&
          !q.CanIgnoreIdentityPressureFromPlayer(0), "alliance and self");
    f.players[0].cultural_ally = -1;
    f.players[0].governors = {{&b, true}};
    check(q.CanIgnoreIdentityPressureFromPlayer(1), "assigned governor ignores pressure");
    f.players[0].governors.clear();
    q.liberator = 1;
    rows.clear();
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows) == 5120 && rows.size() == 1 &&
          int(rows.front().kCityID.GetOwner()) == 0, "liberator omitted from pressure and source list");
    q.liberator = -1;
    f.a.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(0), true}};
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "rejected");
    f.a.accumulated.clear();

    b.owner = 62;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "missing difficulty");
    f.players[0].free_city_factor = 0.5f;
    rows.clear();
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows, true) == -512 &&
          rows.back().xIdentityPressureFromPopulation.raw == 1280, "free city population scaled for major");
    b.ChangeIdentityPressureFromAges(-92);
    check(b.GetIdentityPressureFromAges(0) == 0, "negative age pressure");
    b.ChangeIdentityPressureFromAges(300);
    b.ChangeIdentityPressureFromModifiers(-87);
    check(b.GetIdentityPressureFromAges(0) == 208 && b.GetIdentityPressureFromAges(-1) == 0 &&
          b.GetIdentityPressureFromModifiers(0) == -87 && b.GetIdentityPressureFromModifiers(-1) == 0,
          "age and signed pressure modifiers");
    w.rules.foreign_city = -2;
    check(b.GetIdentityPressureFromOwnership(w.rules, 0) == 0, "negative ownership ignored");
    b.capital = true;
    w.rules.foreign_capital = 1;
    check(b.GetIdentityPressureFromOwnership(w.rules, 0) == 256 &&
          b.GetIdentityPressureFromOwnership(w.rules, -1) == 0, "capital ownership");
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(nullptr, true) == -2169, "four components");
    f.cities[0] = nullptr;
    w.starting_capital_population = 2;
    w.continent = [](Simulation::PlotCoord) { return 3; };
    f.players[0].home_continent = 1;
    f.players[0].extra_starting_population_off_continent = 1;
    q.liberator = 62;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(nullptr, true) == 768, "future capital");
    f.players[0].capital = &f.c;
    w.starting_other_population = 1;
    f.c.pressure_modifier_q8 = 64;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(nullptr, true) == 640, "future city");
    f.cities[0] = &f.a;
    f.a.owner = 1;
    q.assume_owner = true;
    rows.clear();
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows, true) == 768 &&
          rows.size() == 1 && int(rows.front().kCityID.GetOwner()) == 1,
          "hypothetical owner affects pressure side and preserves component owner");
    q.owner = -1;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 0, "absent player");
}

void TestLocal() {
    Fixture f;
    auto& a = f.a;
    auto& p = f.players[0];
    auto& w = f.w;
    a.capital = true;
    w.rules.domestic_city = 1;
    w.rules.domestic_capital = 2;
    check(a.GetIdentityPerTurnFromOwnership(w) == 512, "owner capital");
    a.capital = false;
    check(a.GetIdentityPerTurnFromOwnership(w) == 256, "owner city");
    w.rules = {};
    a.districts = {{false, true}, {true, false}, {true, true}, {true, true}};
    p.ChangeMartialLawModifier(1);
    check(a.GetIdentityPerTurnFromMartialLaw(w) == 0, "peace");
    a.occupied = true;
    check(a.GetIdentityPerTurnFromMartialLaw(w) == 2304, "one defensible garrison");
    a.grievances = 100;
    check(a.GetIdentityPerTurnFromOccupation(w) == 0, "original owner");
    a.original_owner = 1;
    check(a.GetIdentityPerTurnFromOccupation(w) == -600, "occupation multiplier floors to 6/256");
    a.grievances = 500;
    check(a.GetIdentityPerTurnFromOccupation(w) == -2560, "occupation cap");
    a.grievances = 100;
    check(a.GetIdentityPerTurnFromStarvation(w) == 0, "not starving");
    w.food_yield_q8 = [](const auto&) { return 6 * 256; };
    check(a.GetIdentityPerTurnFromStarvation(w) == 0, "enough food");
    w.food_yield_q8 = [](const auto&) { return 6 * 256 - 1; };
    check(a.GetIdentityPerTurnFromStarvation(w) == -1024, "starvation");
    a.outgoing_destinations = {0, 1, 0};
    p.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(77));
    check(a.GetIdentityPerTurnFromTradeRoutes(w) == 154, "domestic outgoing routes");
    check(a.GetIdentityPerTurnFromGovernor() == 0, "no governor");
    a.assigned_governor_pressure = 8;
    check(a.GetIdentityPerTurnFromGovernor() == 2048, "assigned governor");
    check(w.rules.GetHappinessIdentityPerTurnChange(Simulation::Happiness::Content) == 0 &&
          w.rules.GetHappinessIdentityPerTurnChange(Simulation::Happiness::None) == 0 &&
          w.rules.GetHappinessIdentityPerTurnChange(Simulation::Happiness::Ecstatic) == 6,
          "missing and present happiness definitions");
    w.amenities = [](const auto&) { return 1; };
    check(a.GetIdentityPerTurnFromHappiness(w) == -768, "happiness");
    p.founded_religion = 5;
    a.majority_religion = 0;
    check(a.GetIdentityPerTurnFromReligion(w) == 0, "pantheon");
    a.majority_religion = 4;
    check(a.GetIdentityPerTurnFromReligion(w) == -768, "another religion");
    a.majority_religion = 5;
    check(a.GetIdentityPerTurnFromReligion(w) == 768, "founded religion");
    a.ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint::FromRaw(-50));
    a.ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint{});
    check(a.GetIdentityPerTurnFromModifiers() == -50, "fractional and zero modifiers");
    check(a.CalculateIdentityPerTurn(w, 0) == 2832 && a.CalculateIdentityPerTurn(w, 3) == 0 &&
          a.CalculateIdentityPerTurn(w, -1) == 0, "owner modifiers and dead player");
    check(a.CalculateLoyaltyPerTurn(w) == 4112, "all sources plus pressure ratio");

    a.owner = 60;
    f.players[3].most_tokens = 4;
    check(a.GetIdentityPerTurnFromInfluenceTokens(w) == 0, "city state flag");
    a.city_state = true;
    check(a.GetIdentityPerTurnFromInfluenceTokens(w) == 2048 &&
          a.GetIdentityPerTurnFromCityStates(w) == 5120, "minor and tokens");
    a.owner = 62;
    a.owner_before_occupation = 2;
    w.rules.original_owner = 3;
    w.rules.before_occupation = 4;
    check(a.GetIdentityPerTurnFromFreeCities(w) == 2560 &&
          a.GetIdentityPerTurnFromHappiness(w) == 0 && a.GetIdentityPerTurnFromStarvation(w) == 0,
          "free city modifiers");
    check(a.GetIdentityPerTurnFromOriginalOwnership(w) == 768 &&
          a.GetIdentityPerTurnFromOwnershipBeforeOccupation(w) == 1024 &&
          a.CalculateIdentityPerTurn(w, 1) == 768 && a.CalculateIdentityPerTurn(w, 2) == 1024,
          "previous owners");
}

void TestNearby() {
    Fixture f;
    auto& w = f.w;
    auto& a = f.a;
    auto& b = f.b;
    auto& p = f.players[1];
    p.capital = &b;
    p.ChangeExtraCapitalPressureRadius(-11);
    w.rules.capital_max = 10;
    w.rules.capital_min = 2;
    check(p.GetCapitalPressureRadius(w.rules) == 0 &&
          a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 0, "radius clamped");
    p.ChangeExtraCapitalPressureRadius(-p.ExtraCapitalPressureRadius());
    check(a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 1280 &&
          b.GetIdentityPerTurnFromCapitalRadius(w, 1) == 2560, "capital falloff and inner radius");
    p.ChangeExtraCapitalPressureRadius(-5);
    check(a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 512, "minimum at radius");
    w.rules = {};
    std::vector<GameCore::City::GovernorIdentityPressure> records;
    p.governors = {{}, {&b, false, 1, 2}, {&b, false, 1, 2, 3, 4}, {&b, false, 1, 2, 5, 6}};
    check(a.GovernorPressure(w, p, &records) == 2560 && records.size() == 3 &&
          records[1].xIdentityPressureFromGovernor.raw == 1536, "first nonzero once modifier");
    check(b.GetIdentityPerTurnFromNearbyGovernors(w, -1, &records) == 1536 &&
          records.size() == 3, "domestic governors at own plot and output cleared");
    p.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(128));
    p.ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(100));
    b.great_works = 3;
    b.wonders = 2;
    check(a.GreatWorkPressure(w, p, nullptr) == 384 && a.WonderPressure(w, p, nullptr) == 200,
          "per collection rates");
    std::vector<GameCore::City::GreatWorkIdentityPressure> works;
    std::vector<GameCore::City::WonderIdentityPressure> wonders;
    check(a.GetIdentityPerTurnFromNearbyGreatWorks(w, -1, &works) == 384 &&
          works.size() == 1 && int(works.front().kCityID.GetOwner()) == b.owner &&
          works.front().xIdentityPressureFromGreatWork.raw == 384, "work record");
    check(a.GetIdentityPerTurnFromNearbyWonders(w, 1, &wonders) == 200 &&
          wonders.size() == 1 && wonders.front().eWonderOwner == GameCore::PlayerTypes(1) &&
          wonders.front().xIdentityPressureFromWonder.raw == 200, "wonder record");
    check(a.CalculateLoyaltyPerTurn(w) == 1280 - 2560 - 384 - 200, "foreign sources subtracted");
    a.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(0), true}};
    check(a.GovernorPressure(w, p, nullptr) == 0 && a.GreatWorkPressure(w, p, nullptr) == 384,
          "governor checks rejection at recipient");
    b.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(0), true}};
    check(!a.GreatWorkPressure(w, p, nullptr) && !a.WonderPressure(w, p, nullptr),
          "collections check rejection at source");
    a.accumulated.clear();
    b.accumulated.clear();
    p.met.clear();
    check(!a.GreatWorkPressure(w, p, nullptr) && !a.WonderPressure(w, p, nullptr) &&
          a.GovernorPressure(w, p, nullptr) == 2560, "contact required only for collections");
    p.met = {0};
    p.major = false;
    check(!a.WonderPressure(w, p, nullptr) && a.GreatWorkPressure(w, p, nullptr) == 384,
          "wonders require major");
    a.liberator = 1;
    check(a.CalculateIdentityPerTurn(w, 1) == 0, "liberator excluded");
}

void TestTransfer() {
    Fixture f;
    auto& a = f.a;
    auto& w = f.w;
    f.cities[2] = &f.c;
    a.ChangeAccumulatedIdentity(w, 1, 34);
    check(a.accumulated.empty() && a.GetPotentialTransferPlayer(w) == 62, "ordinary free city step");
    f.players[2].ChangeGetSkipFreeCityStep(1);
    check(a.GetPotentialTransferPlayer(w) == 62, "first leader controls skip");
    f.players[1].ChangeGetSkipFreeCityStep(1);
    check(a.GetPotentialTransferPlayer(w) == 1, "first tied major");
    f.players[1].ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(INT32_MAX));
    f.b.great_works = 1;
    check(a.GetPotentialTransferPlayer(w) == 2, "city and work pressure wrap before ranking players");
    f.players[1].ChangeForeignIdentityPerTurnFromNearbyGreatWorks(-f.players[1].GetForeignIdentityPerTurnFromNearbyGreatWorks());
    f.b.great_works = 0;
    f.players[2].ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(1));
    f.c.great_works = 1;
    check(a.GetPotentialTransferPlayer(w) == 2, "great work breaks tie");
    f.players[1].ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(2));
    f.b.wonders = 1;
    check(a.GetPotentialTransferPlayer(w) == 1, "wonder breaks tie");
    f.players[2].governors = {{&f.c, false, 0, 1}};
    check(a.GetPotentialTransferPlayer(w) == 2, "governor breaks tie");
    w.alive = w.alive.first(4);
    f.players[2].ChangeGetSkipFreeCityStep(-f.players[2].SkipFreeCityCount());
    check(a.GetPotentialTransferPlayer(w) == -1, "no free city player");
    w.alive = f.players;

    a.owner = 62;
    a.ChangeAccumulatedIdentity(w, 60, 1);
    a.ChangeAccumulatedIdentity(w, 1, -1);
    check(a.accumulated.empty() && a.GetPotentialTransferPlayer(w) == -1, "no positive major");
    a.ChangeAccumulatedIdentity(w, 1, 15);
    a.ChangeAccumulatedIdentity(w, 1, -25);
    check(a.accumulated.size() == 1 && a.GetAccumulatedIdentity(w, 1) == 0, "clamp and retain");
    a.ChangeAccumulatedIdentity(w, 1, INT32_MAX);
    a.ChangeAccumulatedIdentity(w, 1, 1);
    check(a.GetAccumulatedIdentity(w, 1) == 0, "Q8 addition wraps before the nonnegative floor");
    a.ChangeAccumulatedIdentity(w, 1, 30);
    a.ChangeAccumulatedIdentity(w, 2, 30);
    check(a.GetPotentialTransferPlayer(w) == -1, "accumulated tie resets recipient");
    a.ChangeAccumulatedIdentity(w, 0, 31);
    check(a.GetPotentialTransferPlayer(w) == 0, "higher after tie");
    a.DoRejectedByPlayer(w, 0);
    a.DoRejectedByPlayer(w, 40);
    a.ChangeAccumulatedIdentity(w, 0, 2000);
    check(a.HasBeenRejectedByPlayer(0) && a.HasBeenRejectedByPlayer(40) &&
          !a.HasBeenRejectedByPlayer(1) && !a.GetAccumulatedIdentity(w, 0), "reject and block");
    a.ResetAccumulatedIdentity();
    check(!a.GetAccumulatedIdentityPercent(1), "no identity after reset");
    a.ChangeAccumulatedIdentity(w, 1, 1);
    a.ChangeAccumulatedIdentity(w, 2, 2);
    check(a.GetAccumulatedIdentityPercent(1) == 8500 && a.GetAccumulatedIdentityPercent(2) == 17000 &&
          !a.GetAccumulatedIdentityPercent(0), "truncate ratio before scaling by 100");
    a.accumulated.push_back({GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(1), true});
    check(a.GetAccumulatedIdentityPercent(1) == 50 * 256, "include duplicate and rejected rows");
    a.accumulated.push_back({GameCore::PlayerTypes(2), GameCore::FixedPoint::FromRaw(INT32_MAX), false});
    check(!a.GetAccumulatedIdentityPercent(1), "wrapped nonpositive total");
    a.ResetAccumulatedIdentity();
    check(a.accumulated.empty(), "reset all");
    a.loyalty_q8 = 5;
    f.other.population = 24;
    a.DoTurnActivate(w);
    check(a.GetAccumulatedIdentity(w, 1) == 3074 && a.GetAccumulatedIdentity(w, 2) == 769,
          "collect individual pressure before loyalty");
    check(a.GetTransferPlayer() == 1 && a.GetLoyalty() == 0 && a.owner == 62, "pending transfer");
    a.ChangeLoyalty(w, 0);
    check(a.GetTransferPlayer() == 1, "zero leaves pending");
    a.ChangeLoyalty(w, 1);
    check(a.GetTransferPlayer() == -1, "recovery clears pending");
}

void TestRecipients() {
    Fixture f;
    auto& a = f.a;
    const auto& w = f.w;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    a.accumulated = {{PlayerTypes(2), FixedPoint::FromRaw(5), false},
                     {PlayerTypes(1), FixedPoint::FromRaw(9), false},
                     {PlayerTypes(1), FixedPoint::FromRaw(7), true}};
    check(!a.GetAccumulatedIdentity(w, 1), "only Free Cities expose collected identity");
    a.owner = 62;
    check(a.GetAccumulatedIdentity(w, 1) == 9 && !a.HasBeenRejectedByPlayer(1) &&
          !a.GetAccumulatedIdentity(w, 0), "first matching player wins the lookup");
    a.ChangeAccumulatedIdentity(w, 1, 3);
    check(a.GetAccumulatedIdentity(w, 1) == 12 && a.accumulated.back().xIdentityTotal.raw == 7,
          "change affects the first match only");
    a.DoRejectedByPlayer(w, 1);
    check(a.accumulated.size() == 3 && !a.GetAccumulatedIdentity(w, 1) &&
          a.HasBeenRejectedByPlayer(1) && a.accumulated.back().xIdentityTotal.raw == 7,
          "rejection retains order and clears only the first matching total");

    a.ResetAccumulatedIdentity();
    a.ChangeAccumulatedIdentity(w, 1, 9);
    a.ChangeAccumulatedIdentity(w, 2, 8);
    a.ChangeLoyalty(w, -a.GetLoyalty());
    check(a.GetTransferPlayer() == 1, "first conversion leader");
    a.ChangeAccumulatedIdentity(w, 2, 1);
    a.ChangeLoyalty(w, -1);
    check(a.GetTransferPlayer() == -1, "a tie clears a pending conversion");
    a.DoRejectedByPlayer(w, 1);
    a.ChangeLoyalty(w, -1);
    check(a.GetTransferPlayer() == 2, "next loss selects the remaining leader after rejection");

    std::vector<GameCore::City::CityIdentityPressure> snapshot;
    {
        Fixture source;
        PressureQuery query{source.w, 0, source.a.location};
        (void)query.GetLoyaltyPerTurnFromIdentityPressureRatio(&snapshot);
        source.b.owner = 2;
    }
    check(snapshot.size() == 2 && int(snapshot.back().kCityID.GetOwner()) == 1 &&
          snapshot.back().GetIdentityPressureTotal().raw == 512,
          "pressure details retain the contributing owner and amount after city teardown");
}

void TestTrends() {
    Fixture f;
    auto& a = f.a;
    auto& w = f.w;
    a.loyalty_q8 = 2561;
    a.per_turn_q8 = -3840;
    a.RecalculateConversionTrends(w);
    check(a.trend == Trend::falling && a.turns == 1, "fixed division truncates before ceiling");
    a.loyalty_q8 = 256 * 13;
    a.DoCityCreated(w);
    check(a.turns == 2, "created");
    a.per_turn_q8 = 0;
    a.DoCityUnitChanged(w);
    check(a.trend == Trend::rising && a.turns == 18, "unit change");
    a.per_turn_q8 = -1280;
    a.DoCityKept(w);
    check(a.trend == Trend::steady && a.turns == -1, "kept");
    a.assigned_governor_pressure = 8;
    a.DoGovernorChanged(w);
    check(a.trend == Trend::rising && a.turns == 11, "governor change");
    f.players[0].ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    f.players[0].home_continent = 3;
    a.coastal = true;
    a.continent = 3;
    check(a.IsAlwaysFullyLoyalAtLocation(w) && a.IsAlwaysFullyLoyal(w), "coastal home continent");
    a.original_owner = 1;
    check(!a.IsAlwaysFullyLoyalAtLocation(w), "captured coastal city");
    a.always_loyal = 1;
    a.cached_level = 22;
    a.DoTurnActivate(w);
    check(a.GetLoyalty() == 25600 && a.GetLastLoyaltyChnage() == 87 * 256 &&
          a.cached_level == 22 && a.trend == Trend::steady && a.turns == -1, "forced loyal path");
}

void TestActivation() {
    Fixture f;
    auto& a = f.a;
    auto& w = f.w;
    a.loyalty_q8 = 35 * 256;
    a.per_turn_q8 = -10 * 256;
    std::vector<std::uint32_t> order;
    w.signal = [&](const auto&) { order.push_back(1); };
    w.event = [&](const auto&, auto type, auto value) {
        check((type == 0x89de2474 && !value) ||
              (type == 0x0242e68c && value == 1), "event argument");
        order.push_back(type);
    };
    w.notify = [&](const auto&, auto type) { order.push_back(type); };
    const std::vector<std::uint32_t> warning{1, 0x89de2474, 0x0242e68c, 0x8d5c2ec4};
    a.DoTurnActivate(w);
    check(order == warning && a.GetLoyalty() == 30 * 256 && a.cached_level == 1 && a.turns == 6, "fall begins in order");
    order.clear();
    a.DoTurnActivate(w);
    check(order == warning && a.GetLoyalty() == 25 * 256 && a.cached_level == 0, "quarter crossed");
    order.clear();
    a.DoTurnActivate(w);
    check(order.size() == 3 && order.back() == 0x0242e68c, "already below quarter");
    order.clear();
    a.ChangeLoyalty(w, 0);
    check(order.empty() && a.GetLastLoyaltyChnage() == -1280, "zero preserves previous delta");
    a.ChangeLoyalty(w, -6000);
    check(a.GetLoyalty() == 0 && a.GetLastLoyaltyChnage() == -6000 &&
          a.GetTransferPlayer() == 62 && order.size() == 2, "zero suppresses trend event");

    // Governor probe records pressure 8 and capped loyalty on turns 1 and 5.
    // The neighborhood and therefore the requested change are synthetic.
    Fixture opening;
    opening.a.assigned_governor_pressure = 8;
    opening.a.DoTurnActivate(opening.w);
    check(opening.a.GetLoyalty() == 25600 && opening.a.GetLastLoyaltyChnage() == 3328 &&
          opening.a.turns == 0, "upper clamp records full delta");
}

}  // namespace

int main() {
    try {
        TestConstructors();
        TestPressureRecords();
        TestIdentityArchive();
        TestCityLifetime();
        TestForecast();
        TestPlayer();
        TestLiveRoutes();
        TestPopulation();
        TestPressure();
        TestLocal();
        TestNearby();
        TestTransfer();
        TestRecipients();
        TestTrends();
        TestActivation();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}


// XP2 test 0x2873560 CulturalIdentity::HandleLogging
// XP2 test 0x2877ee0 CulturalIdentity::GetLogIdentity
// XP2 test 0x2877f70 CulturalIdentity::toString

// XP2 test 0x2a6c060 CulturalIdentity::toString
