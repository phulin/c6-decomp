#include "c6/village.hpp"
#include "c6/roster_collections.hpp"

#include "c6/congress.hpp"
#include "c6/espionage.hpp"
#include "c6/governors.hpp"
#include "c6/harvest.hpp"
#include "c6/relations.hpp"
#include "c6/relics.hpp"
#include "c6/trade.hpp"
#include "c6/training.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/visibility.hpp"
#include "c6/upkeep.hpp"
#include "c6/player_bonuses.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::village;

void expect(bool pass, const char* what) {
    if (!pass) throw std::runtime_error(what);
}

struct Fixture : test::ConstructionFixture {
    GoodyHut hut{grants};
    Unit unit{0, 0, 65536};

    Fixture() {
        config.slots[0].status = 1;
        hut.Initialize(0);
        unit.operations.location = p->location;
    }
};

void lifecycle() {
    Fixture f;
    f.game.players[7].id = 7;
    GoodyHut fresh(f.grants, &f.game.players[7]);
    expect(fresh.parent == &f.game.players[7] && fresh.owner == 7 && fresh.player_goodies.empty() &&
           fresh.archive_id == initialization::none, "parent saved before goody definitions are initialized");
    auto& h = f.hut;
    f.config.slots[7].status = 3;
    h.types.resize(2);
    h.applying = true;
    h.Initialize(7);
    expect(h.owner == 7 && h.archive_id == 0x1b0007 && !h.applying &&
           h.player_goodies == std::vector<Int>{0, 0}, "participant initialized");
    h.player_goodies = {4, -6};
    h.applying = true;
    h.Uninitialize();
    expect(h.owner == 7 && h.archive_id == UINT32_MAX && h.applying &&
           h.player_goodies == std::vector<Int>{4, -6}, "uninitialize only detaches archive");
    h.types.resize(3);
    h.Reset();
    expect(!h.applying && h.player_goodies == std::vector<Int>{0, 0, 0} &&
           h.archive_id == UINT32_MAX, "clear and resize");
    h.Initialize(7, false);
    expect(h.archive_id == UINT32_MAX, "explicit participant flag takes precedence");
    h.types.clear();
    h.Initialize(2);
    expect(h.owner == 2 && h.archive_id == UINT32_MAX && h.player_goodies.empty(),
           "nonparticipant initialized");
}

void start_era() {
    Fixture f;
    f.hut.ignore_turn = {true, false};
    f.config.eras = {{0xa123, 12}, {0xa456, 4}, {0xa789, 7}};
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "no configured era");
    f.config.start_era = 0xa123;
    expect(f.hut.GetIgnoreGoodyHutTurn(), "hashed era resolves to index");
    f.config.start_era = 1;
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "false flag");
    f.config.start_era = 0;
    expect(f.hut.GetIgnoreGoodyHutTurn(), "direct era index");
    f.config.start_era = 0xa789;
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "missing StartEra row");
}

void upgrades() {
    Fixture f;
    f.grants.types.resize(4);
    f.grants.types[0].upgrades = {1, 2, 3};
    f.grants.types[1].tech = f.grants.types[2].tech = 0;
    f.grants.types[2].civic = 0;
    f.techs.definitions = {{40, 1}};
    f.culture.definitions = {{20, 2}};
    f.config.eras = {{0x1234, 3}, {0x2345, 5}, {0x3456, 4}};
    f.game.players[0].era = 0;
    auto& u = f.unit;
    auto& h = f.hut;
    expect(h.GetUpgradeUnitTypeForGoodyHut(nullptr) == -1 && !h.CanUpgradeUnitWithGoodyHut(&u),
           "noncombatant excluded");
    u.health.combat = 20;
    u.health.barbarian = true;
    expect(!h.CanUpgradeUnitWithGoodyHut(&u), "barbarian excluded");
    u.health.barbarian = false;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 2 && h.CanUpgradeUnitWithGoodyHut(&u),
           "first eligible upgrade, civic overrides technology");
    f.config.eras[2].chronology = 5;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 3, "no prerequisites mean chronology zero");
    f.grants.types[0].upgrades.pop_back();
    expect(!h.CanUpgradeUnitWithGoodyHut(&u), "two eras ahead");
    f.config.eras[0].chronology = 4;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 1, "one era ahead, no unlock required");
}

struct Veteran : Fixture {
    bool promote = false, notify = false;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{gameplay, 5, {&type, 1}, {}};
    UnitExperience xp{unit, unit.health, promotions, promote, notify};
    Experience experience{xp};
    Veteran() {
        hut.experience = [&](const Unit& u) -> Experience& {
            expect(&u == &unit, "resolve active unit");
            return experience;
        };
    }
};

void experience_modifiers() {
    Veteran f;
    auto& e = f.experience;
    expect(e.CanEarnExperience(), "missing XP2 row");
    e.xp2_can_earn = false;
    expect(!e.CanEarnExperience(), "XP2 veto");
    e.xp2_can_earn = true;
    e.can_earn = false;
    expect(!e.CanEarnExperience(), "base veto");
    e.can_earn = true;
    f.xp.at_threshold = true;
    expect(!e.CanEarnExperience(), "promotion pending");
    e.general_q8 = 320;
    e.government_bonus = 10;
    e.attacking_percent_q8 = -10 * 256;
    expect(e.GetExperienceModifier(false) == 345 && e.GetExperienceModifier(true) == 319,
           "government and attack percentages are floored separately");
    expect(f.xp.general_q8 == 320 && f.xp.attacking_q8 == -2560, "shared unit modifiers");
    f.xp.Reset();
    expect(e.GetExperienceModifier(true) == 281 && e.CanEarnExperience(),
           "reset reaches village and combat view, retaining government bonus");
    player_effects::Bonuses bonuses{f.game.players[0]};
    bonuses.policies = &f.grants.State(0).policies;
    bonuses.flat = {{0xc819e0a3, 50}};
    e.bonuses = &bonuses;
    expect(e.GetExperienceModifier(false) == 384, "live government experience bonus");
    f.grants.State(0).policies.anarchy_end = 1;
    expect(e.GetExperienceModifier(false) == 256, "anarchy suppresses government experience bonus");
}

