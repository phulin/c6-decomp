#include "c6/governors.hpp"

#include "c6/city_yield.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/relations.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::governors;
namespace py = c6::plot_yield;
namespace identity = c6::identity;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

constexpr Int educator = 5, librarian = 30, science = 3, culture = 4;
constexpr CityID home{0, 65536}, second{0, 131073}, foreign{1, 65536}, minor{2, 65536};
constexpr Hash changed = 0xcb6c9e05, points = 0xda3ef23d, blocking = 1;
constexpr Hash promoted = 2, appointed = 3, assigned = 4, established = 5, removed = 6;
constexpr Hash idle = 0x22508f03, yield = 0xef1e2348;

Rules definitions() {
    Rules r;
    r.governors.resize(8);
    r.promotions.resize(48);
    for (Int i = 0; i < 8; ++i) {
        auto& d = r.governors[i];
        d.collection_index = i;
        d.hash = 1000 + i;
        d.promotions = {6*i, 6*i + 1, 6*i + 2};
        r.promotions[6*i].base = true;
        r.promotions[6*i + 1].prerequisites = {6*i};
    }
    r.governors[0].transition_strength = 150;
    r.governors[1].city_state = true;
    r.governors[7].foreign_major = true;
    r.governors[educator].name = "Pingala";
    r.governors[educator].hash = 3212767829u;
    r.modifiers = {{librarian, AdjustCityYieldModifier{{science}, {15}}},
                   {librarian, AdjustCityYieldModifier{{culture}, {15}}}};
    return r;
}

void TestGovernorDefinitions() {
    Rules r;
    check(!r.At(0), "empty governor collection");
    r = definitions();
    check(r.At(0) == &r.governors.front() && r.At(7) == &r.governors.back() &&
          !r.At(8) && !r.At(0xffffffffu) && !r.At(3212767829u), "ordinal lookup excludes hashes");
    auto& d = r.governors[educator];
    check(d.GetCollectionIndex() == educator && d.GetTypeHash() == 3212767829u &&
          d.GetTypeHash() == d.GetGovernorTypeHash(), "governor ordinal and shared type hash");
    check(!d.IsAssignCityState() && r.At(1)->IsAssignCityState(), "city-state assignment flag");
    d.pressure = -17;
    d.transition_strength = std::numeric_limits<Int>::min();
    check(d.GetIdentityPressure() == -17 && d.GetTransitionStrength() == std::numeric_limits<Int>::min(),
          "signed governor pressure and strength");
    d.short_title = "LOC_SHORT";
    d.title = "LOC_TITLE";
    check(d.GetShortTitle() == d.short_title.c_str() && d.GetTitle() == d.title.c_str(),
          "title keys borrow distinct definition strings");
    check(!d.GetTraitType() && d.GetTraitTypeHash() == 0, "absent governor trait");
    d.trait_type = "";
    check(d.GetTraitType() && !*d.GetTraitType(), "present empty governor trait");
    d.trait_type = "TRAIT_TEST";
    d.trait = 0xf1234567u;
    check(d.GetTraitType() == d.trait_type->c_str() && d.GetTraitTypeHash() == 0xf1234567u,
          "governor trait string and stored hash");
    const auto& promotions = d.GetPromotionCollection();
    d.promotions = {7, 2, 7};
    check(&promotions == &d.promotions && promotions == std::vector<Int>{7, 2, 7},
          "promotion reference retains order and duplicates");
}

struct Fixture {
    c6::Map map{44, 26, true, false};
    c6::City capital{1, 0}, town{1, 0}, rival{1, 0}, state{1, 0};
    identity::CulturalIdentity a{capital, 0, {20, 12}}, b{town, 0, {21, 12}},
        c{rival, 1, {22, 12}}, d{state, 2, {23, 12}};
    identity::Player players[3]{{.id=0, .met={1, 2}}, {.id=1}, {.id=2, .major=false, .minor=true}};
    const identity::CulturalIdentity* cities[4]{&a, &b, &c, &d};
    identity::Context w{.map=&map, .alive=players, .cities=cities};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules plots{map, defs};
    py::Player owner;
    c6::CityCitizens citizens;
    c6::CityBuildings buildings;
    c6::CityBuildQueue queue;
    py::CityState local{home, 502, &buildings};
    c6::CityYields yields{capital, citizens, queue, plots, local};
    Site sites[4]{{home.id, a, &yields}, {second.id, b}, {foreign.id, c}, {minor.id, d}};
    Rules r = definitions();
    Governors m{players[0], w, r, sites};
    std::vector<Hash> order;
    std::vector<Int> payload;

    Fixture() {
        d.city_state = true;
        plots.players.slots[0] = {0, &owner};
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        yields.effects[science].change = 2;
        yields.effects[culture].change = 1;
        w.rules.max_loyalty = 0;
        m.events.report = [&](Hash event, Int, Int arg, Int, CityID) {
            order.push_back(event);
            payload.push_back(arg);
        };
        m.events.notify = [&](Hash event, Int, CityID) { order.push_back(event); };
        m.events.update_blocking = [&] { order.push_back(blocking); };
        m.events.signal = [&](Signal s, const Instance& g, Site* site, Int promotion) {
            switch (s) {
            case Signal::promoted:
                check(g.HasPromotion(promotion), "signal sees promotion");
                order.push_back(promoted);
                break;
            case Signal::appointed:
                check(g.GetNumTitles() > 0, "appointment follows base promotion");
                order.push_back(appointed);
                break;
            case Signal::assigned:
                check(site && site->key() == g.assigned, "assigned city visible");
                order.push_back(assigned);
                break;
            case Signal::established:
                check(g.established && site, "established bit before signal");
                order.push_back(established);
                break;
            case Signal::removed:
                check(!g.established && site && g.assigned == site->key(), "remove before clear");
                order.push_back(removed);
                break;
            }
        };
    }

    void expect(std::vector<Hash> expected, const char* message) {
        check(order == expected, message);
        order.clear();
        payload.clear();
    }
};

void TestCapture() {
    // Linux native-3 observations. The city inputs and the civic grant are external.
    Fixture f;
    auto& m = f.m;
    auto checkpoint = [&](Int grant, bool hired, Int turn, Int s, Int c) {
        const auto* g = m.GetGovernor(educator);
        check(m.maximum == 48 && m.points == grant && !m.considered &&
            m.GetGovernorPointsSpent() == Int(hired) && (g != nullptr) == hired, "title fields");
        const bool active = turn >= 5;
        check(!g || (g->id == 65536 && g->type == educator && g->GetNumTitles() == 1 &&
            g->GetIdentityPressure() == 8 && g->established == active &&
            g->GetTurnsOnSite(home) == std::min(turn, 5)), "captured governor fields");
        check(f.yields.effects[science].modifier_percent == (active ? 15 : 0) &&
            f.yields.effects[culture].modifier_percent == (active ? 15 : 0) &&
            f.yields.GetYield(science) == s && f.yields.GetYield(culture) == c &&
            f.a.GetLoyalty() == 25600, "captured city fields");
    };
    checkpoint(0, false, 0, 640, 332);
    check(!m.AppointGovernor(educator), "no points");
    check(AdjustPlayerGovernorPoints{1}.Apply(m), "title grant effect");
    f.expect({blocking, 0x77af5297, blocking, points}, "grant order");
    checkpoint(1, false, 0, 640, 332);
    check(m.CanAppointGovernor(educator) && m.AppointGovernor(educator), "appointment");
    f.expect({changed, promoted, 0x8c6b2399, 0x69356374, appointed, idle, blocking}, "appointment order");
    checkpoint(1, true, 0, 640, 332);
    check(!f.a.assigned_governor_pressure && m.HaveIdleGovernors(), "idle");
    check(m.CanAssignGovernor(educator, home), "eligible");
    m.AssignGovernor(educator, home);
    f.expect({assigned, 0xcf9c73f1}, "assignment order");
    checkpoint(1, true, 0, 640, 332);
    check(f.a.GetIdentityPerTurnFromGovernor() == 2048 && f.a.trend == identity::Trend::rising &&
        !f.yields.established_governor_titles && !m.HaveIdleGovernors(), "immediate loyalty");
    for (Int round = 1; round <= 8; ++round) {
        if (round == 8) f.capital.ChangePopulation(1);
        m.DoTurn();
        if (round == 5) {
            check(f.payload == std::vector<Int>{science, culture, educator, educator}, "modifier order");
            f.expect({established, yield, yield, 0xdb0807b6, 0x348a9494, changed}, "establishment order");
        } else f.expect({changed}, "ordinary turn");
        checkpoint(1, true, round, round < 5 ? 640 : round < 8 ? 736 : 883,
                   round < 5 ? 332 : round < 8 ? 381 : 470);
    }
    check(f.yields.established_governor_titles == 1, "established title count");
    m.RemoveGovernorFromCity(f.sites[0]);
    f.expect({removed, yield, yield, 0xfcfe6900, 0x8713648f, idle, blocking, changed}, "removal order");
    check(f.yields.GetYield(science) == 768 && f.yields.GetYield(culture) == 409 &&
        !f.a.assigned_governor_pressure && !f.yields.established_governor_titles,
        "remove undoes both yield effects and pressure");
}

