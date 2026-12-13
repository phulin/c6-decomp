#include "c6/identity.hpp"
#include "c6/civics.hpp"
#include "c6/initialization.hpp"
#include "c6/trade.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::identity;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    c6::Map map{44, 26, true, false};
    c6::City local{3, 0}, other{4, 0}, third{4, 0};
    CulturalIdentity a{local, 0, {20, 12}, 0};
    CulturalIdentity b{other, 1, {25, 12}, 1};
    CulturalIdentity c{third, 2, {15, 12}, 2};
    Player players[5]{{{}, 0}, {{}, 1}, {{}, 2}, {{}, 60}, {{}, 62}};
    Fixture() {
        players[0].met = {1, 2, 62};
        players[1].met = {0, 2, 62};
        players[2].met = {0, 1, 62};
        players[3].major = players[4].major = false;
        players[3].minor = true;
        players[4].free_cities = true;
    }
    const CulturalIdentity* cities[3]{&a, &b, nullptr};
    Context w{.map = &map, .alive = players, .cities = cities,
              .loyalty_level = [](Int loyalty) { return loyalty / 256; }};
};

void TestConstructors() {
    PlayerCulturalIdentity base;
    check(!base.parent && base.archive_id == UINT32_MAX && !base.extra_capital_radius &&
          !base.domestic_route_q8 && !base.martial_law_modifier && !base.combat_foreign &&
          !base.combat_local && !base.combat_golden && !base.pillage_foreign && !base.pillage_local &&
          !base.skip_free_city && !base.foreign_work_q8 && !base.domestic_work_q8 &&
          !base.foreign_wonder_q8 && !base.domestic_wonder_q8 && !base.loyal_coast,
          "player loyalty fields are detached and zeroed");
    c6::City city{3, 0};
    CulturalIdentity local{city, 7, {2, 3}, 1, 4, 6, 63};
    check(&local.GetCity() == &city && local.GetLoyalty() == 63 * 256 &&
          local.last_loss_notification == INT32_MIN && local.transfer_player == -1 &&
          local.martial_law_target == -1 && local.cached_level == -1 &&
          local.accumulated.empty() && !local.per_turn_q8 && !local.always_loyal,
          "city constructor initializes the supplied loyalty rule");
    CityIdentityPressure row(&local);
    row.ownership_q8 = -12;
    row.population_q8 = 257;
    row.age_q8 = -6;
    row.modifiers_q8 = 5;
    CityIdentityPressure copy(row);
    CityIdentityPressure moved(std::move(row));
    for (auto* item : {&row, &copy, &moved})
        check(item->source == &local && item->ownership_q8 == -12 && item->population_q8 == 257 &&
              item->age_q8 == -6 && item->modifiers_q8 == 5 && item->GetIdentityPressureTotal() == 244,
              "city ID and all pressure fractions survive copy and move");
}