void eligibility() {
    Veteran f;
    auto& h = f.hut;
    Plot tile{f.p->location};
    SubType row{1, 4};
    expect(!h.IsValid(row, nullptr, nullptr) && !h.IsValid(row, nullptr, &tile),
           "no actor or unowned tile");
    tile.owner = 1;
    row.requires_unit = true;
    expect(!h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, &tile), "unit takes precedence");
    row.requires_unit = false;
    f.grants.economic = Economic{150};
    row.turn = 5;
    f.game.SetCurrentGameTurn(6);
    expect(!h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, nullptr), "below scaled turn");
    f.game.SetCurrentGameTurn(7);
    expect(h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, nullptr), "truncated minimum");
    f.game.SetCurrentGameTurn(0);
    f.config.eras = {{100, 0}};
    f.config.start_era = 0;
    h.ignore_turn = {true};
    row.min_one_city = true;
    f.game.players[1].city_order.push_back(60);
    expect(h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, &tile), "actor city count");
    f.game.players[0].city_order.push_back(42);
    row.experience = true;
    f.xp.at_threshold = true;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "experience gate");
    f.xp.at_threshold = false;
    row.heal = 3;
    f.unit.health.damage = 32;
    expect(!h.IsValid(row, &f.unit, &tile), "below heal threshold");
    f.unit.health.damage = 33;
    expect(h.IsValid(row, &f.unit, &tile), "integer division of max hit points");
    row.upgrade = true;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "upgrade gate");

    trade::Manager routes{f.map};
    h.trade = &routes;
    routes.players[0].capacity = 0;
    row = {.index = 1, .weight = 4, .trader = true};
    expect(!h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, &tile), "no trade capacity");
    ++routes.players[0].capacity;
    expect(h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, &tile), "parent trade capacity");

    diplomacy::DiplomaticRelations relations(4);
    diplomacy::PlayerDiplomacy owner, minor;
    owner.player = 0;
    minor.player = 2;
    relations.players[0] = &owner;
    relations.players[2] = &minor;
    h.relations = &relations;
    row.city_state = true;
    f.game.lists.minors = {2};
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "unmet city-state");
    relations.SetHasMet(0, 2, 1);
    expect(h.IsValid(row, &f.unit, &tile), "met living minor");
    f.game.lists.minors.clear();
    expect(!h.IsValid(row, &f.unit, &tile), "minor no longer alive");

    row.city_state = false;
    row.strategic_resources = true;
    h.plots = &f.yields;
    PlayerResources stock(Economic{100}, {std::nullopt, ResourceConsumption{true, 1, 1, 50}});
    h.resources[0] = &stock;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "requires strategic class");
    f.defs.resources[1].class_hash = initialization::MakeHash("RESOURCECLASS_STRATEGIC");
    f.defs.resources[1].tech = 0;
    f.techs.definitions = {{40, 0}};
    research::PlayerTechs player(f.techs);
    f.viewer.techs = &player;
    f.yields.techs = &f.techs;
    expect(!h.IsValid(row, &f.unit, &tile), "hidden strategic resource");
    f.viewer.unlocked[1] = true;
    stock.Stock()[1].amounts[0] = 50;
    expect(!h.IsValid(row, &f.unit, &tile), "at cap");
    stock.Stock()[1].reserved = 1;
    expect(h.IsValid(row, &f.unit, &tile), "reservation lowers owned amount");
    expect(f.gameplay.calls == 0, "eligibility draws nothing");
}

void selection() {
    Veteran f;
    auto& h = f.hut;
    h.types = {{1, -1, {{4, 0}, {17, 1}, {5, 3}}}, {1, 42, {{9, 1}}}, {50, 43, {{3, 1}}}};
    h.Reset();
    h.player_goodies[0] = 1;
    auto draw = [&] {
        f.gameplay.Initialize(13);
        const auto* result = h.GetNewType(&f.unit, nullptr, 42);
        expect(f.gameplay.calls == 2 && f.gameplay.seed == 0xb61dedd3, "two gameplay draws");
        return result;
    };
    expect(draw() == &h.types[0].subtypes[2] && h.player_goodies == std::vector<Int>{2, 0, 0},
           "3 / 2 rounds to 2, local reference index selects global subtype 5");
    expect(draw() == &h.types[1].subtypes[0] && h.player_goodies == std::vector<Int>{2, 1, 0},
           "repeated category falls to 1, exact boundary selects next category");
    h.types[0].weight = -1;
    h.types[1].subtypes[0].weight = 0;
    expect(!h.GetNewType(&f.unit, nullptr, 42) && f.gameplay.calls == 2,
           "no eligible groups consume no RNG");
    h.types[1].subtypes[0].weight = 1;
    h.types[1].subtypes[0].experience = true;
    h.player_goodies[1] = INT32_MAX;
    int visits = 0;
    h.experience = [&](const Unit&) -> Experience& {
        f.xp.at_threshold = ++visits == 2;
        return f.experience;
    };
    expect(!h.GetNewType(&f.unit, nullptr, 42) && visits == 2 && f.gameplay.calls == 3 &&
           h.player_goodies[1] == INT32_MAX, "second pass revalidates, failed choice leaves count");
    expect(draw() && h.player_goodies[1] == INT32_MIN, "singleton draws and counter wraps");
    h.types[1].subtypes = {{3, 1}, {4, 65536}};
    expect(draw()->index == 3 && h.player_goodies[1] == INT32_MIN + 1,
           "subtype total narrows to unsigned short");
    expect(f.map_rng.calls == 0, "map stream untouched");
}