void TestGovernorComponent() {
    Fixture f;
    c6::components::PlayerManager manager;
    auto& owner = manager.roster[0];
    check(!Governors::Get(manager, 0) && !Governors::Edit(manager, 0), "unregistered manager");
    Governors::Register(manager, "Governors", [&] { return std::make_unique<GovernorComponent>(f.m); });
    check(manager.governors_index == 0 && manager.entries[0].name == "Governors", "registered index");
    owner.AddComponent(manager.entries[0].create());
    check(Governors::Get(manager, 0) == &f.m && Governors::Get(manager, owner) == &f.m &&
          Governors::Get(manager, &owner) == &f.m && !Governors::Get(manager, 1), "read live governor slot");
    check(Governors::Edit(manager, 0) == &f.m && Governors::Edit(manager, owner) == &f.m &&
          Governors::Edit(manager, &owner) == &f.m, "edit same slot");
    Governors::Edit(manager, &owner)->points = 7;
    check(Governors::Get(manager, 0)->points == 7, "changes visible through const access");
    owner.EditComponentByIndex(0)->ResetPlayer();
    check(!f.m.points, "player lifecycle reaches live manager");
    owner.Clear();
    check(!Governors::Get(manager, &owner) && !Governors::Edit(manager, owner), "slot released");
}

void TestManager() {
    Fixture f;
    auto& m = f.m;
    m.points = 3;
    m.target = 4;
    m.favor = -8;
    m.considered = true;
    m.aware = {2};
    m.society = 2;
    auto& g = *m.Add();
    g.assigned = home;
    g.pressure = 5;
    m.sync();
    m.Uninitialize();
    check(&m.GetGovernors() == &m.instances && m.GetNumGovernors() == 1 &&
          m.begin() != m.end() && &m.begin()->second == &g && m.GetGovernorPoints() == 3 &&
          m.GetTargetGovernor() == 4 && m.GetDiplomaticFavor() == -8 && m.HasTitleBeenConsidered(),
          "uninitialize preserves manager, roster and title flags");
    check(m.EditAssignedGovernor(f.sites[0]) == &g && !m.EditAssignedGovernor(f.sites[2]) &&
          f.a.assigned_governor_pressure == 5, "mutable lookup includes owner and city ID");
    f.r.promotions.resize(39);
    m.Initialize();
    check(m.begin() == m.end() && !m.GetNumGovernors() && !m.GetGovernorPoints() &&
          m.GetTargetGovernor() == -1 && !m.GetDiplomaticFavor() && !m.HasTitleBeenConsidered() &&
          m.maximum == 39 && !f.a.assigned_governor_pressure && f.players[0].governors.empty() &&
          m.GetSecretSociety() == 2 && m.IsAwareOfSecretSociety(2) && !m.IsAwareOfSecretSociety(0),
          "reset clears title state and pressure and retains the external society inputs");
}

void TestTitles() {
    Fixture f;
    auto& m = f.m;
    m.SetTitleConsidered(true);
    m.player.major = false;
    m.ChangeGovernorPoints(4);
    check(m.points == 0 && m.considered, "minor grant ignored");
    f.expect({blocking}, "minor no report");
    m.player.major = true;
    m.ChangeGovernorPoints(0);
    m.ChangeGovernorPoints(-9);
    check(m.considered && m.points == 0 && f.payload == std::vector<Int>{0, -9}, "nonpositive");
    f.expect({points, points}, "signed reports");
    check(AdjustPlayerGovernorPoints{2}.Apply(m) && AdjustPlayerGovernorPoints{2}.Remove(m) &&
        m.points == 2 && f.payload == std::vector<Int>{2, -2}, "removing positive grant only reports");
    check(m.AppointmentExpired(false) && !m.AppointmentExpired(true), "human unspent decision");
    m.SetTitleConsidered(true);
    check(m.AppointmentExpired(true), "considered title expires");
    m.ChangeGovernorPoints(73);
    check(!m.considered && m.points == 48 && m.maximum == 48, "cap");
    m.ChangeGovernorPoints(std::numeric_limits<Int>::max());
    check(m.points == std::numeric_limits<Int>::min() + 47, "wrap before cap");
    m.points = 4;
    check(m.CanEverAppointGovernor(-1) && !m.AppointGovernor(-1), "missing definition");
    f.r.governors[1].trait = 98;
    f.r.replacements = {{0, 1}};
    check(!m.CanAppointGovernor(1) && m.CanAppointGovernor(0), "base available");
    m.traits = {98};
    check(m.CanEverAppointGovernor(1) && !m.CanEverAppointGovernor(0), "trait replacement");
    f.r.governors[1].societies = {4};
    check(!m.CanEverAppointGovernor(1), "awareness");
    m.aware = {4};
    m.society = 5;
    check(!m.CanEverAppointGovernor(1), "different society");
    m.society = 4;
    m.target = 1;
    m.favor = 3;
    Int favor = 0;
    m.events.change_favor = [&](Int n, bool flag) { check(flag, "favor flag"); favor += n; };
    check(m.AppointGovernor(1) && favor == 6 && m.HasGovernor(1) && !m.AppointGovernor(1),
        "base promotion and appointment favor");
    auto* g = m.EditGovernor(1);
    check(g && g == m.GetGovernor(1) && !m.EditGovernor(8), "type lookup");
    check(m.CanPromote() && m.CanPromoteGovernor(1) && !m.CanPromoteGovernor(2), "promotion lookup");
    check(!m.CanEarnPromotion(nullptr, 7) && !m.CanEarnPromotion(g, 6) &&
        !m.CanEarnPromotion(g, 8) && !m.CanEarnPromotion(1, 1), "held, empty prereq or wrong governor");
    f.r.promotions[7].prerequisites = {8, 6};
    f.r.promotions[7].earliest_eras = {1, 2};
    m.era = 1;
    check(!m.CanEarnPromotion(1, 7), "earliest era");
    m.era = 2;
    check(m.CanEarnPromotion(g, 7) && m.PromoteGovernor(1, 7) && !m.PromoteGovernor(1, 7) &&
        !m.PromoteGovernor(-1, 7) && !m.PromoteGovernor(1, -1) && favor == 9 &&
        m.GetGovernorPointsSpent() == 2, "any prerequisite and duplicate rejection");
    f.order.clear();
    f.r.max_appointments = 1;
    check(m.CanAppoint(), "inclusive appointment limit");
    m.HandleGovernorTitleMessaging();
    f.expect({blocking, 0x66b458a0, blocking}, "both");
    f.r.max_appointments = 0;
    check(!m.CanAppoint(), "over limit");
    m.HandleGovernorTitleMessaging();
    f.expect({blocking, 0xe713cfb6}, "promotion only");
    m.maximum = 2;
    check(!m.CanPromote(), "spent cap");
    m.HandleGovernorTitleMessaging();
    f.expect({blocking}, "neither");
    m.Reset();
    m.cities = {};
    m.points = 1;
    m.HandleGovernorTitleMessaging();
    f.expect({blocking}, "no spare city");
}