void TestIdentityArchive() {
    struct Sync : c6::ArchiveSync {
        std::vector<std::string_view> registered, released;
        int attachments = 0, detachments = 0;
        void Attach(c6::AutoArchive& a) override {
            check(a.name == "City::CulturalIdentity" && a.owner && a.variables.empty(), "identity attachment");
            ++attachments;
        }
        void Register(c6::AutoArchive&, const c6::AutoArchive::Variable& v) override {
            check(!v.dirty, "identity fields register before initialization");
            registered.push_back(v.name);
        }
        void Release(c6::AutoArchive&, const c6::AutoArchive::Variable& v) noexcept override {
            released.push_back(v.name);
        }
        void Detach(c6::AutoArchive&) noexcept override { ++detachments; }
    } sync;
    c6::City city{2, 0};
    {
        CulturalIdentity local{city, 7, {2, 3}, 1, 4, 6, 63, &sync};
        const auto& fields = local.archive.variables;
        check(sync.attachments == 1 && fields.size() == 14 && fields.front().value == &local.loyalty_q8 &&
              fields[2].value == &local.accumulated && fields[8].value == &local.transfer_player &&
              fields[12].value == &local.cached_level && fields.back().value == &local.extra_citizen_q8 &&
              std::ranges::all_of(fields, &c6::AutoArchive::Variable::dirty),
              "all identity variables initialized on their own archive");
        local.accumulated.push_back({1, 51, true});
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
    c.accumulated = {{1, 50, true}};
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
    const Presence p{1, 0, true};
    check(CulturalIdentity::MatchesAccumulation(1, p) && !CulturalIdentity::MatchesAccumulation(2, p) &&
          CulturalIdentity::MatchesRejectionQuery(1, p) && !CulturalIdentity::MatchesRejectionQuery(-1, p) &&
          CulturalIdentity::MatchesRejectionUpdate(1, p) && !CulturalIdentity::MatchesRejectionUpdate(0, p),
          "all three presence searches compare only player ID");
}

void TestForecast() {
    Fixture f;
    auto& w = f.w;
    const auto at = f.a.location;
    const auto forecast = [&](bool assume = false) {
        return CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(w, 0, at, assume);
    };
    const auto identity = [&](Int owner, Int source) {
        return CulturalIdentity::CalculateIdentityPerTurnAtLocation(w, owner, source, at);
    };
    f.a.per_turn_q8 = -1000;
    f.a.assigned_governor_pressure = 8;
    f.a.liberator = 1;
    check(forecast() == 1280 && identity(0, 0) == 0 && !identity(0, -1) && !identity(0, 4),
          "forecast omits city modifiers, assigned pressure, liberator and inactive sources");
    f.players[1].foreign_work_q8 = 31;
    f.players[1].foreign_wonder_q8 = 9;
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
    check(CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == -5120 &&
          CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, true) == 1280,
          "hypothetical owner applies only to the pressure ratio");
    other.cities[0] = nullptr;
    other.w.starting_capital_population = 3;
    check(CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == 1280,
          "vacant plot uses starting population");
    other.players[0].loyal_coast = 1;
    other.players[0].home_continent = 4;
    other.w.rules.maximum = 91;
    other.w.coastal_land = [at](c6::PlotCoord p) { return p == at; };
    other.w.continent = [](c6::PlotCoord) { return 4; };
    check(CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(other.w, 0, at, false) == 91 * 256 &&
          !other.w.at(at), "coastal home forecast returns maximum without creating a city");
}