void yield_grant() {
    Fixture f;
    auto& gold = f.grants.State(0).treasury;
    f.hut.plots = &f.yields;
    f.grants.economic = Economic{150};
    GrantYield reward;
    expect(reward.Initialize() && !reward.amount && !reward.scale && reward.yield == -1 &&
           reward.Initialize(-257, false, 3) && reward.amount == -2 && reward.yield == 3 &&
           reward.Initialize(25 * 256 + 100, true, f.defs.types.gold), "whole amount, scale and yield");
    expect(!reward(f.hut, {0}) && reward.amount == 37 && gold.GetGoldBalance() == 37 * 256,
           "yield effect mutates its integer amount before granting Q8");
    reward.scale = false;
    reward(f.hut, {0});
    expect(!reward.Remove() && !reward.SupportsRemove() && gold.GetGoldBalance() == 74 * 256,
           "unscaled second grant cannot be reversed");
}

void rate_grant() {
    Fixture f;
    f.hut.plots = &f.yields;
    f.defs.yields = {{plot_yield::food}, {plot_yield::production}, {plot_yield::gold},
                     {plot_yield::science}, {plot_yield::culture}, {plot_yield::faith}};
    auto& owner = f.grants.State(0);
    influence::PlayerInfluence influence;
    PlayerResources stock{Economic{100}, {}};
    PlayerUpkeep active{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, stock};
    f.game.players[0].upkeep = &active;
    GrantYieldBasedOnCurrentYieldRate give;
    expect(give.Initialize() && give.base == -1 && give.grant == -1 && !give.multiplier_q8 &&
           !give(f.hut, {0}) && !owner.treasury.GetGoldBalance(), "missing arguments");
    active.science.tributaries_q8 = 3 * 256 + 128;
    expect(give.Initialize(f.defs.types.gold, f.defs.types.science, 384) && !give(f.hut, {0}) &&
           owner.treasury.GetGoldBalance() == 5 * 256, "multiply full Q8 science before flooring to gold");
    active.science.tributaries_q8 = 1;
    expect(give.Initialize(f.defs.types.gold, f.defs.types.science, -1) && !give(f.hut, {0}) &&
           !give.Remove() && !give.SupportsRemove() && owner.treasury.GetGoldBalance() == 4 * 256 &&
           !f.gameplay.calls, "negative fractional grant rounds down and persists");
}

struct Health : combat::HealthEffects {
    int changed = 0, cleared = 0;
    void DamageChanged(const combat::MeleeUnit&, Int, Int, Int) override { ++changed; }
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return true; }
    void ClearOperations(combat::MeleeUnit&) override { ++cleared; }
    void UnitHealed(const combat::MeleeUnit&, Int, Int) override { throw std::runtime_error("healed"); }
    void Kill(combat::MeleeUnit&, bool, Int) override { throw std::runtime_error("kill"); }
};

void healing() {
    Fixture f;
    Health health;
    f.hut.health_effects = &health;
    f.unit.health.damage = 70;
    AdjustUnitHeal heal{50};
    const Subject target{0, &f.unit};
    expect(!heal(f.hut, target) && f.unit.health.damage == 20 && !health.cleared, "partial heal");
    heal(f.hut, target);
    heal(f.hut, target);
    expect(f.unit.health.damage == 0 && health.changed == 2 && health.cleared == 1,
           "full heal clears operation once");
}

void experience_grant() {
    Veteran f;
    Subject target{0, &f.unit};
    AdjustUnitGrantExperience grant;
    expect(grant.Initialize() && !grant.amount && grant.Initialize(767) && grant.amount == 2 &&
           !grant.SupportsRemove() && !grant.Remove(), "grant XP arguments and removal");
    f.experience.can_earn = false;
    expect(!grant(f.hut, target) && !f.xp.points, "ineligible unit");
    f.experience.can_earn = true;
    grant(f.hut, target);
    expect(f.xp.points == 2 && !f.promote, "flat experience");
    expect(grant.Initialize(-1) && grant.amount == -1, "fractional negative fills level");
    grant(f.hut, target);
    expect(f.xp.points == 15 && f.promote && f.notify, "negative fills next threshold");
}

void relic_grant() {
    Fixture f;
    relics::Rules rules{4, {0}, {{4}, {4}}, {{8, 4}}};
    rules.buildings.resize(1);
    relics::Culture culture{f.gameplay, rules};
    relics::Buildings building{f.city.identity, f.city.buildings, {{0, {{8}}}}};
    relics::Player owner{f.grants.State(0).religion, f.map, culture, {&building, 1}};
    auto& h = f.hut;
    h.relics = &owner;
    SubType row{2, 1};
    row.relic = true;
    Plot tile{f.p->location, 0, 42};
    expect(!h.IsValid(row, &f.unit, nullptr), "no building for relic");
    f.city.buildings.entries[0] = {static_cast<std::int16_t>(f.p->index)};
    expect(h.IsValid(row, &f.unit, nullptr) && h.IsValid(row, nullptr, &tile), "free slot");
    GrantRelic grant;
    expect(grant.Initialize() && !grant.count && grant.source == initialization::none &&
           grant.Initialize(767, "RELIC_SOURCE_TRIBAL_VILLAGE") && grant.count == 2 &&
           grant.source == relics::tribal_village && !grant.SupportsRemove(),
           "relic amount and optional hashed source");
    expect(!grant(h, {0}) && !grant(h, {-1}) && !f.gameplay.calls, "capital required for grant");
    f.game.players[0].capital = f.city.identity.location;
    expect(!grant.Apply(nullptr, &owner) && !grant.Apply(&f.game.players[0], &owner) &&
           !grant.Remove(), "one-shot grant and removal return false");
    expect(culture.works.size() == 1 && culture.works[0].name == "LOC_RELIC_TRIBAL_VILLAGE" &&
           f.gameplay.calls == 1 && !h.IsValid(row, nullptr, &tile), "one draw for one vacancy");
    building.works.front().slots.push_back({8});
    expect(grant.Initialize(-1) && grant.count == -1 && grant.source == initialization::none &&
           !grant(h, {0}) && f.gameplay.calls == 1, "negative grant skips a vacant slot");
    expect(grant.Initialize(256, "RELIC_SOURCE_CITY_STATE") && !grant(h, {0}) &&
           f.gameplay.calls == 2 && culture.works.size() == 2 &&
           culture.works.back().name == "LOC_RELIC_CITY_STATE", "village adapter uses live relic slots");
}