void TestInstance() {
    Rules rules;
    rules.promotions.resize(3);
    Instance g(rules);
    check(g.GetID() == 0xffffffffu && g.GetOwner() == -1 && g.GetType() == -1 &&
          g.GetName().empty() && g.GetAssignedCityID() == unassigned &&
          !g.IsEstablished() && !g.IsGovernCityState() && !g.CanAssignToMajorCiv() &&
          g.promotions == std::vector<std::uint8_t>(3) && g.promotion_count == 3 &&
          !g.GetIdentityPressure() &&
          !g.GetAlliancePoints() && !g.GetPreventStructuralDamage() && g.grievances.empty(),
          "constructor initializes the roster and clears flags");
    g.SetID(0xffff0003u);
    g.SetOwner(42);
    g.SetType(6);
    std::string name = "Governor";
    g.SetName(name);
    name.clear();
    g.SetGovernCityState(true);
    g.SetAssignToMajorCiv(true);
    check(g.GetComponentID() == CityID{42, 0xffff0003u} && g.GetType() == 6 &&
          g.GetName() == "Governor" && g.IsGovernCityState() && g.CanAssignToMajorCiv(),
          "full recycled ID and independently stored name and flags");
    g.SetAssignedCityID(home);
    g.turns[home] = 4;
    g.SetPromotion(0);
    g.SetPromotion(2);
    g.AddModifiedGrievancePoints(5, 3);
    g.ChangeAlliancePoints(11);
    g.ChangePreventStructuralDamage(1);
    {
        Instance copy(g);
        check(copy.GetComponentID() == g.GetComponentID() && copy.GetName() == g.GetName() &&
              copy.assigned == home && copy.turns == g.turns && copy.promotions == g.promotions &&
              copy.grievances == g.grievances && copy.GetAlliancePoints() == 11 &&
              copy.GetPreventStructuralDamage(), "copy owns all governor state");
        copy.SetName("Replacement");
        copy.ResetTurnsOnSite(home);
        copy.SetPromotion(1);
        copy.RemoveModifiedGrievancePoints(5, 3);
    }
    check(g.GetName() == "Governor" && g.GetTurnsOnSite(home) == 4 && !g.HasPromotion(1) &&
          g.GetModifiedGrievancePointsCalculated(3) == 5, "destroying an edited copy preserves source");
    rules.promotions.resize(2);
    g.Initialize(rules);
    check(g.promotions == std::vector<std::uint8_t>(2) && g.promotion_count == 2 && g.grievances.empty() &&
          g.GetOwner() == 42 && g.assigned == home && g.GetTurnsOnSite(home) == 4 &&
          g.GetAlliancePoints() == 11 && g.GetPreventStructuralDamage(),
          "reinitialization resets only promotion and grievance vectors");
    g.SetPromotion(1);
    g.AddModifiedGrievancePoints(9, 4);
    g.Uninitialize();
    check(g.turns.empty() && g.promotions.empty() && g.grievances.empty() &&
          g.promotion_count == 2 && g.GetOwner() == 42 && g.assigned == home && g.GetAlliancePoints() == 11,
          "uninitialization clears site and modifier collections but retains scalars");
    g.SetGovernCityState(false);
    g.SetAssignToMajorCiv(false);
    check(!g.IsGovernCityState() && !g.CanAssignToMajorCiv(), "clear both assignment permissions");
}

void TestAlliance() {
    Fixture f;
    auto& g = *f.m.Add();
    constexpr auto max = std::numeric_limits<Int>::max();
    g.ChangeAlliancePoints(max);
    AdjustGovernorAlliancePoints effect;
    check(effect.Initialize(511) && effect.amount == 1 && effect.Apply(f.m, g) &&
          g.GetAlliancePoints() == std::numeric_limits<Int>::min() &&
          effect.Remove(f.m, g) && g.GetAlliancePoints() == max, "signed alliance point wrapping");
    check(effect.Initialize(-257) && effect.amount == -2 && effect.Apply(f.m, g) &&
          g.GetAlliancePoints() == max - 2 && effect.Remove(f.m, g) && g.GetAlliancePoints() == max,
          "negative Q8 alliance adjustment");
    check(effect.Initialize({}) && !effect.amount && f.order.empty(), "zero default and silent edits");
}

void TestGrievances() {
    Fixture f;
    auto& g = *f.m.Add();
    AdjustGovernorGrievenceScore effect;
    check(effect.Initialize(-257, 767) && effect.score == -2 && effect.turns == 2 &&
          effect.Apply(f.m, g), "signed score and turn interval");
    g.AddModifiedGrievancePoints(5, 2);
    g.AddModifiedGrievancePoints(-2, 2);
    g.AddModifiedGrievancePoints(-2, -3);
    check(g.GetModifiedGrievancePointsCalculated(1) == 0 &&
          g.GetModifiedGrievancePointsCalculated(2) == 1 &&
          g.GetModifiedGrievancePointsCalculated(-3) == -2 &&
          g.GetModifiedGrievancePointsCalculated(0) == -1, "all divisible intervals contribute");
    check(effect.Remove(f.m, g) &&
          g.grievances == std::vector<std::pair<Int, Int>>{{5, 2}, {-2, -3}},
          "drop all exact matches, retain partial matches in order");
    g.RemoveModifiedGrievancePoints(5, 1);
    check(g.GetModifiedGrievancePointsCalculated(6) == 3, "missing pair leaves vector unchanged");
    g.AddModifiedGrievancePoints(std::numeric_limits<Int>::max(), 2);
    check(g.GetModifiedGrievancePointsCalculated(2) == std::numeric_limits<Int>::min() + 4,
          "grievance total wraps");
    check(effect.Initialize({}, {}) && !effect.score && !effect.turns && effect.Apply(f.m, g),
          "default zero interval accepted on application");
    bool rejected = false;
    try {
        (void)g.GetModifiedGrievancePointsCalculated(3);
    } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && effect.Remove(f.m, g), "invalid interval only faults during calculation");
    g.AddModifiedGrievancePoints(2, -1);
    rejected = false;
    try {
        (void)g.GetModifiedGrievancePointsCalculated(std::numeric_limits<Int>::min());
    } catch (const std::overflow_error&) { rejected = true; }
    check(rejected && f.order.empty(), "unrepresentable signed quotient and silent edits");
}