void TestPlayer() {
    c6::initialization::Player owner;
    owner.id = 17;
    Player p;
    p.met = {1, 3};
    p.excess_score = 9;
    p.ChangeIdentityPerTurnForTradeRouteOrigin(123);
    p.Initialize(owner);
    check(&p.GetPlayer() == &owner && p.id == 17 && p.archive_id == 0x002b0011 &&
          p.GetIdentityPerTurnForDomesticTradeRouteOrigin() == 0, "bind owner, component ID and reset");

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
    p.ChangeIdentityPerTurnForTradeRouteOrigin(128);
    p.ChangeIdentityPerTurnForTradeRouteOrigin(-17);
    p.ChangeMartialLawModifier(-2);
    p.ChangePostCombatLocalLoyalty(3);
    p.ChangePostCombatForeignLoyalty(-4);
    p.ChangeAdditionalGoldenAgePostCombatLoyalty(5);
    p.ChangePostPillageLocalLoyalty(6);
    p.ChangePostPillageForeignLoyalty(-7);
    p.ChangeGetSkipFreeCityStep(-1);
    p.ChangeAlwaysLoyalCoastalHomeContinentCount(-2);
    p.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(11);
    p.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(-12);
    p.ChangeForeignIdentityPerTurnFromNearbyWonders(-13);
    p.ChangeDomesticIdentityPerTurnFromNearbyWonders(14);
    check(p.extra_capital_radius == -11 && p.GetCapitalPressureRadius({}) == 0 &&
          p.GetIdentityPerTurnForDomesticTradeRouteOrigin() == 111 && p.GetMartialLawModifier() == -2,
          "raw signed player adjustments, radius clamped at read");
    check(p.GetPostCombatLocalLoyalty() == 3 && p.GetPostCombatForeignLoyalty() == -4 &&
          p.GetAdditionalGoldenAgePostCombatLoyalty() == 5 && p.GetPostPillageLocalLoyalty() == 6 &&
          p.GetPostPillageForeignLoyalty() == -7, "combat and pillage have independent fields");
    check(!p.GetSkipFreeCityStep() && !p.IsAlwaysLoyalCoastalHomeContinent(), "negative counts disabled");
    p.ChangeGetSkipFreeCityStep(2);
    p.ChangeAlwaysLoyalCoastalHomeContinentCount(3);
    check(p.GetSkipFreeCityStep() && p.IsAlwaysLoyalCoastalHomeContinent(), "positive counts enabled");
    check(p.GetForeignIdentityPerTurnFromNearbyGreatWorks() == 11 &&
          p.GetDomesticIdentityPerTurnFromNearbyGreatWorks() == -12 &&
          p.GetForeignIdentityPerTurnFromNearbyWonders() == -13 &&
          p.GetDomesticIdentityPerTurnFromNearbyWonders() == 14, "separate signed Q8 collection rates");
    p.Reset();
    check(!p.extra_capital_radius && !p.domestic_route_q8 && !p.martial_law_modifier &&
          !p.combat_foreign && !p.combat_local && !p.combat_golden && !p.pillage_foreign &&
          !p.pillage_local && !p.skip_free_city && !p.foreign_work_q8 && !p.domestic_work_q8 &&
          !p.foreign_wonder_q8 && !p.domestic_wonder_q8 && !p.loyal_coast &&
          p.excess_score == 9 && p.met.size() == 2 && p.archive_id == 0x002b0011,
          "only the fourteen player identity variables reset");
    p.ChangeMartialLawModifier(INT32_MAX);
    p.ChangeMartialLawModifier(1);
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && &p.GetPlayer() == &owner && p.GetMartialLawModifier() == INT32_MIN,
          "wrapped modifier and parent survive uninitialization");
}

void TestLiveRoutes() {
    Fixture f;
    c6::trade::Manager routes{f.map};
    c6::trade::CityTrade city{{0, 23}};
    f.w.routes = &routes;
    f.a.trade_city = &city;
    f.a.outgoing_destinations = {0, 0, 0};
    f.players[0].ChangeIdentityPerTurnForTradeRouteOrigin(-75);
    c6::trade::Route home, away, incoming;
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
    c6::trade::CityRouteInfo removed;
    check(routes.graph.RemoveRouteByCityPair(home.origin, home.destination, removed) &&
          f.a.GetIdentityPerTurnFromTradeRoutes(f.w) == 0, "removed route stops contributing");
}