void tech_boost() {
    Fixture f;
    f.techs.definitions = {{40, 0}};
    f.techs.nodes = {{0}};
    f.techs.iteration = {0};
    f.techs.eras = {{0, {0}}};
    f.techs.boosts = {{0, 50}};
    AdjustPlayerRandomTechnologyBoostGoodyHut grant;
    expect(grant.Initialize() && !grant.count && grant.source == 1
        && grant.Initialize(600, "CAPTURED_CITY") && grant.count == 2 && grant.source == 7,
        "technology boost argument conversion");
    std::vector<Int> sources;
    f.grants.State(1).research_effects.boost = [&](auto, Int, Int, Int source) {
        sources.push_back(source);
    };
    expect(!grant(f.hut, {1}) && f.grants.State(1).techs.boost_triggered.at(0) &&
           f.gameplay.calls == 1 && sources == std::vector<Int>{7, 7}, "single technology boost");
    expect(!grant.SupportsRemove() && !grant.Remove() && f.gameplay.calls == 1 &&
           f.grants.State(1).techs.boost_triggered.at(0), "village technology boost persists");
}

void civic_boost() {
    Fixture f;
    f.culture.definitions = {{40, 0}};
    f.culture.nodes = {{0}};
    f.culture.iteration = {0};
    f.culture.eras = {{0, {0}}};
    f.culture.boosts = {{0, 50}};
    AdjustPlayerRandomCivicBoostGoodyHut grant;
    expect(grant.Initialize(-1, "CAPTURED_CITY") && grant.source == 7 && grant.count == -1
        && grant.Initialize(600, "captured_city") && grant.source == 1 && grant.count == 2,
        "civic boost source requires exact match");
    std::vector<Int> sources;
    civics::CivicEffects effects;
    f.grants.State(1).culture.effects = &effects;
    effects.boost = [&](auto, Int, Int, Int source) { sources.push_back(source); };
    expect(!grant(f.hut, {1}) && f.grants.State(1).culture.boost_triggered.at(0) &&
           f.gameplay.calls == 1 && sources == std::vector<Int>{1, 1}, "single civic boost");
    expect(!grant.SupportsRemove() && !grant.Remove() && f.gameplay.calls == 1 &&
           f.grants.State(1).culture.boost_triggered.at(0), "village civic boost persists");
}

void attachments() {
    Fixture f;
    auto& h = f.hut;
    h.plots = &f.yields;
    f.grants.economic = Economic{150};
    SubType row{11, 1};
    row.modifiers.emplace_back(GrantYield{f.defs.types.gold, 25, true});
    std::vector<Subject> seen;
    row.modifiers.emplace_back([&](GoodyHut&, const Subject& s) {
        seen.push_back(s);
        return true;
    });
    Plot tile{f.p->location, 0, 42};
    h.OnUnitGoodyHutTriggered_AttachGameEffects(nullptr, &row);
    h.OnPlotGoodyHutTriggered_AttachGameEffects(nullptr, &row);
    h.OnUnitGoodyHutTriggered_AttachGameEffects(&f.unit, nullptr);
    h.OnPlotGoodyHutTriggered_AttachGameEffects(&tile, nullptr);
    row.index = -1;
    h.OnUnitGoodyHutTriggered_AttachGameEffects(&f.unit, &row);
    h.OnPlotGoodyHutTriggered_AttachGameEffects(&tile, &row);
    row.index = 11;
    tile.city_id = 13;
    h.OnPlotGoodyHutTriggered_AttachGameEffects(&tile, &row);
    expect(seen.empty(), "missing targets or subtypes");
    tile.city_id = 42;
    h.OnUnitGoodyHutTriggered_AttachGameEffects(&f.unit, &row);
    h.OnPlotGoodyHutTriggered_AttachGameEffects(&tile, &row);
    expect(seen.size() == 2 && seen[0].unit == &f.unit && seen[0].location == f.p->location &&
           !seen[1].unit && seen[1].city == 42 && seen[1].location == f.city.identity.location &&
           f.grants.State(0).treasury.GetGoldBalance() == 74 * 256, "fresh unit and city effects");
}