void TestPrevention() {
    Fixture f;
    auto& g = *f.m.Add();
    AdjustPreventStructuralDamage enable, disable;
    check(enable.Initialize(true) && enable.prevent && disable.Initialize({}) && !disable.prevent,
          "optional structural protection");
    check(disable.Apply(f.m, g) && !g.GetPreventStructuralDamage() && g.prevent_structural_damage == -1 &&
          enable.Apply(f.m, g) && !g.GetPreventStructuralDamage() &&
          enable.Apply(f.m, g) && g.GetPreventStructuralDamage(), "strictly positive protection count");
    check(enable.Remove(f.m, g) && !g.GetPreventStructuralDamage() &&
          disable.Remove(f.m, g) && g.GetPreventStructuralDamage() &&
          enable.Remove(f.m, g) && !g.prevent_structural_damage, "reverse both protection effects");
    g.ChangePreventStructuralDamage(std::numeric_limits<Int>::max());
    g.ChangePreventStructuralDamage(1);
    check(!g.GetPreventStructuralDamage() && f.order.empty(), "protection count wraps without reports");
}

void TestSlots() {
    Fixture f;
    auto& m = f.m;
    m.AddBlock();
    check(m.capacity == 8 && m.free_slots.size() == 8, "native block width");
    std::swap(m.free_slots[0], m.free_slots[1]);
    auto* first = m.Add();
    auto* next = m.Add();
    check(first->id == 65537 && next->id == 131072 && &m.instances.begin()->second == next,
        "slot order independent of generation");
    first->type = 1;
    next->type = 2;
    first->SetPromotion(7);
    check(first->HasPromotion(7) && !next->HasPromotion(7) && first->GetNumTitles() == 1,
        "promotion vector belongs to instance");
    m.DoTurn();
    check(f.payload == std::vector<Int>{2, 1}, "activation in slot order");
    m.indefinite = m.points = m.favor = m.target = 5;
    m.considered = true;
    m.Reset();
    check(m.capacity == 8 && !m.generation && m.free_slots.front() == 0 && m.free_slots.back() == 7 &&
        m.instances.empty() && m.points == 0 && m.maximum == 48 && !m.considered &&
        m.target == -1 && !m.indefinite && !m.favor, "reset retains available blocks");
    m.capacity = 65536;
    m.free_slots.clear();
    check(!m.Add(), "16-bit slot exhaustion");
}

void TestSites() {
    Fixture f;
    auto& m = f.m;
    m.points = 4;
    check(m.AppointGovernor(0) && m.AppointGovernor(1) && m.AppointGovernor(7), "three governors");
    auto* g = m.EditGovernor(0);
    auto* envoy = m.EditGovernor(1);
    auto* other = m.EditGovernor(7);
    f.order.clear();
    f.sites[0].revealed = false;
    m.AssignGovernor(0, home);
    m.AssignGovernor(0, unassigned);
    m.AssignGovernor(-1, second);
    m.AssignGovernor(g, nullptr);
    m.AssignGovernor(nullptr, &f.sites[0]);
    check(!m.CanAssignGovernor(0, home) && !m.CanAssignGovernor(g, &f.sites[2]) &&
        !m.CanAssignGovernor(0, CityID{0, 54}) && !m.CanAssignGovernor(3, second) &&
        !m.CanAssignGovernor(7, minor) && !m.CanAssignGovernor(1, minor), "rejection predicates");
    check(g->assigned == unassigned && g->turns.empty(), "rejected assignment unchanged");
    f.expect({}, "rejected assignment silent");
    f.sites[0].revealed = true;
    f.r.governors[0].cannot_assign = true;
    check(!m.CanAssignGovernor(0, home), "mode disabled");
    f.r.governors[0].cannot_assign = false;
    f.sites[3].can_give_tokens = true;
    f.sites[3].can_receive_influence = true;
    check(m.CanAssignGovernor(1, minor) && m.CanAssignGovernor(other, &f.sites[2]), "foreign targets");
    f.sites[3].at_war = f.sites[2].at_war = true;
    check(!m.CanAssignGovernor(1, minor) && !m.CanAssignGovernor(7, foreign), "at war");
    f.sites[3].at_war = f.sites[2].at_war = false;
    m.player.met.clear();
    check(!m.CanAssignGovernor(1, minor) && m.CanAssignGovernor(7, foreign), "meeting gate");
    m.player.met = {2};
    m.AssignGovernor(g, &f.sites[0]);
    m.AssignGovernor(7, second);
    check(m.HaveIdleGovernors(), "city-state capacity");
    f.sites[3].can_receive_influence = false;
    check(!m.HaveIdleGovernors(), "no eligible minors");
    m.AssignGovernor(envoy, &f.sites[3]);
    check(!f.d.assigned_governor_pressure && envoy->GetAssignedCity(m) == &f.sites[3] &&
        m.GetAssignedGovernor(minor) == envoy && m.GetAssignedGovernor(f.sites[0]) == g &&
        !m.GetAssignedGovernor(foreign), "owner and city ID both significant");
    f.order.clear();
    m.AssignGovernor(0, home);
    f.expect({}, "same city");
    g->turns[second] = 3;
    m.AssignGovernor(0, second);
    f.expect({removed, idle, blocking, changed, 0xa29292b2, removed, idle, blocking, changed,
        established, 0xdb0807b6, 0x348a9494, assigned, 0xcf9c73f1}, "displacement and return");
    check(g->established && !other->GetAssignedCity(m) && !f.a.assigned_governor_pressure &&
        f.b.assigned_governor_pressure == 8, "assignment projections");
    m.UnassignGovernor(*g, false, false);
    f.expect({removed, 0xef16ea65, idle, blocking, changed}, "ordinary release");
    check(!g->established && g->assigned == unassigned && g->GetTurnsOnSite(second) == 3,
        "retained site time");
}

void TestAssignmentReasons() {
    Fixture f;
    auto& m = f.m;
    m.points = 3;
    check(m.AppointGovernor(1) && m.AppointGovernor(7), "eligible governors");
    auto& g = *m.EditGovernor(1);
    auto& visitor = *m.EditGovernor(7);
    check(g.GetOwner() == 0 && g.IsGovernCityState() && !g.CanAssignToMajorCiv() &&
          !visitor.IsGovernCityState() && visitor.CanAssignToMajorCiv(), "assignment permissions");
    check(g.GetDefinition(f.r) == &f.r.governors[1] && !Instance{}.GetDefinition(f.r) &&
          g.GetDefinition(f.r)->GetGovernorTypeHash() == 1001, "governor type and hash");
    check(f.r.FindGovernor(1) == &f.r.governors[1] && f.r.FindGovernor(1001) == &f.r.governors[1] &&
          !f.r.FindGovernor(45), "ordinal first, then hash lookup");
    Instance by_hash;
    by_hash.type = 1001;
    check(!by_hash.GetDefinition(f.r) && m.CanAssignGovernor(&by_hash,&f.sites[0]),
          "assignment finds hash even when ordinal lookup fails");
    const GovernorCannotAssign block{1001, true};
    check(block.GetGovernorTypeHash() == 1001 && block.IsCannotAssign(), "restriction row");
    f.r.assignment_rules = {std::nullopt, GovernorCannotAssign{1000,true}, block,
                            GovernorCannotAssign{1001,false}};
    constexpr Hash reason = 0x87150719;
    AssignmentReasons out{{1,"keep"}};
    f.sites[3].revealed = false;
    f.order.clear();
    check(!m.CanAssignGovernor(-1, minor, &out) && !m.CanAssignGovernor(1, unassigned, &out) &&
          !m.CanAssignGovernor(1, CityID{2, 123}, &out) && !m.CanAssignGovernor(2, minor, &out) &&
          !m.CanAssignGovernor(nullptr, &f.sites[3], &out) &&
          !m.CanAssignGovernor(&g, nullptr, &out) && !m.CanAssignGovernor(1, minor, &out) &&
          !out.contains(reason), "early rejections leave output untouched");
    f.r.assignment_rules[2].reset();
    g.neutralized = 1;
    check(!m.CanAssignGovernor(1, minor, &out) && !out.contains(reason), "neutralized precedes reveal");
    g.neutralized = 0;
    check(!m.CanAssignGovernor(1, minor, &out) &&
          out.at(reason) == "LOC_GOVERNOR_CANNOT_ASSIGN_TO_UNREVEALED_CITY", "unrevealed reason");
    f.sites[3].revealed = true;
    f.sites[3].at_war = true;
    check(!m.CanAssignGovernor(&g, &f.sites[3], &out) &&
          out.at(reason) == "LOC_GOVERNOR_CANNOT_ASSIGN_TO_UNREVEALED_CITY", "ineligible before war");
    f.sites[3].can_give_tokens = true;
    check(!m.CanAssignGovernor(&g, &f.sites[3], &out) &&
          out.at(reason) == "LOC_DIPLOMACY_AT_WAR_WITH_CS", "minor at war");
    f.sites[2].at_war = true;
    check(!m.CanAssignGovernor(7, foreign, &out) &&
          out.at(reason) == "LOC_DIPLOMACY_AT_WAR_WITH_CIVILIZATION" &&
          m.CanAssignGovernor(1, home, &out) && out.at(1) == "keep" && out.size() == 2,
          "major at war and unrelated output");
    g.SetAssignedCityID(minor);
    check(g.GetAssignedCityID() == minor && g.EditAssignedCity(m) == &f.sites[3] &&
          !m.CanAssignGovernor(1, minor, &out) && out.at(reason) == "LOC_DIPLOMACY_AT_WAR_WITH_CIVILIZATION",
          "same assignment precedes war");
    g.ClearAssignedCityID();
    check(g.GetAssignedCityID() == unassigned && !g.EditAssignedCity(m), "clear component");
    g.ResetTurnsOnSite(unassigned);
    g.ResetTurnsOnSite(home);
    check(g.turns.size() == 1 && g.turns.at(home) == 0, "valid empty site stored");
    g.turns[home] = 5;
    g.ResetTurnsOnSite(home);
    check(!g.GetTurnsOnSite(home) && m.GetBaseTurnsUntilEstablished() == 5, "reset existing site");
    f.expect({}, "queries and raw assignment writes have no reports");
}