void TestPopulation() {
    Fixture f;
    auto& w = f.w;
    auto& p = f.players[1];
    auto& b = f.b;
    p.capital = &f.c;
    f.c.ChangeExtraIdentityPerTurnPerCitizen(96);
    b.ChangeExtraIdentityPerTurnPerCitizen(64);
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
    b.ChangeLoyaltyFromGreatWorksCitizen(-1);
    check(b.GetLoyaltyFromGreatWorksCitizen() == -1 &&
          b.GetIdentityPressureFromPopulation(w, b.location) == 1024, "negative work bonus ignored");
    b.ChangeLoyaltyFromGreatWorksCitizen(3);
    check(b.GetLoyaltyFromGreatWorksCitizen() == 2, "additive citizens per work");
    b.location.x = 23;
    c6::civics::GameCulture rules;
    c6::civics::PlayerCulture culture{rules};
    p.culture = &culture;
    culture.SetDominantOver(0, true);
    check(b.GetIdentityPressureFromPopulation(w, f.a.location) == 1342,
          "six citizens, dominance, then Q8 distance 179/256");
    w.plot_owner = [](c6::PlotCoord) { return -1; };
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
    std::vector<CityIdentityPressure> rows;
    Int home = 0, away = 0;
    q.VisitPlot(nullptr, home, away, &rows);
    q.VisitPlot(f.map.GetPlot(b.location), home, away, &rows);
    check(home == 0 && away == 512 && rows.size() == 1 &&
          rows.front().GetIdentityPressureTotal() == 512, "foreign details");
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows) == 1280 &&
          rows.size() == 3 && rows[1].source == &f.a && rows[2].source == &b, "append and ratio");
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
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "liberator");
    q.liberator = -1;
    f.a.accumulated = {{1, 0, true}};
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "rejected");
    f.a.accumulated.clear();

    b.owner = 62;
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio() == 5120, "missing difficulty");
    f.players[0].free_city_factor = 0.5f;
    rows.clear();
    check(q.GetLoyaltyPerTurnFromIdentityPressureRatio(&rows, true) == -512 &&
          rows.back().population_q8 == 1280, "free city population scaled for major");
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
    w.continent = [](c6::PlotCoord) { return 3; };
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
          rows.size() == 1 && rows.front().source->owner == 1,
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
    p.martial_law_modifier = 1;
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
    p.domestic_route_q8 = 77;
    check(a.GetIdentityPerTurnFromTradeRoutes(w) == 154, "domestic outgoing routes");
    check(a.GetIdentityPerTurnFromGovernor() == 0, "no governor");
    a.assigned_governor_pressure = 8;
    check(a.GetIdentityPerTurnFromGovernor() == 2048, "assigned governor");
    check(w.rules.GetHappinessIdentityPerTurnChange(c6::Happiness::Content) == 0 &&
          w.rules.GetHappinessIdentityPerTurnChange(c6::Happiness::None) == 0 &&
          w.rules.GetHappinessIdentityPerTurnChange(c6::Happiness::Ecstatic) == 6,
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
    Int reports = 0;
    w.event = [&](const auto&, auto id, auto trend) {
        check(id == 0x312df0f6 && trend == 0, "modifier event");
        ++reports;
    };
    a.ChangeIdentityPerTurnFromModifiers(w, -50);
    a.ChangeIdentityPerTurnFromModifiers(w, 0);
    check(a.GetIdentityPerTurnFromModifiers() == -50 && reports == 2, "modifier and zero event");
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
    p.extra_capital_radius = -11;
    w.rules.capital_max = 10;
    w.rules.capital_min = 2;
    check(p.GetCapitalPressureRadius(w.rules) == 0 &&
          a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 0, "radius clamped");
    p.extra_capital_radius = 0;
    check(a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 1280 &&
          b.GetIdentityPerTurnFromCapitalRadius(w, 1) == 2560, "capital falloff and inner radius");
    p.extra_capital_radius = -5;
    check(a.GetIdentityPerTurnFromCapitalRadius(w, 1) == 512, "minimum at radius");
    w.rules = {};
    Nearby records;
    p.governors = {{}, {&b, false, 1, 2}, {&b, false, 1, 2, 3, 4}, {&b, false, 1, 2, 5, 6}};
    check(a.GovernorPressure(w, p, &records) == 2560 && records.size() == 3 &&
          records[1].amount_q8 == 1536, "first nonzero once modifier");
    check(b.GetIdentityPerTurnFromNearbyGovernors(w, -1, &records) == 1536 &&
          records.size() == 3, "domestic governors at own plot and output cleared");
    p.foreign_work_q8 = 128;
    p.foreign_wonder_q8 = 100;
    b.great_works = 3;
    b.wonders = 2;
    check(a.GreatWorkPressure(w, p, nullptr) == 384 && a.WonderPressure(w, p, nullptr) == 200,
          "per collection rates");
    check(a.GetIdentityPerTurnFromNearbyGreatWorks(w, -1, &records) == 384 &&
          records.size() == 1 && records.front().source == &b, "work record");
    check(a.GetIdentityPerTurnFromNearbyWonders(w, 1, &records) == 200 &&
          records.size() == 1 && records.front().player == 1, "wonder record");
    check(a.CalculateLoyaltyPerTurn(w) == 1280 - 2560 - 384 - 200, "foreign sources subtracted");
    a.accumulated = {{1, 0, true}};
    check(a.GovernorPressure(w, p, nullptr) == 0 && a.GreatWorkPressure(w, p, nullptr) == 384,
          "governor checks rejection at recipient");
    b.accumulated = {{1, 0, true}};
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
    f.players[2].skip_free_city = true;
    check(a.GetPotentialTransferPlayer(w) == 62, "first leader controls skip");
    f.players[1].skip_free_city = true;
    check(a.GetPotentialTransferPlayer(w) == 1, "first tied major");
    f.players[2].foreign_work_q8 = 1;
    f.c.great_works = 1;
    check(a.GetPotentialTransferPlayer(w) == 2, "great work breaks tie");
    f.players[1].foreign_wonder_q8 = 2;
    f.b.wonders = 1;
    check(a.GetPotentialTransferPlayer(w) == 1, "wonder breaks tie");
    f.players[2].governors = {{&f.c, false, 0, 1}};
    check(a.GetPotentialTransferPlayer(w) == 2, "governor breaks tie");
    w.alive = w.alive.first(4);
    f.players[2].skip_free_city = false;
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
    f.players[0].loyal_coast = true;
    f.players[0].home_continent = 3;
    a.coastal = true;
    a.continent = 3;
    check(a.IsAlwaysFullyLoyalAtLocation(w) && a.IsAlwaysFullyLoyal(w), "coastal home continent");
    a.original_owner = 1;
    check(!a.IsAlwaysFullyLoyalAtLocation(w), "captured coastal city");
    a.always_loyal = 1;
    a.cached_level = 22;
    w.loyalty_level = {};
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
    w.loyalty_level = [&](Int loyalty) { order.push_back(2); return loyalty / 256; };
    w.notify = [&](const auto&, auto type) { order.push_back(type); };
    const std::vector<std::uint32_t> warning{1, 0x89de2474, 0x0242e68c, 2, 0x8d5c2ec4};
    a.DoTurnActivate(w);
    check(order == warning && a.cached_level == 30 && a.turns == 6, "fall begins in order");
    order.clear();
    a.DoTurnActivate(w);
    check(order == warning && a.cached_level == 25, "quarter crossed");
    order.clear();
    a.DoTurnActivate(w);
    check(order.size() == 4 && order.back() == 2, "already below quarter");
    order.clear();
    a.ChangeLoyalty(w, 0);
    check(order.empty() && a.GetLastLoyaltyChnage() == -1280, "zero preserves previous delta");
    a.ChangeLoyalty(w, -6000);
    check(a.GetLoyalty() == 0 && a.GetLastLoyaltyChnage() == -6000 &&
          a.GetTransferPlayer() == 62 && order.size() == 2, "zero suppresses trend event");

    Fixture changed;
    changed.a.loyalty_q8 = 40 * 256;
    changed.w.loyalty_level = [&](Int loyalty) {
        check(changed.a.trend == Trend::rising && changed.a.turns == 11,
              "first trend pass before level");
        changed.a.per_turn_q8 = -6 * 256;
        return loyalty;
    };
    changed.a.DoTurnActivate(changed.w);
    check(changed.a.trend == Trend::falling && changed.a.turns == 45 &&
          changed.a.GetLoyalty() == 45 * 256, "second trend pass uses updated sources");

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
        TestTrends();
        TestActivation();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::City::CityIdentityPressure
// XP2 test 0x287ec60
void test_0x287ec60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x287ec60";
}
// XP2 test 0x287eec0
void test_0x287eec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x287eec0";
}
// XP2 test 0x287f070
void test_0x287f070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x287f070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::CulturalIdentity
// XP2 test 0x28777d0
void test_0x28777d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28777d0";
}
// XP2 test 0x20a12f0
void test_0x20a12f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a12f0";
}
// XP2 test 0x27132a0
void test_0x27132a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27132a0";
}
// XP2 test 0x2873560
void test_0x2873560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2873560";
}
// XP2 test 0x2877ee0
void test_0x2877ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2877ee0";
}
// XP2 test 0x2877f70
void test_0x2877f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2877f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CulturalIdentity
// XP2 test 0x2b341e0
void test_0x2b341e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b341e0";
}
// XP2 test 0x2a6c060
void test_0x2a6c060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a6c060";
}
#endif // XP2 scaffold