void application() {
    Veteran f;
    auto& hut = f.hut;
    auto& u = f.unit;
    u.operations.SetNeedsMovementCompletion(true);
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(hut.applying && !f.gameplay.calls && u.operations.GetNeedsMovementCompletion(),
           "no selection leaves the guard set and movement pending");
    hut.types = {{1, 9, {{12, 5}}}};
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(!f.gameplay.calls, "latched guard prevents selection");
    hut.Reset();
    hut.plots = &f.yields;
    auto& row = hut.types[0].subtypes[0];
    row.type_hash = 35;
    row.subtype_hash = 48;
    row.modifiers.emplace_back(AdjustUnitGrantExperience{3});
    std::vector<Int> order;
    hut.complete_movement = [&](Unit& actor) {
        expect(actor.operations.GetNeedsMovementCompletion() && hut.player_goodies[0] == 1 &&
               hut.applying && f.gameplay.calls == 2, "movement completion follows selection");
        actor.operations.SetNeedsMovementCompletion(false);
        order.push_back(1);
    };
    hut.unit_triggered = [&](Unit& actor, const SubType& subtype) {
        expect(subtype.index == 12 && &actor == &u && f.xp.points == 3, "unit signal");
        hut.ApplyGoodyHut(&actor, nullptr, 9);
        order.push_back(2);
    };
    hut.report = [&](Report r) {
        expect(hut.applying && r.target.unit == &u && r.type_hash == 35 && r.subtype_hash == 48 &&
               f.xp.points == 10, "report follows modified recon experience");
        order.push_back(3);
    };
    hut.recon_types.insert(0);
    f.experience.general_q8 = 384;
    f.game.AllocateInstance(0);
    f.config.slots[0].SetAsHuman();
    Plot tile{f.p->location, 0, 42};
    hut.ApplyGoodyHut(&u, &tile, 9);
    expect(order == std::vector<Int>{1, 2, 3} && !hut.applying && f.gameplay.calls == 2,
           "unit before plot, recursive activation blocked");
    hut.complete_movement = {};
    hut.unit_triggered = {};
    hut.report = {};
    f.config.slots[0].SetAsAI();
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(f.xp.points == 13, "AI gets only the modifier");
    row.modifiers = {GrantYield{f.defs.types.gold, 5, false}};
    hut.plot_triggered = [&](const Plot& p, const SubType& subtype) {
        expect(&p == &tile && subtype.index == 12, "plot signal");
        order.push_back(4);
    };
    hut.report = [&](Report r) {
        expect(!r.target.unit && r.target.city == 42, "report uses city");
        order.push_back(5);
    };
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    tile.city_id = 99;
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    tile.city_id = UINT32_MAX;
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    expect(order == std::vector<Int>{1, 2, 3, 4, 5} && hut.player_goodies[0] == 5 &&
           f.gameplay.calls == 10 && !hut.applying &&
           f.grants.State(0).treasury.GetGoldBalance() == 5 * 256, "only resolved city gets effects");
}

// Selected endpoints in c6-re/artifacts/linux-village-research-boost/native-{1,2,3}.
// Preserve all seven category positions. Include the eligible subtype in each
// of the three nonempty groups after resolving turn, city, contact and damage.
void archived_entries() {
    struct Entry {
        Hash seed, calls, after_seed, after_calls;
        Int group, xp;
    };
    for (const Entry entry : {Entry{0x405053c0, 614, 0x06aff03e, 616, 3, 40},
                              Entry{0xfebe2ca5, 612, 0xb8d3e488, 615, 4, 20},
                              Entry{0x2b40c539, 614, 0x997a752c, 617, 0, 20}}) {
        Veteran f;
        auto& h = f.hut;
        f.game.AllocateInstance(0);
        f.config.slots[0].SetAsHuman();
        f.game.SetCurrentGameTurn(3);
        f.unit.id = 196610;
        f.unit.health.id = f.unit.id;
        f.unit.operations.location = {14, 21};
        f.xp.points = 15;
        f.xp.level = 2;
        h.recon_types = {f.unit.type};
        h.types.resize(7, {100, 9});
        h.types[0].subtypes = {{.index = 2, .weight = 55,
            .modifiers = {AdjustPlayerRandomCivicBoostGoodyHut{1}}}};
        h.types[3].subtypes = {{.index = 11, .weight = 20, .requires_unit = true, .experience = true,
            .modifiers = {AdjustUnitGrantExperience{20}}}};
        h.types[4].subtypes = {{.index = 15, .weight = 55,
            .modifiers = {AdjustPlayerRandomTechnologyBoostGoodyHut{1}}}};
        h.Reset();
        f.techs.definitions.resize(77);
        f.culture.definitions.resize(61);
        for (Int id = 0; id <= 10; ++id) {
            f.techs.definitions[id] = {id < 3 ? 25 : id < 8 ? 50 : 80, 0};
            f.techs.nodes.push_back({id});
            f.techs.iteration.push_back(id);
            if (id >= 3) f.techs.boosts.push_back({id, 40});
            if (id > 6) continue;
            f.culture.definitions[id] = {id < 3 ? 40 : id == 3 || id == 6 ? 50 : 70, 0};
            f.culture.nodes.push_back({id});
            f.culture.iteration.push_back(id);
            if (id > 0) f.culture.boosts.push_back({id, 40});
        }
        f.techs.eras = {{0, f.techs.iteration}};
        f.culture.eras = {{0, f.culture.iteration}};
        auto& state = f.grants.State(0);
        state.techs.Reset(f.techs);
        state.culture = civics::PlayerCulture{f.culture};
        state.techs.queue = state.culture.queue = {0};
        state.techs.TriggerBoost(f.techs, 4);
        f.gameplay.Initialize(entry.seed);
        f.gameplay.calls = entry.calls;
        h.ApplyGoodyHut(&f.unit, nullptr, 9);
        std::vector<Int> expected(7);
        expected[entry.group] = 1;
        expect(h.player_goodies == expected && !h.applying, "archived category counters");
        expect(f.gameplay.seed == entry.after_seed && f.gameplay.calls == entry.after_calls,
               "archived RNG endpoints");
        expect(f.xp.points == entry.xp && f.xp.level == 2, "archived Scout XP");
        expect(state.techs.boost_triggered[9] == (entry.group == 4) &&
               state.techs.progress_q8[9] == (entry.group == 4 ? 7936 : 0) &&
               state.techs.queue == std::vector<Int>{0}, "Bronze Working progress");
        expect(state.culture.boost_triggered[4] == (entry.group == 0) &&
               state.culture.progress_q8[4] == (entry.group == 0 ? 6912 : 0) &&
               state.culture.queue == std::vector<Int>{0}, "State Workforce progress");
    }
}

void envoy() {
    Fixture f;
    influence::PlayerInfluence player;
    GrantInfluenceToken grant{player};
    expect(grant.Initialize(511) && grant.amount == 1 && !grant(f.hut, {0}) &&
           player.tokens_to_give == 1 && !player.IsGivingTokensConsidered(), "unassigned envoy");
    expect(!grant.SupportsRemove() && !grant.Remove() && player.tokens_to_give == 1,
           "removal leaves the granted token");
    expect(grant.Initialize(-1) && grant.amount == -1 && !grant(f.hut, {0}) &&
           !player.tokens_to_give && grant.Initialize() && !grant.amount,
           "signed Q8 amount floors and an omitted amount resets to zero");
}