void TestEnvoys() {
    namespace inf = c6::influence;
    Fixture f;
    auto& m = f.m;
    c6::diplomacy::DiplomaticRelations relations(3);
    c6::diplomacy::PlayerDiplomacy diplomacy[3];
    c6::dismissal_commands::Player levy[3];
    inf::PlayerInfluence influence[3];
    inf::EnvoyOrders orders(relations);
    for (Int i = 0; i < 3; ++i) {
        diplomacy[i].player = i;
        relations.players[i] = &diplomacy[i];
        levy[i].level = inf::CivilizationLevel{i != 2, i == 2};
        orders.players.emplace(i, inf::EnvoyPlayer{influence[i], levy[i],
            i == 2 ? inf::Kind::minor : inf::Kind::major});
        orders.alive.push_back(i);
    }
    c6::visibility::Instance sight;
    sight.Initialize(nullptr, 0, 44, 26, true, false);
    m.visibility = &sight;
    m.envoys = &orders;
    m.points = 2;
    check(m.AppointGovernor(1), "appoint envoy");
    auto& g = *m.EditGovernor(1);
    AssignmentReasons reasons;
    check(!m.CanAssignGovernor(1, minor, &reasons) && reasons.contains(0x87150719), "live visibility");
    sight.SetGroupRevealed(c6::visibility::combined, f.map.GetPlotIndex(23,12), true);
    check(!m.CanAssignGovernor(1, minor), "live relations supersede static contact");
    relations.SetHasMet(0, 2, 1);
    auto& target = orders.players.at(2);
    target.blocked_from.set(0);
    check(!m.CanAssignGovernor(1, minor), "influence blocked");
    target.blocked_from.reset(0);
    auto& war = relations.war_types.at(relations.index(0, 2));
    war = 3;
    check(!m.CanAssignGovernor(1, minor, &reasons) &&
          reasons.at(0x87150719) == "LOC_DIPLOMACY_AT_WAR_WITH_CS", "live war");
    war = -1;
    GovernorAdjustCityTokensGranted tokens;
    GovernorAdjustCityTokensGrantedModifier extra;
    GovernorAdjustCityCopyLuxuriesForImport luxuries;
    GovernorAdjustCityCopyStrategicsForImport strategics;
    check(tokens.Initialize({}) && !tokens.amount && tokens.Initialize(767) && tokens.amount == 2 &&
          extra.Initialize({}) && !extra.percent && extra.Initialize(50*256+1) && extra.percent == 50 &&
          luxuries.Initialize() && strategics.Initialize(), "influence arguments");
    check(tokens.Apply(m,g) && extra.Apply(m,g) && luxuries.Apply(m,g) && strategics.Apply(m,g) &&
          !orders.GetTokensReceived(2,0) && !target.copy_luxuries[0] && !target.copy_strategics[0],
          "unassigned is a successful no-op");
    check(m.CanAssignGovernor(1, minor), "revealed contacted city state");
    m.AssignGovernor(1, minor);
    check(tokens.Apply(m,g) && orders.GetVirtualTokensReceived(2,0) == 2 &&
          extra.Apply(m,g) && orders.GetTokensReceived(2,0) == 3 && orders.GetSuzerain(2) == 0 &&
          luxuries.Apply(m,g) && strategics.Apply(m,g) &&
          target.copy_luxuries[0] == 1 && orders.GetCopyStrategicsCount(2,0) == 1,
          "virtual tokens cross suzerain threshold and copy counters use recipient first");
    target.blocked_from.set(0);
    check(tokens.Remove(m,g) && extra.Remove(m,g) && luxuries.Remove(m,g) && strategics.Remove(m,g) &&
          orders.GetTokensReceived(2,0) == 3 && target.copy_luxuries[0] && target.copy_strategics[0],
          "removal rechecks influence");
    target.blocked_from.reset(0);
    check(extra.Remove(m,g) && orders.GetSuzerain(2) == -1 && tokens.Remove(m,g) &&
          luxuries.Remove(m,g) && strategics.Remove(m,g) && !orders.GetTokensReceived(2,0) &&
          !target.copy_luxuries[0] && !target.copy_strategics[0], "remove individual effects");
    f.r.modifiers = {{6,tokens}, {7,extra}, {6,luxuries}, {7,strategics}};
    g.SetEstablished(m,true);
    check(orders.GetTokensReceived(2,0) == 2 && target.copy_luxuries[0] == 1 &&
          m.PromoteGovernor(1,7) && orders.GetSuzerain(2) == 0 && target.copy_strategics[0] == 1,
          "establishment then promotion on live city-state");
    m.UnassignGovernor(g,true,false);
    check(!orders.GetTokensReceived(2,0) && orders.GetSuzerain(2) == -1 &&
          !target.copy_luxuries[0] && !target.copy_strategics[0], "unassign revokes before clearing city");
}

