#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GovernorEffectFixture.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/Effects/Governors.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation::Governors;
namespace py = Simulation::PlotYield;
namespace identity = Simulation::Identity;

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
    for (int type : {science, culture}) {
        GameEffects::Effects::AdjustCityYieldModifier bonus;
        Simulation::YieldEffects::SetResolvedArguments(bonus, std::array{type}, std::array{15 * 256});
        r.modifiers.push_back({librarian, std::move(bonus)});
    }
    return r;
}

void TestGovernorDefinitions() {
    Rules r;
    check(!r.At(0) && !r.size() && !r.GetCount(), "empty governor collection");
    r = definitions();
    check(r.At(0) == &r.governors.front() && r.At(7) == &r.governors.back() &&
          !r.At(8) && !r.At(0xffffffffu) && !r.At(3212767829u), "ordinal lookup excludes hashes");
    auto& d = r.governors[educator];
    check(r.size() == 8 && r.GetCount() == 8, "governor count excludes promotions and modifiers");
    d.governor_type = "GOVERNOR_THE_EDUCATOR";
    check(d.GetGovernorType() == d.governor_type.c_str() && d.governor_type != d.name,
          "governor type borrows the definition key independently of name");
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
    GameCore::Map::IInstance map{44, 26, true, false};
    Simulation::City capital{1, 0}, town{1, 0}, rival{1, 0}, state{1, 0};
    GameCore::City::CulturalIdentity a{capital, 0, {20, 12}}, b{town, 0, {21, 12}},
        c{rival, 1, {22, 12}}, d{state, 2, {23, 12}};
    GameCore::Player::CulturalIdentity players[3]{{0}, {1}, {2}};
    const GameCore::City::CulturalIdentity* cities[4]{&a, &b, &c, &d};
    identity::Context w{.map=&map, .alive=players, .cities=cities};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, defs};
    py::Player owner;
    GameCore::City::Citizens citizens;
    GameCore::City::Buildings buildings;
    GameCore::City::BuildQueue queue;
    py::CityState local{home, 502, &buildings};
    Simulation::CityYields yields{capital, citizens, queue, plots, local};
    Site sites[4]{{home.id, a, &yields}, {second.id, b}, {foreign.id, c}, {minor.id, d}};
    Rules r = definitions();
    GameCore::Player::Governors m{players[0], w, r, sites};
    std::vector<Hash> order;
    std::vector<Int> payload;

    Fixture() {
        players[0].met = {1, 2};
        players[2].major = false;
        players[2].minor = true;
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
        m.events.signal = [&](Signal s, const GameCore::Governor::Instance& g, Site* site, Int promotion) {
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
    Simulation::Test::PlayerGovernorEffectFixture live{m};
    auto grant = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerGovernorPoints>(live, "1", "Delta");
    check(grant->Apply(live.recipient, 0), "title grant effect");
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
    Simulation::Components::PlayerManager manager;
    auto& owner = manager.roster[0];
    check(!GameCore::Player::Governors::Get(manager, 0) && !GameCore::Player::Governors::Edit(manager, 0), "unregistered manager");
    GameCore::Player::Governors::Register(manager, "Governors", [&] { return new GovernorComponent(f.m); });
    check(manager.governors_index == 0 && manager.entries[0].m_szID == "Governors", "registered index");
    owner.AddComponent(manager.entries[0].m_kCreator());
    check(GameCore::Player::Governors::Get(manager, 0) == &f.m && GameCore::Player::Governors::Get(manager, owner) == &f.m &&
          GameCore::Player::Governors::Get(manager, &owner) == &f.m && !GameCore::Player::Governors::Get(manager, 1), "read live governor slot");
    check(GameCore::Player::Governors::Edit(manager, 0) == &f.m && GameCore::Player::Governors::Edit(manager, owner) == &f.m &&
          &GameCore::Player::Governors::Edit(&owner) == &f.m, "edit same slot");
    GameCore::Player::Governors::Edit(&owner).points = 7;
    check(GameCore::Player::Governors::Get(manager, 0)->points == 7, "changes visible through const access");
    owner.EditComponentByIndex(0)->ResetPlayer();
    check(!f.m.points, "player lifecycle reaches live manager");
    owner.Clear();
    check(!GameCore::Player::Governors::Get(manager, &owner) && !GameCore::Player::Governors::Edit(manager, owner), "slot released");
}

void TestGovernorLifetime() {
    using Governors = GameCore::Player::Governors;
    struct Trace final : Simulation::ArchiveSync {
        std::array<std::string_view, 5> fields{};
        unsigned count = 0;
        bool detached = false;
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (count < fields.size()) fields[count] = field.name;
            ++count;
        }
        void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
    } trace;
    GameCore::Player::Instance player;
    player.id = 3;
    Simulation::Components::PlayerManager roster;
    Governors::Register(roster, "Governors", Governors::Create);
    auto& slot = roster.roster[3];
    slot.AddComponent(roster.entries.at(0).m_kCreator());
    auto* g = Governors::Edit(roster, slot);
    check(g && Governors::Get(roster, 3) == g && !g->iStartingGovernorCount && !g->GetNumGovernors() &&
          g->m_pPlayer.IsNULL() && g->GetTargetGovernor() == -1 && !g->instances.Capacity(), "unbound factory state");
    auto& archive = g->m_syncArchive;
    check(archive.owner == g && &archive.m_classInstance == g && archive.header.m_typeName == "Player::Governors" &&
          archive.variables.size() == 5 && archive.variables[0].value == &g->points &&
          archive.variables[1].value == &g->indefinite && archive.variables[2].value == &g->considered &&
          archive.variables[4].value == &g->favor &&
          std::ranges::none_of(archive.variables, &FAutoArchive::Variable::dirty), "fresh governor archive");
    g->SetTargetGovernor(4);
    check(*static_cast<const GameCore::GovernorTypes*>(archive.variables[3].value) == GameCore::GovernorTypes{4},
          "typed governor registration tracks edits");
    g->Add();
    g->Initialize(player);
    check(g->m_pPlayer.get() == &player && g->GetTargetGovernor() == -1 && !g->GetNumGovernors() &&
          g->instances.Capacity() == 8 && std::ranges::all_of(archive.variables, &FAutoArchive::Variable::dirty),
          "initialize binds before reset and keeps reusable slots");
    g->Add();
    archive.sync = &trace;
    slot.Clear();
    check(trace.detached && trace.count == 5 && trace.fields == std::array<std::string_view, 5>{
          "m_iDiplomaticFavor", "m_eFavoredGovernor", "m_bTitleConsidered", "m_iNeutralizedIndefinitely",
          "m_iGovernorPoints"}, "deleting component releases registrations before detach");
}