void favor() {
    Fixture f;
    congress::Player player;
    player.id = 0;
    AddFavor grant{player, 20};
    expect(grant(f.hut, {0}) && player.favor == 20, "ordinary favor");
    grant.emergency = true;
    player.ChangeEmergencyMemberFavorModifier(13);
    expect(grant(f.hut, {0}) && player.favor == 42, "emergency favor truncates");
}

void technology() {
    Fixture f;
    f.techs.definitions = {{10}, {20}, {30}};
    f.techs.nodes = {{0}, {1}, {2, true, -256, {1}}};
    f.techs.iteration = {-1, 1, 0, 2, 9};
    f.hut.GrantRandomTechs(1, 5);
    const auto& techs = f.grants.State(1).techs;
    expect(techs.acquired == std::vector<bool>{true, true, false} && f.gameplay.calls == 2,
           "snapshot excludes newly eligible technologies");
    GrantPlayerRandomTechnology grant{1};
    expect(!grant(f.hut, {-1}) && grant(f.hut, {1}) && techs.acquired[2] &&
           f.gameplay.calls == 3, "new technology eligible on next grant");
}

void strategic() {
    Fixture f;
    f.hut.plots = &f.yields;
    const auto strategic = initialization::MakeHash("RESOURCECLASS_STRATEGIC");
    f.defs.resources = {{0, strategic, "", 0}, {1, strategic, "", 1}, {2, strategic, "", 1}};
    f.viewer.unlocked = {true, true, true};
    f.techs.definitions = {{10, 1}, {10, 0}};
    f.techs.eras = {{5}, {3}};
    ResourceConsumption row{true, 1, 1, 50};
    PlayerResources stock(Economic{100}, {row, row, row});
    f.hut.resources[0] = &stock;
    stock.Stock()[2].amounts[0] = 45;
    AdjustMostAdvancedStrategicResourceCount grant;
    expect(grant.Initialize(-257) && grant.amount == -2 && grant.Initialize() && grant.amount == 0 &&
           grant.Initialize(20 * 256 + 128), "whole strategic grant");
    expect(grant(f.hut, {0}) && stock.Stock()[2].amounts[0] == 65,
           "last tied advanced resource, no immediate cap clamp");
    expect(grant(f.hut, {0}) && stock.Stock()[1].amounts[0] == 20, "skip full stock");
    stock.Stock()[1].amounts[0] = stock.Stock()[0].amounts[0] = 50;
    expect(!grant(f.hut, {0}) && !grant.Remove() && !grant.SupportsRemove() &&
           stock.Stock()[2].amounts[0] == 65, "none eligible, earlier grants persist");
}