void TestTurns() {
    Fixture f;
    auto& m = f.m;
    m.points = 2;
    check(m.AppointGovernor(0) && m.AppointGovernor(1), "setup");
    auto& g = *m.EditGovernor(0);
    check(m.GetTurnsToEstablish(0) == 3 && m.GetTurnsToEstablish(1000) == 3 &&
        m.GetTurnsToEstablish(555) == -1, "strength division and missing definition");
    f.r.base_turns = std::numeric_limits<Int>::max();
    check(m.GetTurnsToEstablish(1) == -1, "wrap before division");
    f.r.base_turns = 1;
    m.AssignGovernor(0, home);
    check(g.established, "zero threshold immediate");
    f.order.clear();
    g.SetEstablished(m, true);
    g.SetEstablished(m, false);
    check(!g.established, "clear establishment");
    f.expect({}, "no emit on repeat and clear");
    f.r.governors[0].transition_strength = 100;
    g.turns[second] = 1;
    g.turns[foreign] = 0;
    g.EditTurnsOnSite(m, home, 2);
    check(!g.established && g.GetTurnsOnSite(home) == 2 && g.GetTurnsOnSite(second) == -1 &&
        !g.turns.contains(foreign) && g.GetTurnsOnSite(foreign) == 0, "insert, decay and erase");
    g.EditTurnsOnSite(m, home, 1);
    check(g.established && !g.turns.contains(second), "threshold on subsequent hit");
    g.EditTurnsOnSite(m, home, 1);
    check(g.GetTurnsOnSite(home) == 3, "established value frozen");
    check(CityOrder{}(foreign, second) && CityOrder{}(home, foreign) && !CityOrder{}(home, home),
        "unsigned packed city order");
    auto& idle_g = *m.EditGovernor(1);
    idle_g.EditTurnsOnSite(m, unassigned, 1);
    idle_g.EditTurnsOnSite(m, unassigned, 1);
    check(idle_g.GetTurnsOnSite(unassigned) == 0 && idle_g.turns.at(unassigned) == 1,
        "unassigned increments cancel decay and remain hidden");
    f.order.clear();
    m.NeutralizeGovernor(&g, 2);
    check(!g.established && g.GetNeutralizedTurns(m) == 2 && !m.CanAssignGovernor(0, home),
        "neutralized assignment");
    f.expect({removed, 0xfcfe6900, 0x8713648f, idle, blocking, changed, changed}, "neutralize order");
    m.DoTurn();
    f.expect({changed, changed, changed}, "decrement and unconditional report");
    m.DoTurn();
    f.expect({changed, 0xfd35b59b, changed, changed}, "recovered");
    m.ChangeNeutralizedIndefinitely(1);
    check(m.GetNeutralizedIndefinitely() && g.GetNeutralizedTurns(m) == 99, "indefinite query");
    g.ChangeNeutralizedTurns(m, 1);
    check(g.GetNeutralizedTurns(m) == 1, "positive actual counter wins");
    f.expect({changed, changed, changed}, "manager then individual changes");
    m.DoTurn();
    check(idle_g.neutralized == -1 && g.neutralized == 0 && g.GetNeutralizedTurns(m) == 99,
        "indefinite countdown changes raw value");
    f.expect({changed, changed, changed, changed}, "no recovery notification");
    m.ChangeNeutralizedIndefinitely(-1);
    m.AssignGovernor(0, home);
    m.NeutralizeGovernor(nullptr, 1);
    check(g.assigned == home, "null, nonnegative no-op");
    m.NeutralizeGovernor(nullptr, -1);
    check(g.assigned == unassigned && idle_g.neutralized == -1, "null, negative unassigns all");
}

void TestPressure() {
    Fixture f;
    auto& m = f.m;
    m.points = 4;
    check(m.AppointGovernor(0) && m.AppointGovernor(1) && m.AppointGovernor(7), "setup");
    auto& g = *m.EditGovernor(0);
    auto& other = *m.EditGovernor(1);
    m.AssignGovernor(0, home);
    m.AssignGovernor(1, second);
    m.AssignGovernor(7, foreign);
    f.order.clear();
    g.EditIdentityPressure(m, -2);
    g.ChangeIdentityPerTitle(m, 3);
    check(g.GetIdentityPressure() == 9 && f.a.GetIdentityPerTurnFromGovernor() == 9 * 256,
        "title on direct city");
    g.EditIdentityPressureDomestic(m, 1);
    g.EditIdentityPressureDomesticOncePerCity(m, 4);
    g.EditIdentityPressureForeign(m, 2);
    g.EditIdentityPressureForeignOncePerCity(m, 3);
    check(g.GetIdentityPerTitle() == 3 && g.GetIdentityPressureDomestic() == 1 &&
          g.GetIdentityPressureForeign() == 2 && g.GetIdentityPressureDomesticOncePerCity() == 4 &&
          g.GetIdentityPressureForeignOncePerCity() == 3, "independent nearby and title values");
    f.expect({changed, changed, changed, changed, changed, changed}, "pressure events");
    other.EditIdentityPressureDomesticOncePerCity(m, 9);
    other.EditIdentityPressureForeignOncePerCity(m, 8);
    identity::Nearby rows;
    check(f.a.GetIdentityPerTurnFromNearbyGovernors(f.w, 0, &rows) == 5 * 256 &&
        rows.front().source == &f.a && rows.front().amount_q8 == 5 * 256,
        "domestic once follows slot order");
    check(f.c.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 5 * 256 &&
        !f.c.assigned_governor_pressure, "foreign field with independent direct pressure");
    auto& visitor = *m.EditGovernor(7);
    visitor.ChangeIgnoreIdentityPressure(m, 1);
    identity::PressureQuery q{f.w, 0, f.a.location};
    check(visitor.GetIgnoreIdentityPressure() && q.CanIgnoreIdentityPressureFromPlayer(1),
        "assigned visitor suppresses source");
    visitor.ChangeIgnoreIdentityPressure(m, -2);
    check(!visitor.GetIgnoreIdentityPressure() && !q.CanIgnoreIdentityPressureFromPlayer(1),
        "strictly positive ignore counter");
    for (bool once : {false, true}) {
        AdjustGovernorIdentityPressure both{2, true, true, once};
        AdjustGovernorIdentityPressure away{3, false, true, once};
        check(both.Apply(m, g) && away.Apply(m, g) &&
            f.b.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 7 * 256 &&
            f.c.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 8 * 256, "domestic priority");
        check(both.Remove(m, g) && away.Remove(m, g) &&
            f.b.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 5 * 256 &&
            f.c.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 5 * 256, "pressure removal");
    }
    f.order.clear();
    check(AdjustGovernorIdentityPressure{3}.Apply(m, g), "empty selection succeeds");
    f.expect({}, "no selection, no reports");
    check(m.PromoteGovernor(0, 1) && f.a.assigned_governor_pressure == 12, "refresh on promotion");
    GovernorAdjustIdentityPerTitle title{2};
    check(title.Apply(m, g) && f.a.assigned_governor_pressure == 16 &&
        title.Remove(m, g) && f.a.assigned_governor_pressure == 12, "per-title effect");
    AdjustIgnoreIdentityPressure enabled{true}, disabled{false};
    check(enabled.Apply(m, g) && disabled.Apply(m, g) && !g.GetIgnoreIdentityPressure() &&
        disabled.Remove(m, g) && g.GetIgnoreIdentityPressure() &&
        enabled.Remove(m, g) && !g.GetIgnoreIdentityPressure(), "signed ignore stack");
    g.per_title = std::numeric_limits<Int>::max();
    check(g.GetIdentityPressure() == 4, "pressure multiplication wraps");
}

