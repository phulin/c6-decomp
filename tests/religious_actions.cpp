#include "c6/religious_actions.hpp"
#include "c6/relics.hpp"
#include "unit_owner_fixture.hpp"

namespace {
using namespace owner_tests;
using namespace c6::religious_actions;
namespace registry = unit_operations;

constexpr Hash heal = 0xb2bdb074;
constexpr auto changed = ops::EventType(0xb2176dc4), depleted = ops::EventType(0xc1300ee7);
constexpr auto effect = ops::EventType(0x981a9186);
constexpr auto position = ops::EventType(0xb6b48d9c);

registry::Definitions slots() {
    // linux-operation-registry/native-1.json supplies slot 55. Other hashes are synthetic.
    std::vector<registry::Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({i == 55 ? heal : 0xbe000000u + i});
    return registry::Definitions(std::move(rows));
}

Occupant key(const Unit& unit) { return {unit.owner, unit.id}; }

struct Scenario : Fixture {
    Unit& prepare(Id type) {
        grants.types[apostle].layer = 3;
        grants.types[apostle].religious_strength = 50;
        grants.types[apostle].religious_heal_charges = 2;
        return *grants.InitUnit(0, type, center);
    }
    Unit& unit;
    cmd::Manager commands;
    Rules rules{lifetime, *this, commands};
    registry::Definitions rows = slots();
    registry::Registry handlers{rows};
    ops::Context context{0, unit.id, 0, -1, 31, -1, -1, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    ops::FormationState formation{grants.State(0).movement.formations.at(*moving(unit).formation),
        center, [this](Hash id) { return id == unit.id ? &manager : nullptr; }};
    ops::Manager manager{moving(unit), unit.operations, &cache, context, *this, &formation};
    cmd::Actor actor{manager, unit};
    bool war = false, ability = true;
    identity::Context identities;
    std::vector<Occupant> reported;
    std::vector<rel::CityReligion*> cities_in_order;
    std::vector<Id> responsible;

    explicit Scenario(Id type = warrior) : unit(prepare(type)) {
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        lifetime.at_war = [&](Id, Id) { return war; };
        manager.unit.activity = ops::awake;
        manager.unit.religion = type == warrior ? -1 : 1;
        rules.has_spread_dissent = [&](const Unit&) { return ability; };
        rules.congress = [&](Id owner) -> c6::congress::Player& {
            check(owner == 0, "favor recipient");
            return congress;
        };
        religions.religions.Edit() = {{1, 0, center}, {2, 1, {1, 3}}};
        grants.State(1);
        cities.identities = &identities;
        cities.center_district = 7;
        handlers.Initialize();
        handlers.RegisterAvailable({.religious = &rules});
        check(handlers.GetHandlerIDFromHash(heal) == 55, "register heal");
        handlers.Bind(context);
        commands.hold_cycling[dissent] = false;
        commands.worlds.religious = &rules;
        commands.Initialize();
    }

    Unit& target(Id owner, Id type, PlotCoord location = center, Id damage = 42) {
        auto& result = *grants.InitUnit(owner, apostle, location);
        moving(result).religion = type;
        result.health.damage = damage;
        return result;
    }

    found_city::Record& city(Id owner, Hash id, PlotCoord location) {
        const WorkerCityID city_key{owner, id};
        auto& result = cities.players[owner].cities.try_emplace(id, city_key, grants.State(owner).religion)
                           .first->second;
        result.city.population = 3;
        result.identity.location = result.view.location = location;
        result.identity.always_loyal = 1;
        result.faith.Initialize(result.view);
        result.faith.entries = {{2, 3, 200 * 256}};
        result.faith.majority = 2;
        cities_in_order.push_back(&result.faith);
        religions.ever_alive_cities = cities_in_order;
        return result;
    }

    void Send(Id owner, Hash unit_id, ops::Event event) override {
        reported.push_back({owner, unit_id});
        Fixture::Send(owner, unit_id, event);
    }
    void PlayerSignal(Id source, Id, Id) override { responsible.push_back(source); }
};

void registration() {
    Scenario f;
    check(ReligiousHeal::GetOperationHash() == heal && ReligiousHeal{f.rules}.GetHash() == heal &&
          ReligiousHeal::Create(f.rules)->GetHash() == heal && ReligiousHeal::GetOperationType(f.context) == 55,
          "heal hash, factory and slot");
    const auto* handler = f.handlers.GetHandler(55);
    check(handler && handler == f.handlers.GetHandlerFromHash(heal) && handler->GetType() == 55 &&
          !handler->MakeParameters(), "archived reverse lookup and parameter kind");
    const auto op = ReligiousHeal::MakeRequest(f.context);
    check(op.runtime_id == 55 && !op.parameters && !op.from_user && !op.append, "heal request");
    f.handlers.Uninitialize();
    check(ReligiousHeal::GetOperationType(f.context) == -1, "unregistered heal");

    check(CondemnHeretic{f.rules}.GetHash() == condemn && CondemnHeretic::Create(f.rules)->hash == condemn &&
          XP2CondemnHeretic{f.rules}.GetHash() == condemn && XP2CondemnHeretic::Create(f.rules)->hash == condemn,
          "condemn factories");
    CondemnHeretic::Register(f.rules);
    check(dynamic_cast<CondemnHeretic*>(f.commands.GetHandler(9)) &&
          !dynamic_cast<XP2CondemnHeretic*>(f.commands.GetHandler(9)), "base registration");
    XP2CondemnHeretic::Register(f.rules);
    const auto request = CondemnHeretic::MakeRequest(f.commands);
    check(dynamic_cast<XP2CondemnHeretic*>(f.commands.GetHandler(9)) &&
          request.runtime_id == 9 && !request.parameters && !request.from_user, "expansion replacement");
    SpreadDissent spread{f.rules};
    check(spread.GetHash() == dissent && SpreadDissent::Create(f.rules)->hash == dissent &&
          SpreadDissent::GetCommandType(f.commands) == 38 &&
          dynamic_cast<SpreadDissent*>(f.commands.GetHandler(38)), "dissent factory and slot");
    auto parameters = spread.MakeParameters();
    check(!SpreadDissent::EditParameters(parameters).target.IsValid(), "empty location");
    cmd::Request location;
    check(SpreadDissent::MakeRequests(f.commands, {4, 3}, location) && location.runtime_id == 38 &&
          SpreadDissent::EditParameters(location.parameters).target == PlotCoord{4, 3}, "set location");
    check(f.commands.MakeRequest(dissent, {.scalars = {{registry::key::x, 2}, {registry::key::y, 7}}}, location)
          && SpreadDissent::EditParameters(location.parameters).target == PlotCoord{2, 7}, "shared location read");
}

void modifiers() {
    Scenario f;
    auto& game = f.religions;
    auto* religion = game.EditReligion(2);
    check(religion && religion->founder == 1 && !game.EditReligion(99), "edit by type");
    religion->ChangeAnyoneCondemnsFavor(-1);
    check(!religion->IsAnyoneCondemns() && religion->GetAnyoneCondemnsFavor() == -1, "nonpositive amount");
    religion->SetCondemnProhibited(true);
    check(religion->IsCondemnProhibited(), "ban independent of favor");
    AdjustAnyoneCondemnsFavor favor;
    AdjustCondemnProhibited ban;
    for (Id type : {-1, 0, 98}) {
        check(favor.Initialize({}, type) && favor.amount == 1 && !favor.Apply(game) && !favor.Remove(game) &&
              ban.Initialize({}, type) && ban.prohibited && !ban.Apply(game) && !ban.Remove(game),
              "none, pantheon and missing religion");
    }
    check(favor.Initialize(1023, 2) && favor.Apply(game) && religion->IsAnyoneCondemns() &&
          religion->GetAnyoneCondemnsFavor() == 2 && favor.Remove(game) && !religion->IsAnyoneCondemns(),
          "favor floors and accumulates");
    check(ban.Initialize(255, 2) && ban.Apply(game) && !religion->IsCondemnProhibited() &&
          ban.Remove(game) && religion->IsCondemnProhibited(), "ban remove writes inverse");

    auto& founder = f.grants.State(1).religion;
    founder.ChangeCombatLoss(-5);
    AdjustReligiousCombatLoss loss;
    check(loss.Initialize() && loss.reduction == 0 && loss.Initialize(10 * 256 + 20) && loss.Apply(founder) &&
          founder.GetCombatLoss() == -15 && !loss.SupportsRemove() && loss.Remove(founder) &&
          founder.GetCombatLoss() == -5, "loss applies negative amount despite supports-remove flag");
    rel::CityReligion city;
    city.ChangeReligiousCombatBonus(-1);
    AdjustCityReligiousCombatBonus territory;
    check(territory.Initialize() && !territory.amount && territory.Initialize(3 * 256 + 255) &&
          territory.Apply(city) && city.GetReligiousCombatBonus() == 2 && territory.Remove(city) &&
          city.GetReligiousCombatBonus() == -1, "city bonus stacks and reverses");
    founder.strength_by_religion.resize(3);
    founder.ChangeUnitsReligionStrengthByReligion(1, 7);
    AdjustUnitsReligiousStrengthByReligionType specific;
    check(specific.Initialize() && specific.index == -1 && !specific.amount &&
          specific.Initialize(-257, 1) && specific.amount == -2 && !specific.Apply(founder) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 5 &&
          !founder.GetUnitsReligionStrengthByReligion(-1, -1) &&
          !founder.GetUnitsReligionStrengthByReligion(2, 2) && !specific.Remove(founder) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 7, "player effect mutates before returning false");
    city.SetReligionIgnoreCombat(true);
    AdjustCityReligionIgnoreCombat immunity;
    check(city.IsReligionIgnoreCombat() && immunity.Initialize() && immunity.Apply(city) &&
          !city.IsReligionIgnoreCombat() && immunity.Remove(city) && city.IsReligionIgnoreCombat() &&
          !city.IsReligionIgnorePressure(), "combat immunity separate from passive pressure");
    auto& state = f.manager.unit;
    state.modifiers.ChangeDirectLoyaltyDamage(12);
    AdjustUnitDirectLoyaltyDamage loyalty;
    check(loyalty.Initialize() && loyalty.amount == 0 && loyalty.Initialize(25 * 256 + 1) &&
          loyalty.Apply(state) && state.modifiers.GetDirectLoyaltyDamage() == 30 && loyalty.Remove(state) &&
          state.modifiers.GetDirectLoyaltyDamage() == 5 && loyalty.Remove(state) &&
          state.modifiers.GetDirectLoyaltyDamage() == 0, "direct damage clamps each change");
    check(loyalty.Initialize(-1) && loyalty.amount == -1 && loyalty.Remove(state, 0) &&
          state.modifiers.GetDirectLoyaltyDamage() == 0, "negative Q8 and maximum override");
    f.unit.action_charges = -1;
    ChangeActionCharges(f.unit, 0, f);
    check(f.unit.action_charges == 0 && f.events.empty(), "zero delta clamps silently");
    ChangeActionCharges(f.unit, -3, f);
    ChangeActionCharges(f.unit, 4, f);
    check(f.events == std::vector<ops::Event>{{changed, 0, 0, 0}, {changed, 0, 4, 0}}, "nonzero charge events");
    f.unchanged_rng();
}

void pressure() {
    Scenario f;
    auto& ally = f.city(0, 10, {11, 4}).faith;
    auto& loss = f.city(1, 11, {1, 4}).faith;
    auto& far = f.city(1, 12, {2, 4}).faith;
    auto& neutral = f.city(2, 13, center).faith;
    for (auto* city : f.cities_in_order) city->SetReligionIgnoreCombat(true);
    f.rules.SpreadReligiousPressure(1, 2, center, 0, 50, 100 * 256 + 1, 1);
    check(ally.entries.size() == 2 && ally.entries[0].pressure == 100 * 256 - 1 &&
          ally.entries[1].pressure == 50 * 256 && neutral.entries == ally.entries,
          "wrapped edge, matching winner and non-founder despite immunity");
    check(loss.entries == rel::List{{2, 3, 200 * 256}} && far.entries == loss.entries,
          "matching loser immune and foreign gain blocked");
    loss.SetReligionIgnoreCombat(false);
    f.grants.State(1).religion.ChangeCombatLoss(-33);
    f.rules.capture_range = 1;
    f.rules.ApplyReligiousCombatImpact(-1, 2, center, 0, true);
    check(loss.entries[0].pressure == 117 * 256 && far.entries[0].pressure == 200 * 256,
          "125 times 67 percent truncates before Q8, capture range");
    f.rules.ApplyReligiousCombatImpact(1, 2, center, 0, false);
    check(far.entries == rel::List{{2, 3, 200 * 256}} && loss.entries.back().type == 1 &&
          loss.entries.back().pressure == 250 * 256 && loss.majority == 1,
          "victory loss precedes gain and majority update");
    const auto before = loss.entries;
    f.rules.ApplyReligiousCombatImpact(-1, 99, center, 0, true);
    f.grants.State(1).religion.ChangeCombatLoss(-100);
    f.rules.ApplyReligiousCombatImpact(-1, 2, center, 0, true);
    check(loss.entries == before, "unresolved and nonpositive loss");
    f.unchanged_rng();
}

void healing() {
    Scenario f(apostle);
    ReligiousHeal handler{f.rules};
    const auto can = [&](bool preview) { return handler.CanStart(f.manager, {}, PlotCoord{6, 7}, preview); };
    check(can(true) && !can(false), "preview without targets");
    f.manager.unit.remaining_q8 = 0;
    check(!can(true), "preview needs movement");
    f.manager.unit.remaining_q8 = 512;
    ops::StartData data;
    data.action = true;
    handler.Start(f.manager, {}, data);
    check(!data.action && !data.remove && f.events == std::vector<ops::Event>{{effect, 0xfc565fbe, 0}} &&
          f.unit.religion.GetReligiousHealCharges() == 2 && f.manager.unit.CanMove(), "empty start");
    f.unit.religion.ChangeReligiousHealCharges(-2, f);
    check(!can(true), "no charge");
    f.unit.religion.ChangeReligiousHealCharges(2, f);
    auto& other = f.target(1, 2);
    auto& weak = f.target(1, 1);
    f.moving(weak).religious_strength = 0;
    f.grants.occupants.AddUnit({1, 455}, center, 3, f.map);
    auto& different_layer = *f.grants.InitUnit(0, warrior, center);
    f.moving(different_layer).religion = 1;
    f.moving(different_layer).religious_strength = 50;
    different_layer.health.damage = 10;
    f.target(1, 1, {3, 4});
    check(!can(false), "layer, faith, positive strength, damage and distance filters");
    f.unit.health.damage = 8;
    auto& late = f.target(0, 1, f.map.GetAdjacentPlot(center, 5)->location);
    auto& early = f.target(1, 1, f.map.GetAdjacentPlot(center, 0)->location);
    auto& foreign = f.target(1, 1);
    check(can(false) && handler.GetHealTargets(f.manager) ==
          std::vector{key(f.unit), key(foreign), key(early), key(late)}, "center then adjacent directions");
    f.reported.clear();
    f.events.clear();
    f.trace.clear();
    f.rules.observer_can_see = [](Id owner) { return owner == 0; };
    f.rules.local_visibility = [](PlotCoord location) { return location == center; };
    f.rules.healed = [&](const Unit& actor, Id count) {
        check(count == 4 && actor.religion.GetReligiousHealCharges() == 1 &&
              f.manager.unit.CanMove() && late.health.damage == 2, "signal after charge before moves");
        f.trace += "signal ";
    };
    handler.Start(f.manager, {}, data);
    check(data.action && !data.remove && !f.manager.unit.CanMove() && f.unit.health.damage == 0 &&
          other.health.damage == 42 && weak.health.damage == 42 && different_layer.health.damage == 10 &&
          foreign.health.damage == 2 && early.health.damage == 2 && late.health.damage == 2, "heal and finish");
    check(f.events == std::vector<ops::Event>{{position, 0, center.x, center.y}, {effect, 0xfc565fbe, 1},
              {effect, 0x8cda1c06, 1}, {effect, 0x8cda1c06, 1}, {effect, 0x8cda1c06, 0},
              {effect, 0x8cda1c06, 0}, {changed, 0, 1, 2}} && f.reported[3] == key(foreign) &&
          f.trace == "event event damage event damage event damage event damage event event signal ",
          "reports include component and visibility even for hidden targets");
    f.unchanged_rng();

    Scenario g(apostle);
    const auto request = ReligiousHeal::MakeRequest(g.context);
    check(g.manager.Execute(request) == ops::Result::rejected_removed && g.manager.GetQueue().empty(),
          "rejected operation removed");
    g.unit.religion.ChangeReligiousHealCharges(-1, g);
    g.unit.health.damage = 50;
    check(g.manager.Execute(request) == ops::Result::started && g.unit.operations.IsDelayedDeath() &&
          g.unit.health.damage == 10 && g.unit.religion.GetReligiousHealCharges() == 0 &&
          g.manager.GetQueue().size() == 1, "last charge leaves node pending on delayed death");
    g.unchanged_rng();

    Scenario signal(apostle);
    signal.unit.religion.ChangeReligiousHealCharges(-1, signal);
    signal.unit.health.damage = 20;
    signal.rules.healed = [&](const Unit& actor, Id count) {
        check(count == 1 && actor.religion.GetReligiousHealCharges() == 0, "last charge visible to listener");
        signal.unit.religion.ChangeReligiousHealCharges(1, signal);
    };
    ReligiousHeal{signal.rules}.Start(signal.manager, {}, data);
    check(!signal.unit.operations.IsDelayedDeath() && !signal.manager.unit.CanMove() &&
          signal.unit.religion.GetReligiousHealCharges() == 1, "reread charge after signal");
    signal.unchanged_rng();
}

void condemnation() {
    Scenario f;
    CondemnHeretic base{f.rules};
    XP2CondemnHeretic xp2{f.rules};
    cmd::Values results;
    const auto can = [&](auto& handler, bool preview = false) {
        results = {};
        return handler.CanStart(f.actor, {}, preview, &results);
    };
    check(!can(xp2, true), "no religious unit");
    f.target(0, 2);
    check(!can(base, true) && !can(xp2, true), "self only");
    f.target(1, 1);
    f.target(1, 2);
    f.target(1, 9);
    f.religions.EditReligion(2)->SetCondemnProhibited(true);
    check(can(base, true) && can(xp2, true), "foreign visible irrespective of eligibility");
    check(!can(base) && results.strings.at(failures).size() == 1, "base checks war before religion");
    check(!can(xp2) && results.strings.at(failures) == std::vector<std::string_view>{
          "LOC_UNITCOMMAND_CONDEMN_HERETIC_BANNED_WORLD_CONGRESS",
          "LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION",
          "LOC_UNITCOMMAND_CONDEMN_HERETIC_STARTED_THIS_RELIGION"}, "ordered and distinct reasons");
    f.war = true;
    check(can(xp2) && results.strings.empty() && can(base), "missing religion counts for admission");
    auto& u = f.manager.unit;
    u.embarked = true;
    check(!can(xp2, true), "embarked without ability");
    u.fight_while_embarked = true;
    check(can(xp2) && !can(base, true), "expansion embarkation exception");
    u.domain = 1;
    check(!can(xp2, true), "domain 1");
    u.domain = 2;
    u.activity = ops::sleep;
    check(!can(xp2, true), "human activity");
    f.context.unit_human = false;
    check(can(xp2), "AI activity ignored");
    u.remaining_q8 = 0;
    check(!can(xp2, true), "immobile");
    u.remaining_q8 = 256;
    u.combat = 0;
    check(!can(xp2, true), "noncombat");
    u.combat = 20;
    f.unit.operations.delayed_death = true;
    check(!can(xp2, true), "delayed death");
    f.unchanged_rng();

    Scenario g;
    auto& victim = g.target(1, 2);
    auto& city = g.city(1, 44, {1, 4}).faith;
    city.entries.push_back({1, 0, 110 * 256});
    auto request = CondemnHeretic::MakeRequest(g.commands);
    g.commands.Execute(g.actor, request);
    check(!victim.operations.IsDelayedDeath() && g.manager.unit.CanMove() && g.events.empty(),
          "peaceful command rejected");
    auto* data = g.religions.EditReligion(2);
    data->SetCondemnProhibited(true);
    g.war = true;
    check(!g.commands.CanStart(g.actor, request), "Congress ban blocks war");
    g.war = false;
    data->ChangeAnyoneCondemnsFavor(5);
    check(g.commands.CanStart(g.actor, request), "positive favor precedes ban and war");
    g.rules.observer_can_see = [](Id) { return true; };
    g.rules.notify = [&](Notice n) {
        check(n.type == 0x3f11d594 && n.victim == key(victim) && n.actor == key(g.unit) &&
              n.location == center && victim.operations.IsDelayedDeath() && !victim.operations.location.IsValid() &&
              city.entries.front().pressure == 200 * 256, "notification after removal before pressure");
        g.trace += "notice ";
    };
    g.congress.favor_changed = [&](Id, Id amount, Id reason) {
        check(amount == 5 && reason == 1 && g.manager.unit.CanMove() &&
              city.entries.front().pressure == 75 * 256, "favor after pressure before finish");
        g.trace += "favor ";
    };
    g.commands.Execute(g.actor, request);
    check(g.trace == "event death sight notice favor event " && !g.manager.unit.CanMove() &&
          g.events.back() == ops::Event{cmd::command_started, condemn} && g.congress.favor_earned == 5 &&
          city.majority == 1 && g.responsible == std::vector<Id>{0}, "XP2 command, pressure and favor");
    g.unchanged_rng();

    Scenario h;
    auto& missing = h.target(1, 8);
    h.war = true;
    XP2CondemnHeretic{h.rules}.Start(h.actor, {});
    check(!missing.operations.IsDelayedDeath() && !h.manager.unit.CanMove(),
          "XP2 start skips unresolved religion but finishes");
    h.manager.unit.remaining_q8 = 256;
    CondemnHeretic{h.rules}.Start(h.actor, {});
    check(missing.operations.IsDelayedDeath() && !h.manager.unit.CanMove(), "base war path");
    h.unchanged_rng();

    Scenario prohibited;
    auto& banned = prohibited.target(1, 2);
    prohibited.war = true;
    prohibited.religions.EditReligion(2)->SetCondemnProhibited(true);
    XP2CondemnHeretic{prohibited.rules}.Start(prohibited.actor, {});
    check(banned.operations.IsDelayedDeath(), "direct start skips prohibition check");

    for (bool expansion : {false, true}) {
        Scenario stack;
        auto& first = stack.target(1, 2);
        auto& skipped = stack.target(1, 2);
        auto& last = stack.target(1, 2);
        stack.war = true;
        std::vector<Occupant> notices;
        stack.rules.notify = [&](Notice notice) { notices.push_back(notice.victim); };
        if (expansion) XP2CondemnHeretic{stack.rules}.Start(stack.actor, {});
        else CondemnHeretic{stack.rules}.Start(stack.actor, {});
        check(first.operations.IsDelayedDeath() && !skipped.operations.IsDelayedDeath() &&
              last.operations.IsDelayedDeath() && notices == std::vector{key(first), key(last), key(last)},
              "cached end sees shifted slot and unchanged tail");
        stack.unchanged_rng();
    }
}

void dissent_command() {
    Scenario f;
    SpreadDissent spread{f.rules};
    cmd::Request request;
    check(SpreadDissent::MakeRequests(f.commands, {5, 8}, request), "request remote location");
    const auto can = [&](bool preview) { return spread.CanStart(f.actor, request, preview, nullptr); };
    check(!can(true), "requires action charge");
    f.unit.action_charges = 2;
    f.commands.hold_cycling.clear();
    check(!can(true), "missing command definition");
    f.commands.hold_cycling[dissent] = false;
    f.ability = false;
    check(!can(true), "ability required");
    f.ability = true;
    f.manager.unit.remaining_q8 = 0;
    check(!can(true), "must move");
    f.manager.unit.remaining_q8 = 256;
    cmd::Values values;
    check(can(true) && !spread.CanStart(f.actor, request, false, &values) &&
          values.strings.at(failures).front() == "LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY",
          "preview skips center search");
    const auto* nearby = f.map.GetAdjacentPlot(center, 5);
    auto& district = f.cities.plots.at(nearby->index);
    district.owner = 0;
    district.district = 7;
    bool found = false;
    spread.InspectTarget(f.unit, *nearby, found);
    check(!found, "own center");
    district.owner = 1;
    district.district = 6;
    spread.InspectTarget(f.unit, *nearby, found);
    check(!found, "ordinary district");
    district.district = 7;
    spread.InspectTarget(f.unit, *nearby, found);
    check(found && can(false), "adjacent foreign center without war");
    spread.Start(f.actor, request);
    auto& city = f.city(0, 9, {4, 4});
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
    tile.purchased = WorkerCityID{0, 8};
    spread.Start(f.actor, request);
    tile.purchased = city.key;
    tile.working = WorkerCityID{1, 8};
    spread.Start(f.actor, request);
    check(f.events.empty() && f.unit.GetActionCharges() == 2, "missing owner, missing city, zero damage");
    f.manager.unit.modifiers.ChangeDirectLoyaltyDamage(12);
    f.unit.operations.SetNeedsMovementCompletion(true);
    f.commands.Execute(f.actor, request);
    check(city.identity.GetLoyalty() == 88 * 256 && city.identity.GetLastLoyaltyChnage() == -12 * 256 &&
          !f.manager.unit.CanMove() && !f.unit.operations.GetNeedsMovementCompletion() &&
          f.formation.formation.has_moved && f.unit.GetActionCharges() == 1,
          "purchased city, Q8 damage and formation completion");
    check(f.events == std::vector<ops::Event>{{ops::EventType(0x45b517d6), 0, -12, {}, city.view.location},
          {ops::EventType::activity, 0, 0x3f4e561a}, {ops::EventType::started, dissent, 0},
          {changed, 0, 1, 2}, {ops::EventType::movement_completed, 0, {}, {}, center},
          {cmd::command_started, dissent}}, "reports and charge order");
    f.unchanged_rng();

    f.events.clear();
    f.manager.unit.remaining_q8 = 256;
    f.unit.religion.SetRelicUponDeath(relics::martyred_apostle);
    relics::Rules definitions{4, {0}, {{4}}, {{8, 4}}};
    definitions.buildings.resize(1);
    relics::Culture culture{f.gameplay, definitions};
    CityBuildings buildings{{{13}}};
    relics::Buildings sites[]{{city.identity, buildings, {{0, {{8}}}}}};
    relics::Player relics{f.grants.State(0).religion, f.map, culture, sites};
    f.rules.relics = [&](Id owner) -> const c6::relics::Player& {
        check(owner == 0 && !f.unit.operations.IsDelayedDeath() &&
              f.events.back().type == depleted, "relic before removal");
        return relics;
    };
    f.gameplay.Initialize(3);
    spread.Start(f.actor, request);
    check(f.unit.operations.IsDelayedDeath() && f.unit.GetActionCharges() == 0 &&
          f.events.back().type == cmd::command_started && sites[0].GetGreatWorkInSlot(0, 0) == 0 &&
          culture.works.size() == 1 && culture.works[0].name == "LOC_RELIGION_MARTYRED_APOSTLE" &&
          f.gameplay.GetCallCount() == 1 && f.gameplay.GetSeed() == 0xc5531b80 &&
          f.map_rng.GetCallCount() == 0, "last charge creates relic with one draw before delayed death");
}
} // namespace

int main() {
    registration();
    ::modifiers();
    pressure();
    healing();
    condemnation();
    dissent_command();
}

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::CondemnHeretic
// XP2 test 0x2d7f970
void test_0x2d7f970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::SpreadDissent
// XP2 test 0x2d914e0
void test_0x2d914e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d914e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::CondemnHeretic
// XP2 test 0x2d930e0
void test_0x2d930e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d930e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ReligiousHeal
// XP2 test 0x2da8ab0
void test_0x2da8ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da8ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneCondemnsFavor
// XP2 test 0x2437430
void test_0x2437430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437430";
}
// XP2 test 0x25e5430
void test_0x25e5430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e5430";
}
// XP2 test 0x23cd9a0
void test_0x23cd9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd9a0";
}
// XP2 test 0x23cd9b0
void test_0x23cd9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnoreCombat
// XP2 test 0x2435b90
void test_0x2435b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435b90";
}
// XP2 test 0x257c2d0
void test_0x257c2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257c2d0";
}
// XP2 test 0x23a3560
void test_0x23a3560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3560";
}
// XP2 test 0x23a3570
void test_0x23a3570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousCombatBonus
// XP2 test 0x2435bf0
void test_0x2435bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435bf0";
}
// XP2 test 0x257d2f0
void test_0x257d2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257d2f0";
}
// XP2 test 0x23a37e0
void test_0x23a37e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a37e0";
}
// XP2 test 0x23a37f0
void test_0x23a37f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a37f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCondemnProhibited
// XP2 test 0x2437810
void test_0x2437810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437810";
}
// XP2 test 0x25efaa0
void test_0x25efaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25efaa0";
}
// XP2 test 0x23cfa80
void test_0x23cfa80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cfa80";
}
// XP2 test 0x23cfa90
void test_0x23cfa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cfa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousCombatLoss
// XP2 test 0x24328e0
void test_0x24328e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24328e0";
}
// XP2 test 0x24a99a0
void test_0x24a99a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a99a0";
}
// XP2 test 0x2353980
void test_0x2353980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353980";
}
// XP2 test 0x2353990
void test_0x2353990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDirectLoyaltyDamage
// XP2 test 0x2436520
void test_0x2436520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436520";
}
// XP2 test 0x2594880
void test_0x2594880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2594880";
}
// XP2 test 0x23a9350
void test_0x23a9350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9350";
}
// XP2 test 0x23a9360
void test_0x23a9360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType
// XP2 test 0x24386c0
void test_0x24386c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24386c0";
}
// XP2 test 0x2615900
void test_0x2615900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2615900";
}
// XP2 test 0x23d8740
void test_0x23d8740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8740";
}
// XP2 test 0x23d8750
void test_0x23d8750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8750";
}
#endif // XP2 scaffold