struct Operations : skip_turn::Effects {
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void Send(Int, Hash, skip_turn::Event) override { ++changes; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
    Int changes = 0;
};

void replacement() {
    Fixture f;
    auto& h = f.hut;
    f.config.eras = {{0x12345, 0}};
    f.game.players[0].era = 0;
    f.grants.types.resize(3);
    for (Int i = 0; i < 3; ++i) {
        auto& type = f.grants.types[i];
        type.hash = 0x12345 + i;
        type.combat = 20 + i;
        if (i != 2) type.upgrades.push_back(i + 1);
    }
    f.grants.plot = [](const Unit&, const Map::Plot&) { return initialization::PlacementPlot{}; };
    auto* first = f.grants.InitUnit(0, 0, f.p->location);
    auto& player = f.grants.State(0);
    player.movement.units.at(first->id).embarked = true;
    first->build_charges = 2;
    first->health.damage = 20;
    first->promotions = {0, 2};
    Health health;
    h.health_effects = &health;
    PromotionType definitions[3]{};
    PromotionUnitType types[3]{};
    PlayerPromotions promotions{f.gameplay, 5, types, definitions};
    struct Flags { bool can = false, notify = false; };
    std::map<Hash, Flags> flags;
    std::map<Hash, UnitExperience> xp;
    std::map<Hash, Experience> views;
    std::vector<Int> levels;
    h.experience = [&](const Unit& unit) -> Experience& {
        auto& state = flags[unit.id];
        auto& live = player.units.at(unit.id);
        auto& data = xp.try_emplace(unit.id, live, live.health, promotions,
                                   state.can, state.notify).first->second;
        data.report = [&](Hash type, Int value) {
            if (type == 0xa038d885) levels.push_back(value);
        };
        return views.try_emplace(unit.id, data).first->second;
    };
    auto& initial = h.experience(*first).state;
    initial.level = 2;
    initial.points = 19;
    initial.can_promote = true;
    unit_lifetime::Manager lifetime{f.cities};
    Operations ops;
    Upgrade upgrade{f.builder, lifetime, &ops};
    f.plot.improvement = 9;
    expect(!upgrade.GoodyHutUpgradeUnit(h, nullptr), "null upgrade");
    Unit* next = upgrade.GoodyHutUpgradeUnit(h, first);
    expect(next && next != first && first->operations.delayed_death && f.plot.improvement == -1 &&
           next->type == 1 && next->health.damage == 20 && next->processed_turn &&
           player.movement.units.at(next->id).embarked && next->build_charges == 2 &&
           next->promotions == first->promotions, "replacement transfers unit state");
    expect(xp.at(next->id).points == 19 && xp.at(next->id).level == 2 &&
           xp.at(next->id).can_promote && xp.at(next->id).at_threshold &&
           levels == std::vector<Int>{2} && ops.changes == 1, "replacement experience and charges");
    AdjustUnitUpgradeGoodyHut reward{upgrade};
    expect(reward.Initialize() && !reward.count && reward.Initialize(-1) && reward.count == -1 &&
           !reward(h, {0, next}) && !next->operations.delayed_death, "nonpositive upgrade count skips");
    expect(reward.Initialize(767) && reward.count == 2 && !reward.SupportsRemove() && !reward.Remove(),
           "upgrade arguments and removal");
    expect(!reward(h, {0, next}) && player.units.size() == 3 && next->operations.delayed_death &&
           player.units.rbegin()->second.type == 2, "follow replacement through exhausted chain");
}

void nearest_city() {
    Fixture f;
    visibility::Manager sight{f.game};
    harvest::World world{f.builder, sight};
    AdjustCityPopulation grant{1};
    UnitNearestOwnerCity collection{world, grant};
    std::vector<CityRecord*> items;
    expect(collection.GetItems({-1}, items) && items.empty(), "no owner");
    expect(collection.GetItems({0, &f.unit}, items) && items.size() == 1 && items[0] == &f.city,
           "unit resolves owning city");

    namespace col = c6::modifiers::collections;
    col::Roster roster;
    auto owner = std::make_shared<modifiers::ModifierObject>(10);
    auto wrapper = std::make_shared<modifiers::ModifierObject>(11);
    roster.player_id = [&](const modifiers::Object& obj) -> std::optional<Int> {
        if (obj == owner) return 0;
        return {};
    };
    roster.nearest_owner_city = [&](const modifiers::Object& obj) -> modifiers::Object {
        std::vector<CityRecord*> found;
        collection.GetItems({roster.player_id(obj).value_or(-1), &f.unit}, found);
        return found.empty() || found.front() != &f.city ? nullptr : wrapper;
    };
    auto name = col::UnitNearestOwnerCity::GetTypeName();
    expect(name == "COLLECTION_UNIT_NEAREST_OWNER_CITY", "nearest city type");
    auto factory = roster.Factory(1, name);
    expect(factory && !factory->create({}) && !factory->create(wrapper), "player interface required");
    auto bound = std::dynamic_pointer_cast<col::UnitNearestOwnerCity>(factory->create(owner));
    modifiers::Objects out;
    expect(bound && bound->Items(out) && out == modifiers::Objects{wrapper}, "nearest city wrapper");
    int changes = 0;
    bound->GetOnChanged().Subscribe([&] { ++changes; });
    col::City own{wrapper, {0,42}}, foreign{wrapper, {1,42}};
    roster.built.Emit(own, true);
    roster.built.Emit(foreign, false);
    roster.city_destroyed.Emit(foreign);
    roster.city_destroyed.Emit(own);
    bound->OnCityBuiltOrDestroyed(own);
    expect(changes == 3, "nearest city refresh checks owner on both events");

    f.unit.operations.location = initialization::invalid;
    collection.GetItems({0, &f.unit}, items);
    expect(items.size() == 1, "no unit plot");
    expect(bound->Items(out) && out.empty(), "re-query after unit leaves plot");
    collection.GetItems({0, nullptr, 42}, items);
    expect(items.size() == 2 && items.back() == &f.city, "city object is its own target");
    f.city.city.population = 2;
    expect(grant(f.city) && f.city.city.population == 3, "population effect");
    f.unit.operations.location = {5, 5};
    expect(collection(f.hut, {0, &f.unit}) && f.city.city.population == 4,
           "nearest city receives population");
}

void free_units() {
    Fixture f;
    f.grants.types.resize(2);
    f.grants.types[0].hash = 0x8855;
    f.grants.types[1].hash = 0x9966;
    auto& player = f.grants.State(0);
    player.build_units = {1, 0};
    f.grants.plot = [](const Unit&, const Map::Plot&) { return initialization::PlacementPlot{}; };
    congress::Player congress;
    stats::UnitDefinition defs[2]{};
    defs[1].promotion_class = 4;
    stats::Stats stats{player.treasury, congress, {}, {}, defs};
    stats.player = &player;
    CityTraining live{f.grants, stats, 0, 42, f.city.identity.location};
    PlayerUnitProduction costs;
    costs.entries.resize(2);
    TrainingDefinition types[2]{};
    UnitTraining units{types, costs, &f.city.city};
    stats::Training rules{f.techs, f.culture, [](Int) { return true; }};
    auto training = [&](CityRecord&) { return TrainingView{live, &units}; };
    f.grants.abilities = {{.all_units = true}};
    GrantFreeUnitInCity free{training};
    expect(free.Initialize() && free.type == -1 && !free.count && free.use_replacement &&
           free.Initialize(1, -1, false) && free.count == -1 && !free.use_replacement && free(f.city) &&
           player.units.empty(), "defaults and negative grant quantity");
    expect(free.Initialize(0, 2 * 256 + 255) && free.count == 2, "fractional grant quantity");
    expect(free(f.city) && stats.constructed[1] == 2, "grant two replacement units");
    GrantFreeUnitByClass recon{training, rules};
    expect(recon.Initialize() && recon.promotion_class == -1 && recon.Initialize(4), "resolved class and fallback");
    expect(recon(f.city) && stats.constructed[1] == 3 &&
           player.units.rbegin()->second.operations.location == f.city.identity.location,
           "best by class ignores replacement");
    for (const auto& [id, member] : player.units) {
        expect(member.veteran.HasAbility(0) && member.GetTrade().key.id == id,
               "city grants initialize embedded unit state");
    }
    expect(!free.SupportsRemove() && !recon.SupportsRemove() && !free.Remove(f.city) &&
           !recon.Remove(f.city) && player.units.size() == 3, "one-shot awards cannot be revoked");
    recon.promotion_class = 9;
    expect(recon(f.city) && player.units.size() == 3, "no class match succeeds without creating");
    units.city = nullptr;
    recon.promotion_class = 4;
    expect(!recon(f.city) && !free(f.city), "failed creation");
}

void notifications() {
    Fixture f;
    auto& h = f.hut;
    f.game.AllocateInstance(0);
    f.config.slots[0].SetAsHuman();
    movement::Unit moving;
    skip_turn::Context context{};
    Operations events;
    skip_turn::Manager manager{moving, f.unit.operations, nullptr, context, events};
    TurnUnit unit{moving, f.unit.health, f.unit.operations};
    unit.human = true;
    UnitStart start;
    auto& actor = start.actors.try_emplace(f.unit.id, unit, manager).first->second;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{f.gameplay, 5, {&type, 1}, {}};
    UnitExperience xp{f.unit, f.unit.health, promotions, actor.can_promote, actor.notify_needed};
    Experience view{xp};
    h.experience = [&](const Unit&) -> Experience& { return view; };
    h.unit_start = &start;
    PromoteUnit notification;
    start.find_promotion = [&](Int) { return &notification; };
    h.types = {{1, 9, {{.index = 2, .weight = 1, .modifiers = {AdjustUnitGrantExperience{20}}}}}};
    h.Reset();
    h.ApplyGoodyHut(&f.unit, nullptr, 9);
    expect(actor.can_promote && !actor.notify_needed && notification.units.size() == 1 &&
           notification.units.front().id == f.unit.id, "non-recon notification after signal");

    identity::Player player{.id = 0};
    identity::Context world{.map = &f.map};
    governors::Rules rules;
    rules.promotions.resize(2);
    governors::Governors governors{player, world, rules};
    h.types[0].subtypes[0].modifiers = {[&](GoodyHut&, const Subject&) {
        return governors::AdjustPlayerGovernorPoints{1}.Apply(governors);
    }};
    h.ApplyGoodyHut(&f.unit, nullptr, 9);
    expect(governors.points == 1, "existing governor title effect");
}

} // namespace