void TestCityEffects() {
    Fixture f;
    auto& m = f.m;
    Site& site = f.sites[0];
    c6::AmenitySources growth;
    site.amenities = &growth;
    AdjustGovernorIdentityPressure pressure{};
    GovernorAdjustIdentityPerTitle per_title{};
    AdjustIgnoreIdentityPressure ignore{};
    AdjustPlayerGovernorPoints grant{};
    check(pressure.Initialize(-1,true,{},true) && pressure.amount == -1 && pressure.domestic &&
          !pressure.foreign && pressure.once_per_city && pressure.Initialize({}, {}, true, {}) &&
          !pressure.amount && !pressure.domestic && pressure.foreign && !pressure.once_per_city,
          "resolved domestic, foreign and once arguments");
    check(ignore.Initialize(true) && ignore.enabled && ignore.Initialize({}) && !ignore.enabled &&
          per_title.Initialize(-257) && per_title.amount == -2 && per_title.Initialize({}) && !per_title.amount &&
          grant.Initialize({}) && !grant.amount && grant.Initialize(767) && grant.amount == 2,
          "signed Q8 and default arguments");
    AdjustCityYieldModifier pair;
    std::vector<Int> types(35,science), values{-257, 511};
    check(pair.Initialize(types,values) && pair.yields.size() == 32 &&
          pair.amounts == std::vector<Int>{-2,1} && pair.Initialize({},types) &&
          pair.yields.empty() && pair.amounts.size() == 32, "separate 32-entry argument buffers");
    AdjustCityAmenitiesFromGovernors amenities;
    check(amenities.Initialize({}) && !amenities.amount && amenities.Initialize(511) &&
          amenities.Apply(m,site) && growth.GetAmenitiesFromGovernors() == 1 &&
          amenities.Remove(m,site) && !growth.GetAmenitiesFromGovernors(), "governor growth source");
    AdjustCityYieldModifierPerGovernorTitle titles;
    check(titles.Initialize({}, {}) && titles.yield == -1 && !titles.amount_q8 &&
          titles.Initialize(science,-1) && titles.amount_q8 == -256 &&
          titles.Initialize(science,10*256+255) && titles.amount_q8 == 10*256, "integer before Q8");
    site.ChangeYieldModifierPerGovernorTitle(m, science, -128);
    check(titles.Apply(m,site) && site.GetYieldModifierPerGovernorTitle(science) == 10*256-128 &&
          titles.Remove(m,site) && site.GetYieldModifierPerGovernorTitle(science) == -128,
          "per-title source keeps unrelated fractional changes");
    site.ChangeYieldModifierPerGovernorTitle(m, science, 128);
    check(f.payload == std::vector<Int>(4,science), "yield reports have selected yield");
    f.expect({yield,yield,yield,yield}, "yield reports on every change");
    f.r.modifiers = {{0,titles},{1,amenities}};
    check(grant.Apply(m) && m.AppointGovernor(0), "governor for live city effects");
    m.AssignGovernor(0,home);
    auto& g = *m.EditGovernor(0);
    check(f.yields.GetYield(science) == 640, "no title scaling during travel");
    g.SetEstablished(m,true);
    check(f.yields.GetYield(science) == 704 && m.PromoteGovernor(0,1) &&
          f.yields.GetYield(science) == 768 && growth.GetAmenitiesFromGovernors() == 1,
          "promotion increases existing yield rate and grants amenities");
    m.AssignGovernor(0,second);
    check(!site.GetYieldModifierPerGovernorTitle(science) && f.yields.GetYield(science) == 640 &&
          !growth.GetAmenitiesFromGovernors(), "reassignment reverses both sources on old city");
}

void TestModifiers() {
    Fixture f;
    auto& m = f.m;
    auto& city = f.sites[0];
    m.points = 3;
    check(m.AppointGovernor(educator), "setup");
    auto& g = *m.EditGovernor(educator);
    f.r.modifiers.push_back({librarian + 1, AdjustGovernorIdentityPressure{4, true}});
    m.AssignGovernor(educator, home);
    city.ChangeYieldModifier(m, science, -2);
    AdjustCityYieldModifier pair{{science, culture}, {3}};
    check(pair.Apply(m, city) && f.yields.effects[science].modifier_percent == 1 &&
        !f.yields.effects[culture].modifier_percent && pair.Remove(m, city), "short amount list");
    m.OnGovernorPromoted(g, librarian);
    check(g.attached.empty(), "promotion before establishment");
    g.established = true;
    m.OnGovernorEstablished(g, city);
    check(g.attached == std::vector<std::size_t>{0, 1} && f.yields.effects[science].modifier_percent == 13,
        "held promotions in definition order");
    g.SetPromotion(librarian + 1);
    m.OnGovernorPromoted(g, librarian + 1);
    check(g.attached.size() == 3 && g.domestic == 4, "only promoted type");
    m.OnGovernorRemovedFromCity(g, city);
    check(g.attached.empty() && !g.domestic && f.yields.effects[science].modifier_percent == -2,
        "detach only own effects");
    g.established = false;
    f.r.governors[educator].cannot_assign = true;
    m.OnGovernorPromoted(g, librarian + 1);
    check(g.domestic == 4, "cannot-assign exception");
}

} // namespace