void TestManager() {
    Fixture f;
    auto& m = f.m;
    m.points = 3;
    m.SetTargetGovernor(4);
    m.favor = -8;
    m.considered = true;
    m.aware = {2};
    m.society = 2;
    auto& g = *m.Add();
    g.assigned = home;
    g.pressure = 5;
    m.sync();
    m.Uninitialize();
    check(&m.GetGovernors() == &m.m_aPlayerGovernors && m.GetNumGovernors() == 1 &&
          m.begin() != m.end() && &*m.begin() == &g && m.GetGovernorPoints() == 3 &&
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
    check(m.CanEverEarnPromotion(1, 6) && m.CanEverEarnPromotion(1, 7) &&
          !m.CanEverEarnPromotion(-1, 7) && !m.CanEverEarnPromotion(1, -1) &&
          !m.CanEverEarnPromotion(0, 7) && !m.CanEverEarnPromotion(1, 47) &&
          !m.CanEverEarnPromotion(1001, 7) && !m.CanEarnPromotion(1, 7),
          "permanent eligibility uses definition indices before appointment or title grants");
    f.r.governors[0].promotions.push_back(7);
    check(m.CanEverEarnPromotion(0, 7) && m.CanEverEarnPromotion(1, 7),
          "a promotion can reference more than one governor");
    f.r.governors[0].promotions.pop_back();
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
    Simulation::Test::PlayerGovernorEffectFixture live{m};
    auto grant = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerGovernorPoints>(live, "2.99609375", "Delta");
    check(grant->Apply(live.recipient, 0) && grant->Remove(live.recipient, 0) &&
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
    m.SetTargetGovernor(1);
    m.ChangeDiplomaticFavor(5);
    m.ChangeDiplomaticFavor(-2);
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
    check(m.CanEverEarnPromotion(1, 7) && !m.CanEarnPromotion(1, 7), "earliest era");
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
    GameCore::Governor::Instance g(rules);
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
        GameCore::Governor::Instance copy(g);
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
    g.owner = 0;
    Simulation::Test::GovernorEffectFixture effects(f.m, g);
    using Points = GameEffects::Effects::AdjustGovernorAlliancePoints;
    auto effect = effects.Create<Points>("1.99609375");
    check(effect->Apply(effects.subject, 9) && g.GetAlliancePoints() == std::numeric_limits<Int>::min() &&
          effect->Remove(effects.subject, 9) && g.GetAlliancePoints() == max, "signed alliance point wrapping");
    effect = effects.Create<Points>("-1.00390625");
    check(effect->Apply(effects.subject, 9) && g.GetAlliancePoints() == max - 2 &&
          effect->Remove(effects.subject, 9) && g.GetAlliancePoints() == max, "negative Q8 alliance adjustment");
    effect = effects.Create<Points>(nullptr);
    check(effect->Apply(effects.subject, 9) && g.GetAlliancePoints() == max && f.order.empty(),
          "zero default and silent edits");
}

void TestGrievances() {
    Fixture f;
    auto& g = *f.m.Add();
    g.owner = f.m.player.id;
    Simulation::Test::GovernorEffectFixture products(f.m, g);
    auto effect = products.CreateWith<GameEffects::Effects::AdjustGovernorGrievenceScore>(
        {{"Score", "-1.00390625"}, {"Turns", "2.99609375"}});
    check(effect->Apply(products.subject, 0), "signed score and turn interval");
    g.AddModifiedGrievancePoints(5, 2);
    g.AddModifiedGrievancePoints(-2, 2);
    g.AddModifiedGrievancePoints(-2, -3);
    check(g.GetModifiedGrievancePointsCalculated(1) == 0 &&
          g.GetModifiedGrievancePointsCalculated(2) == 1 &&
          g.GetModifiedGrievancePointsCalculated(-3) == -2 &&
          g.GetModifiedGrievancePointsCalculated(0) == -1, "all divisible intervals contribute");
    check(effect->Remove(products.subject, 0) &&
          g.grievances == std::vector<std::pair<Int, Int>>{{5, 2}, {-2, -3}},
          "drop all exact matches, retain partial matches in order");
    g.RemoveModifiedGrievancePoints(5, 1);
    check(g.GetModifiedGrievancePointsCalculated(6) == 3, "missing pair leaves vector unchanged");
    g.AddModifiedGrievancePoints(std::numeric_limits<Int>::max(), 2);
    check(g.GetModifiedGrievancePointsCalculated(2) == std::numeric_limits<Int>::min() + 4,
          "grievance total wraps");
    effect = products.CreateWith<GameEffects::Effects::AdjustGovernorGrievenceScore>({});
    check(effect->Apply(products.subject, 0),
          "default zero interval accepted on application");
    bool rejected = false;
    try {
        (void)g.GetModifiedGrievancePointsCalculated(3);
    } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && effect->Remove(products.subject, 0), "invalid interval only faults during calculation");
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
    g.owner = f.m.player.id;
    Simulation::Test::GovernorEffectFixture products(f.m, g);
    auto enable = products.CreateWith<GameEffects::Effects::AdjustPreventStructuralDamage>({{"Prevent", "true"}});
    auto disable = products.CreateWith<GameEffects::Effects::AdjustPreventStructuralDamage>({});
    check(disable->Apply(products.subject, 0) && !g.GetPreventStructuralDamage() && g.prevent_structural_damage == -1 &&
          enable->Apply(products.subject, 0) && !g.GetPreventStructuralDamage() &&
          enable->Apply(products.subject, 0) && g.GetPreventStructuralDamage(), "strictly positive protection count");
    check(enable->Remove(products.subject, 0) && !g.GetPreventStructuralDamage() &&
          disable->Remove(products.subject, 0) && g.GetPreventStructuralDamage() &&
          enable->Remove(products.subject, 0) && !g.prevent_structural_damage, "reverse both protection effects");
    g.ChangePreventStructuralDamage(std::numeric_limits<Int>::max());
    g.ChangePreventStructuralDamage(1);
    check(!g.GetPreventStructuralDamage() && f.order.empty(), "protection count wraps without reports");
}

void TestSlots() {
    Fixture f;
    auto& m = f.m;
    m.instances.AddBlock();
    check(m.instances.Capacity() == 8 && m.instances.FreeIndices().size() == 8, "native block width");
    auto free = m.instances.FreeIndices();
    std::swap(free[0], free[1]);
    m.instances.RestoreFreeIndices(free);
    auto* first = m.Add();
    auto* next = m.Add();
    check(first->id == 65537 && next->id == 131072 && &*m.instances.begin() == next,
        "slot order independent of generation");
    first->type = 1;
    next->type = 2;
    first->SetPromotion(7);
    check(first->HasPromotion(7) && !next->HasPromotion(7) && first->GetNumTitles() == 1,
        "promotion vector belongs to instance");
    m.DoTurn();
    check(f.payload == std::vector<Int>{2, 1}, "activation in slot order");
    m.indefinite = m.points = m.favor = 5;
    m.SetTargetGovernor(5);
    m.considered = true;
    m.Reset();
    check(m.instances.Capacity() == 8 && !m.generation && m.instances.FreeIndices().front() == 0 && m.instances.FreeIndices().back() == 7 &&
        m.instances.empty() && m.points == 0 && m.maximum == 48 && !m.considered &&
        m.GetTargetGovernor() == -1 && !m.indefinite && !m.favor, "reset retains available blocks");
    RecycledIDContainer<int, 8, 3> small;
    for (unsigned i = 0; i < 8; ++i) small.AddAt(i);
    small.AddBlock();
    check(small.FirstFree() == UINT32_MAX && small.Capacity() == 8, "slot exhaustion");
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
    check(g.GetDefinition(f.r) == &f.r.governors[1] && !GameCore::Governor::Instance{}.GetDefinition(f.r) &&
          g.GetDefinition(f.r)->GetGovernorTypeHash() == 1001, "governor type and hash");
    check(f.r.FindGovernor(1) == &f.r.governors[1] && f.r.FindGovernor(1001) == &f.r.governors[1] &&
          !f.r.FindGovernor(45), "ordinal first, then hash lookup");
    GameCore::Governor::Instance by_hash(f.r);
    by_hash.type = 1001;
    check(!by_hash.GetDefinition(f.r) && m.CanAssignGovernor(&by_hash,&f.sites[0]),
          "assignment finds hash even when ordinal lookup fails");
    check(!m.CanEarnPromotion(&by_hash, 7), "promotion requires an ordinal even when assignment accepts a hash");
    const GameCore::Definition::GovernorCannotAssign block{1001, true};
    check(block.GetGovernorTypeHash() == 1001 && block.IsCannotAssign(), "restriction row");
    f.r.assignment_rules = {std::nullopt, GameCore::Definition::GovernorCannotAssign{1000,true}, block,
                            GameCore::Definition::GovernorCannotAssign{1001,false}};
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
    namespace inf = Simulation::Influence;
    Fixture f;
    auto& m = f.m;
    GameCore::Game::DiplomaticRelations relations(3);
    GameCore::Player::Diplomacy diplomacy[3];
    Simulation::DismissalCommands::Player levy[3];
    GameCore::Player::Influence influence[3];
    inf::EnvoyOrders orders(relations);
    for (Int i = 0; i < 3; ++i) {
        diplomacy[i].player = i;
        relations.players[i] = &diplomacy[i];
        levy[i].level = inf::CivilizationLevel{i != 2, i == 2};
        orders.players.emplace(i, inf::EnvoyPlayer{influence[i], levy[i],
            i == 2 ? inf::Kind::minor : inf::Kind::major});
        orders.alive.push_back(i);
    }
    GameCore::Map::Player::Visibility::Instance sight;
    sight.Initialize(nullptr, 0, 44, 26, true, false);
    m.visibility = &sight;
    m.envoys = &orders;
    m.points = 2;
    check(m.AppointGovernor(1), "appoint envoy");
    auto& g = *m.EditGovernor(1);
    AssignmentReasons reasons;
    check(!m.CanAssignGovernor(1, minor, &reasons) && reasons.contains(0x87150719), "live visibility");
    sight.SetGroupRevealed(Simulation::Visibility::combined, f.map.GetPlotIndex(23,12), true);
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
    Simulation::Test::GovernorEffectFixture effects(m, g);
    auto tokens = effects.Create<GameEffects::Effects::GovernorAdjustCityTokensGranted>("2.99609375");
    auto extra = effects.CreateWith<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>({{"Percent", "50.00390625"}});
    auto luxuries = effects.CreateWith<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>({});
    auto strategics = effects.CreateWith<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>({});
    check(tokens->Apply(effects.subject, 3) && extra->Apply(effects.subject, 0) && luxuries->Apply(effects.subject, 0) && strategics->Apply(effects.subject, 0) &&
          !orders.GetTokensReceived(2,0) && !target.copy_luxuries[0] && !target.copy_strategics[0],
          "unassigned is a successful no-op");
    check(m.CanAssignGovernor(1, minor), "revealed contacted city state");
    m.AssignGovernor(1, minor);
    check(tokens->Apply(effects.subject, 3) && orders.GetVirtualTokensReceived(2,0) == 2 &&
          extra->Apply(effects.subject, 0) && orders.GetTokensReceived(2,0) == 3 && orders.GetSuzerain(2) == 0 &&
          luxuries->Apply(effects.subject, 0) && strategics->Apply(effects.subject, 0) &&
          target.copy_luxuries[0] == 1 && orders.GetCopyStrategicsCount(2,0) == 1,
          "virtual tokens cross suzerain threshold and copy counters use recipient first");
    target.blocked_from.set(0);
    check(tokens->Remove(effects.subject, 3) && extra->Remove(effects.subject, 0) && luxuries->Remove(effects.subject, 0) && strategics->Remove(effects.subject, 0) &&
          orders.GetTokensReceived(2,0) == 3 && target.copy_luxuries[0] && target.copy_strategics[0],
          "removal rechecks influence");
    target.blocked_from.reset(0);
    check(extra->Remove(effects.subject, 0) && orders.GetSuzerain(2) == -1 && tokens->Remove(effects.subject, 3) &&
          luxuries->Remove(effects.subject, 0) && strategics->Remove(effects.subject, 0) && !orders.GetTokensReceived(2,0) &&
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
    check(!m.IsGovernorEstablished(nullptr) && m.IsGovernorEstablished(&g), "zero threshold immediate");
    f.order.clear();
    g.SetEstablished(m, true);
    g.SetEstablished(m, false);
    check(!m.IsGovernorEstablished(&g) && g.GetAssignedCityID() == home, "assigned but no longer established");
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
    g.ChangeIdentityPerTitle(3);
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
    std::vector<GameCore::City::GovernorIdentityPressure> rows;
    check(f.a.GetIdentityPerTurnFromNearbyGovernors(f.w, 0, &rows) == 5 * 256 &&
        int(rows.front().kCityID.GetOwner()) == f.a.owner && rows.front().xIdentityPressureFromGovernor.raw == 5 * 256,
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
    Simulation::Test::GovernorEffectFixture effects(m, g);
    using Pressure = GameEffects::Effects::AdjustGovernorIdentityPressure;
    for (auto once : {"false", "true"}) {
        auto both = effects.CreateWith<Pressure>({{"Amount", "2"}, {"DomesticCities", "true"},
                                                  {"ForeignCities", "true"}, {"OncePerCity", once}});
        auto away = effects.CreateWith<Pressure>({{"Amount", "3"}, {"ForeignCities", "true"}, {"OncePerCity", once}});
        check(both->Apply(effects.subject, 0) && away->Apply(effects.subject, 0) &&
            f.b.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 7 * 256 &&
            f.c.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 8 * 256, "domestic priority");
        check(both->Remove(effects.subject, 0) && away->Remove(effects.subject, 0) &&
            f.b.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 5 * 256 &&
            f.c.GetIdentityPerTurnFromNearbyGovernors(f.w, 0) == 5 * 256, "pressure removal");
    }
    f.order.clear();
    check(effects.Create<Pressure>("3")->Apply(effects.subject, 0), "empty selection succeeds");
    f.expect({}, "no selection, no reports");
    check(m.PromoteGovernor(0, 1) && f.a.assigned_governor_pressure == 12, "refresh on promotion");
    auto title = effects.Create<GameEffects::Effects::GovernorAdjustIdentityPerTitle>("2");
    check(title->Apply(effects.subject, 8) && f.a.assigned_governor_pressure == 16 &&
        title->Remove(effects.subject, 8) && f.a.assigned_governor_pressure == 12, "per-title effect");
    auto enabled = effects.CreateWith<GameEffects::Effects::AdjustIgnoreIdentityPressure>({{"Ignore", "true"}});
    auto disabled = effects.CreateWith<GameEffects::Effects::AdjustIgnoreIdentityPressure>({});
    check(enabled->Apply(effects.subject, 0) && disabled->Apply(effects.subject, 0) && !g.GetIgnoreIdentityPressure() &&
        disabled->Remove(effects.subject, 0) && g.GetIgnoreIdentityPressure() &&
        enabled->Remove(effects.subject, 0) && !g.GetIgnoreIdentityPressure(), "signed ignore stack");
    g.per_title = std::numeric_limits<Int>::max();
    check(g.GetIdentityPressure() == 4, "pressure multiplication wraps");
}

void TestCityEffects() {
    Fixture f;
    auto& m = f.m;
    Site& site = f.sites[0];
    Simulation::Test::PlayerGovernorEffectFixture live{m};
    site.city = &live.city;
    auto& growth = live.city.growth.amenities;
    auto grant = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerGovernorPoints>(live, nullptr);
    check(grant->Apply(live.recipient, 0) && !m.points && f.payload == std::vector<Int>{0}, "missing Delta reports zero");
    f.expect({points}, "zero grant report");
    live.definition->arguments = {{"Delta", "2.99609375"}};
    check(grant->Initialize(live.params), "signed Q8 and default arguments");
    GameEffects::Effects::AdjustCityYieldModifier pair;
    std::vector<Int> types(35,science), values{-257, 511};
    Simulation::YieldEffects::SetResolvedArguments(pair, types, values);
    check(pair.m_Yields.size() == 32 && pair.m_Amounts.size() == 2 &&
          pair.m_Amounts[0] == -2 && pair.m_Amounts[1] == 1, "signed Q8 governor values");
    Simulation::YieldEffects::SetResolvedArguments(pair, {}, types);
    check(!pair.m_Yields.size() && pair.m_Amounts.size() == 32, "separate 32-entry argument buffers");
    using AmenityEffect = GameEffects::Effects::AdjustCityAmenitiesFromGovernors;
    auto amenities = Simulation::Test::CreateAmount<AmenityEffect>(live, "1.99609375");
    check(ApplyAmount(live, amenities, "m_kGrowth") && growth.GetAmenitiesFromGovernors() == 1 &&
          RemoveAmount(live, amenities, "m_kGrowth") && !growth.GetAmenitiesFromGovernors(), "governor growth source");
    live.city.EditDistricts().Initialize(live.city, live.cities);
    auto row = std::make_unique<GameCore::Definition::Yield>();
    row->SetYieldType("YIELD_SCIENCE");
    row->SetCollectionIndex(science);
    const_cast<GameCore::Definition::YieldCollection&>(
        GameCore::Definitions::GetYieldDefinitions()).push_back(std::move(row));
    auto titles = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>(live, nullptr);
    check(!titles->Apply(live.subject, 0), "missing yield");
    live.definition->arguments = {{"YieldType", "YIELD_SCIENCE"}, {"Amount", "10.99609375"}};
    check(titles->Initialize(live.params), "integer before Q8");
    site.ChangeYieldModifierPerGovernorTitle(m, science, -128);
    check(titles->Apply(live.subject, 0) && site.GetYieldModifierPerGovernorTitle(science) == 10*256-128 &&
          titles->Remove(live.subject, 0) && site.GetYieldModifierPerGovernorTitle(science) == -128,
          "per-title source keeps unrelated fractional changes");
    site.ChangeYieldModifierPerGovernorTitle(m, science, 128);
    check(f.payload == std::vector<Int>(4,science), "yield reports have selected yield");
    f.expect({yield,yield,yield,yield}, "yield reports on every change");
    f.r.modifiers = {{0,std::static_pointer_cast<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>(titles)},{1,std::static_pointer_cast<AmenityEffect>(amenities)}};
    check(grant->Apply(live.recipient, 0) && m.points == 2 && m.AppointGovernor(0), "governor for live city effects");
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
    Simulation::Test::GovernorEffectFixture products(m, g);
    f.r.modifiers.push_back({librarian + 1, products.CreateWith<GameEffects::Effects::AdjustGovernorIdentityPressure>(
        {{"Amount", "4"}, {"DomesticCities", "true"}})});
    m.AssignGovernor(educator, home);
    city.ChangeYieldModifier(m, science, -2);
    GameEffects::Effects::AdjustCityYieldModifier pair;
    Simulation::YieldEffects::SetResolvedArguments(pair, std::array{science, culture}, std::array{3 * 256});
    check(city.ApplyYieldModifier(m, pair, false) && f.yields.effects[science].modifier_percent == 1 &&
        !f.yields.effects[culture].modifier_percent && city.ApplyYieldModifier(m, pair, true), "short amount list");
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
        TestGovernorLifetime();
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

// XP2 test 0x2118eb0 Governor::GetSecretSocietyCollection
// XP2 test 0x2236850 Governor::Governor
// XP2 test 0x227c760 Governor::~Governor
// XP2 test 0x227c7d0 Governor::~Governor

// XP2 test 0x2236c00 GovernorCannotAssign::GovernorCannotAssign
// XP2 test 0x227c850 GovernorCannotAssign::~GovernorCannotAssign
// XP2 test 0x227c880 GovernorCannotAssign::~GovernorCannotAssign

// XP2 test 0x2a37710 Instance::toString

// XP2 test 0x2b0ae20 Governors::HandleLogging
// XP2 test 0x2b0ccb0 Governors::toString