int main() try {
    lifecycle();
    start_era();
    upgrades();
    experience_modifiers();
    eligibility();
    selection();
    yield_grant();
    rate_grant();
    healing();
    experience_grant();
    relic_grant();
    tech_boost();
    civic_boost();
    attachments();
    application();
    archived_entries();
    envoy();
    favor();
    technology();
    strategic();
    replacement();
    nearest_city();
    free_units();
    notifications();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameCore::Player::Goody_Hut
// XP2 test 0x2b06290
void test_0x2b06290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b06290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulation
// XP2 test 0x24313a0
void test_0x24313a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24313a0";
}
// XP2 test 0x2475d80
void test_0x2475d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2475d80";
}
// XP2 test 0x2347330
void test_0x2347330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2347330";
}
// XP2 test 0x2347340
void test_0x2347340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2347340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount
// XP2 test 0x2437b80
void test_0x2437b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437b80";
}
// XP2 test 0x25f8950
void test_0x25f8950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f8950";
}
// XP2 test 0x23d1eb0
void test_0x23d1eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1eb0";
}
// XP2 test 0x23d1ec0
void test_0x23d1ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut
// XP2 test 0x24322f0
void test_0x24322f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24322f0";
}
// XP2 test 0x249b4b0
void test_0x249b4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249b4b0";
}
// XP2 test 0x234fc70
void test_0x234fc70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234fc70";
}
// XP2 test 0x234fc80
void test_0x234fc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234fc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut
// XP2 test 0x2432310
void test_0x2432310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432310";
}
// XP2 test 0x249ba10
void test_0x249ba10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249ba10";
}
// XP2 test 0x234fdf0
void test_0x234fdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234fdf0";
}
// XP2 test 0x234fe00
void test_0x234fe00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234fe00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGrantExperience
// XP2 test 0x2433060
void test_0x2433060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433060";
}
// XP2 test 0x24bad50
void test_0x24bad50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bad50";
}
// XP2 test 0x2357bb0
void test_0x2357bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357bb0";
}
// XP2 test 0x2357bc0
void test_0x2357bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitUpgradeGoodyHut
// XP2 test 0x24337e0
void test_0x24337e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24337e0";
}
// XP2 test 0x24cb0c0
void test_0x24cb0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24cb0c0";
}
// XP2 test 0x235be20
void test_0x235be20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235be20";
}
// XP2 test 0x235be30
void test_0x235be30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235be30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitByClass
// XP2 test 0x2434550
void test_0x2434550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434550";
}
// XP2 test 0x24e75b0
void test_0x24e75b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e75b0";
}
// XP2 test 0x236aff0
void test_0x236aff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236aff0";
}
// XP2 test 0x236b000
void test_0x236b000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236b000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitInCity
// XP2 test 0x24345c0
void test_0x24345c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24345c0";
}
// XP2 test 0x24e81b0
void test_0x24e81b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e81b0";
}
// XP2 test 0x236b380
void test_0x236b380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236b380";
}
// XP2 test 0x236b390
void test_0x236b390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236b390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantInfluenceToken
// XP2 test 0x2434650
void test_0x2434650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434650";
}
// XP2 test 0x24e91b0
void test_0x24e91b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e91b0";
}
// XP2 test 0x236ba10
void test_0x236ba10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ba10";
}
// XP2 test 0x236ba20
void test_0x236ba20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ba20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRelic
// XP2 test 0x2434860
void test_0x2434860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434860";
}
// XP2 test 0x24ee9e0
void test_0x24ee9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ee9e0";
}
// XP2 test 0x236cf20
void test_0x236cf20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236cf20";
}
// XP2 test 0x236cf30
void test_0x236cf30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236cf30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYield
// XP2 test 0x2434a30
void test_0x2434a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434a30";
}
// XP2 test 0x24f2550
void test_0x24f2550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f2550";
}
// XP2 test 0x236ebd0
void test_0x236ebd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ebd0";
}
// XP2 test 0x236ebe0
void test_0x236ebe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate
// XP2 test 0x2434a50
void test_0x2434a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434a50";
}
// XP2 test 0x24f2af0
void test_0x24f2af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f2af0";
}
// XP2 test 0x236ed60
void test_0x236ed60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ed60";
}
// XP2 test 0x236ed70
void test_0x236ed70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ed70";
}
#endif // XP2 scaffold