int main() {
    try {
        TestCapture();
        TestGovernorDefinitions();
        TestGovernorComponent();
        TestManager();
        TestTitles();
        TestInstance();
        TestAlliance();
        TestGrievances();
        TestPrevention();
        TestSlots();
        TestSites();
        TestAssignmentReasons();
        TestEnvoys();
        TestTurns();
        TestPressure();
        TestCityEffects();
        TestModifiers();
    } catch (const std::exception& e) {
        std::cerr << "governors: " << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>
// XP2 test 0x2246bd0
void test_0x2246bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2246bd0";
}
// XP2 test 0x2249070
void test_0x2249070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249070";
}
// XP2 test 0x22a1240
void test_0x22a1240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a1240";
}
// XP2 test 0x22d4040
void test_0x22d4040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d4040";
}
// XP2 test 0x22d4080
void test_0x22d4080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d4080";
}
// XP2 test 0x2294f10
void test_0x2294f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294f10";
}
// XP2 test 0x2104320
void test_0x2104320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2104320";
}
// XP2 test 0x2294f20
void test_0x2294f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294f20";
}
// XP2 test 0x2104330
void test_0x2104330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2104330";
}
// XP2 test 0x2295660
void test_0x2295660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2295660";
}
// XP2 test 0x20e98f0
void test_0x20e98f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e98f0";
}
// XP2 test 0x20e9840
void test_0x20e9840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e9840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Governor
// XP2 test 0x2236850
void test_0x2236850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236850";
}
// XP2 test 0x227c760
void test_0x227c760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c760";
}
// XP2 test 0x227c7d0
void test_0x227c7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c7d0";
}
// XP2 test 0x2294f30
void test_0x2294f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294f30";
}
// XP2 test 0x2236960
void test_0x2236960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236960";
}
// XP2 test 0x22d4070
void test_0x22d4070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d4070";
}
// XP2 test 0x231c4d0
void test_0x231c4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c4d0";
}
// XP2 test 0x2236970
void test_0x2236970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236970";
}
// XP2 test 0x21fb3e0
void test_0x21fb3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb3e0";
}
// XP2 test 0x2104340
void test_0x2104340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2104340";
}
// XP2 test 0x21fb400
void test_0x21fb400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb400";
}
// XP2 test 0x2236980
void test_0x2236980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236980";
}
// XP2 test 0x21fb440
void test_0x21fb440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb440";
}
// XP2 test 0x295d3d0
void test_0x295d3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295d3d0";
}
// XP2 test 0x21fb460
void test_0x21fb460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb460";
}
// XP2 test 0x21fb480
void test_0x21fb480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb480";
}
// XP2 test 0x21fb4a0
void test_0x21fb4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb4a0";
}
// XP2 test 0x21fb4c0
void test_0x21fb4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb4c0";
}
// XP2 test 0x2236990
void test_0x2236990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236990";
}
// XP2 test 0x2295210
void test_0x2295210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2295210";
}
// XP2 test 0x2118eb0
void test_0x2118eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2118eb0";
}
// XP2 test 0x2295590
void test_0x2295590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2295590";
}
// XP2 test 0x231c4a0
void test_0x231c4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCannotAssign
// XP2 test 0x2236c00
void test_0x2236c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236c00";
}
// XP2 test 0x227c850
void test_0x227c850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c850";
}
// XP2 test 0x227c880
void test_0x227c880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c880";
}
// XP2 test 0x2236c40
void test_0x2236c40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236c40";
}
// XP2 test 0x22d50b0
void test_0x22d50b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d50b0";
}
// XP2 test 0x21d7130
void test_0x21d7130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d7130";
}
// XP2 test 0x231c590
void test_0x231c590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c590";
}
// XP2 test 0x2236c50
void test_0x2236c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2236c50";
}
// XP2 test 0x21fb740
void test_0x21fb740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fb740";
}
// XP2 test 0x231c560
void test_0x231c560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Governor::Instance
// XP2 test 0x2a37710
void test_0x2a37710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a37710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Governors
// XP2 test 0x2b09560
void test_0x2b09560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b09560";
}
// XP2 test 0x2b095d0
void test_0x2b095d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b095d0";
}
// XP2 test 0x2b09880
void test_0x2b09880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b09880";
}
// XP2 test 0x2b09900
void test_0x2b09900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b09900";
}
// XP2 test 0x2b0b100
void test_0x2b0b100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b0b100";
}
// XP2 test 0x2b0c910
void test_0x2b0c910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b0c910";
}
// XP2 test 0x242bd00
void test_0x242bd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242bd00";
}
// XP2 test 0x242bd30
void test_0x242bd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242bd30";
}
// XP2 test 0x2b0ae20
void test_0x2b0ae20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b0ae20";
}
// XP2 test 0x2b0ccb0
void test_0x2b0ccb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b0ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCanFaithPurchaseDistricts
// XP2 test 0x2437550
void test_0x2437550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437550";
}
// XP2 test 0x25e84a0
void test_0x25e84a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e84a0";
}
// XP2 test 0x23ce440
void test_0x23ce440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce440";
}
// XP2 test 0x23ce450
void test_0x23ce450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor
// XP2 test 0x2437570
void test_0x2437570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437570";
}
// XP2 test 0x25e8a00
void test_0x25e8a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e8a00";
}
// XP2 test 0x23ce520
void test_0x23ce520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce520";
}
// XP2 test 0x23ce530
void test_0x23ce530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGovernors
// XP2 test 0x2435a10
void test_0x2435a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435a10";
}
// XP2 test 0x2578210
void test_0x2578210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2578210";
}
// XP2 test 0x23a29a0
void test_0x23a29a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a29a0";
}
// XP2 test 0x23a29b0
void test_0x23a29b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a29b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCanPurchaseDistricts
// XP2 test 0x2435a50
void test_0x2435a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435a50";
}
// XP2 test 0x2578cd0
void test_0x2578cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2578cd0";
}
// XP2 test 0x23a2ba0
void test_0x23a2ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2ba0";
}
// XP2 test 0x23a2bb0
void test_0x23a2bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifier
// XP2 test 0x24316b0
void test_0x24316b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24316b0";
}
// XP2 test 0x24316e0
void test_0x24316e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24316e0";
}
// XP2 test 0x247dc90
void test_0x247dc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x247dc90";
}
// XP2 test 0x23491d0
void test_0x23491d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23491d0";
}
// XP2 test 0x23491e0
void test_0x23491e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23491e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle
// XP2 test 0x2435cb0
void test_0x2435cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435cb0";
}
// XP2 test 0x257f360
void test_0x257f360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257f360";
}
// XP2 test 0x23a3ec0
void test_0x23a3ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3ec0";
}
// XP2 test 0x23a3ed0
void test_0x23a3ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraHealGovernor
// XP2 test 0x24378f0
void test_0x24378f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24378f0";
}
// XP2 test 0x25f2040
void test_0x25f2040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f2040";
}
// XP2 test 0x23d02e0
void test_0x23d02e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d02e0";
}
// XP2 test 0x23d02f0
void test_0x23d02f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d02f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor
// XP2 test 0x2437910
void test_0x2437910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437910";
}
// XP2 test 0x25f25a0
void test_0x25f25a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f25a0";
}
// XP2 test 0x23d03c0
void test_0x23d03c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d03c0";
}
// XP2 test 0x23d03d0
void test_0x23d03d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d03d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorAlliancePoints
// XP2 test 0x24379e0
void test_0x24379e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24379e0";
}
// XP2 test 0x25f42f0
void test_0x25f42f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f42f0";
}
// XP2 test 0x23d0d70
void test_0x23d0d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0d70";
}
// XP2 test 0x23d0d80
void test_0x23d0d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorGrievenceScore
// XP2 test 0x2437a00
void test_0x2437a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437a00";
}
// XP2 test 0x25f4850
void test_0x25f4850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f4850";
}
// XP2 test 0x23d0e50
void test_0x23d0e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0e50";
}
// XP2 test 0x23d0e60
void test_0x23d0e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorIdentityPressure
// XP2 test 0x2435e90
void test_0x2435e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435e90";
}
// XP2 test 0x25834d0
void test_0x25834d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25834d0";
}
// XP2 test 0x23a5120
void test_0x23a5120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5120";
}
// XP2 test 0x23a5130
void test_0x23a5130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIgnoreIdentityPressure
// XP2 test 0x2437b00
void test_0x2437b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437b00";
}
// XP2 test 0x25f73d0
void test_0x25f73d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f73d0";
}
// XP2 test 0x23d1af0
void test_0x23d1af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1af0";
}
// XP2 test 0x23d1b00
void test_0x23d1b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGovernorPoints
// XP2 test 0x2436290
void test_0x2436290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436290";
}
// XP2 test 0x258e110
void test_0x258e110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258e110";
}
// XP2 test 0x23a76c0
void test_0x23a76c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a76c0";
}
// XP2 test 0x23a76d0
void test_0x23a76d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a76d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPreventStructuralDamage
// XP2 test 0x24381e0
void test_0x24381e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24381e0";
}
// XP2 test 0x2609760
void test_0x2609760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2609760";
}
// XP2 test 0x23d61d0
void test_0x23d61d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d61d0";
}
// XP2 test 0x23d61e0
void test_0x23d61e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d61e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport
// XP2 test 0x2436c80
void test_0x2436c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436c80";
}
// XP2 test 0x259f430
void test_0x259f430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259f430";
}
// XP2 test 0x23ad9d0
void test_0x23ad9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad9d0";
}
// XP2 test 0x23ad9e0
void test_0x23ad9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport
// XP2 test 0x2438b40
void test_0x2438b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438b40";
}
// XP2 test 0x261e500
void test_0x261e500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x261e500";
}
// XP2 test 0x23dca40
void test_0x23dca40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dca40";
}
// XP2 test 0x23dca50
void test_0x23dca50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dca50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGranted
// XP2 test 0x2436ca0
void test_0x2436ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436ca0";
}
// XP2 test 0x259f990
void test_0x259f990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259f990";
}
// XP2 test 0x23adae0
void test_0x23adae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23adae0";
}
// XP2 test 0x23adaf0
void test_0x23adaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23adaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier
// XP2 test 0x2436cc0
void test_0x2436cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436cc0";
}
// XP2 test 0x259fef0
void test_0x259fef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259fef0";
}
// XP2 test 0x23adc80
void test_0x23adc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23adc80";
}
// XP2 test 0x23adc90
void test_0x23adc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23adc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustIdentityPerTitle
// XP2 test 0x2436ce0
void test_0x2436ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436ce0";
}
// XP2 test 0x25a0450
void test_0x25a0450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a0450";
}
// XP2 test 0x23ade20
void test_0x23ade20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ade20";
}
// XP2 test 0x23ade30
void test_0x23ade30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ade30";
}
#endif // XP2 scaffold
